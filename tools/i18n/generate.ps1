<#
.SYNOPSIS
    Regenerates dllmain/ImGuiI18n.h from tools/i18n/data/strings.tsv.

.DESCRIPTION
    Every translatable UI string lives in one TSV row:

        id <TAB> en <TAB> zh-CN <TAB> zh-TW <TAB> ja <TAB> ko <TAB> es <TAB> fr <TAB> de

    The generator emits a C++ table where each row is the English key plus the
    seven translations, in the fixed column order

        zh-CN, zh-TW, ja, ko, es, fr, de

    which is exactly the order of the I18N_LANG_* enum minus one (English = 0),
    so lookups can use `l[nLang - 1]` directly. Do not reorder the columns
    without changing ImGuiI18n.h lookups as well.
    Non-ASCII characters are written as UTF-8 octal escapes so the header stays
    plain ASCII no matter which editor or code page touches it.

    It also checks that every row keeps the same printf placeholders as the
    English original, and refuses to write the header when something does not
    match, so a broken format string can never reach the compiler.

.PARAMETER RepoRoot
    Repository root. Defaults to two levels above this script.

.EXAMPLE
    pwsh -File tools/i18n/generate.ps1
#>
param(
    [string]$RepoRoot = ''
)

$ErrorActionPreference = 'Stop'

if ([string]::IsNullOrWhiteSpace($RepoRoot)) {
    $RepoRoot = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
}

$dataPath = Join-Path $PSScriptRoot 'data\strings.tsv'
$headPath = Join-Path $PSScriptRoot 'template\head.txt'
$tailPath = Join-Path $PSScriptRoot 'template\tail.txt'
$outPath  = Join-Path $RepoRoot 'dllmain\ImGuiI18n.h'

foreach ($p in @($dataPath, $headPath, $tailPath)) {
    if (-not (Test-Path -LiteralPath $p)) { throw "Missing input: $p" }
}

$utf8 = New-Object System.Text.UTF8Encoding($false)

function ConvertTo-CLiteral {
    param([string]$Text, [switch]$Verbatim)

    $sb = New-Object System.Text.StringBuilder
    $bytes = $utf8.GetBytes($Text)
    $i = 0
    while ($i -lt $bytes.Length) {
        $b = $bytes[$i]
        if ($Verbatim) {
            [void]$sb.Append([char]$b)
            $i++
            continue
        }
        if ($b -eq 0x5C) {
            if (($i + 1) -lt $bytes.Length -and $bytes[$i + 1] -eq 0x6E) {
                [void]$sb.Append('\n'); $i += 2; continue
            }
            [void]$sb.Append('\\'); $i++; continue
        }
        elseif ($b -eq 0x22) { [void]$sb.Append('\"') }
        elseif ($b -eq 0x09) { [void]$sb.Append('\t') }
        elseif ($b -eq 0x0A) { [void]$sb.Append('\n') }
        elseif ($b -eq 0x0D) { [void]$sb.Append('\r') }
        elseif ($b -ge 0x20 -and $b -lt 0x7F) { [void]$sb.Append([char]$b) }
        else { [void]$sb.Append('\' + [Convert]::ToString($b, 8).PadLeft(3, '0')) }
        $i++
    }
    return $sb.ToString()
}

function Read-Normalized([string]$Path) {
    return ((Get-Content -LiteralPath $Path -Raw -Encoding UTF8) -replace "`r`n", "`n")
}

# ---------------------------------------------------------------- load strings
$rows = New-Object System.Collections.Generic.List[object]
$lineNo = 0
foreach ($line in (Get-Content -LiteralPath $dataPath -Encoding UTF8)) {
    $lineNo++
    if ([string]::IsNullOrWhiteSpace($line)) { continue }
    if ($line.StartsWith('#')) { continue }

    $p = $line -split "`t"
    if ($p.Count -ne 9) { throw "strings.tsv line ${lineNo}: expected 9 columns, got $($p.Count)" }

    $rows.Add([pscustomobject]@{
        Id   = [int]$p[0]
        En   = $p[1]
        ZhCn = $p[2]
        ZhTw = $p[3]
        Ja   = $p[4]
        Ko   = $p[5]
        Es   = $p[6]
        Fr   = $p[7]
        De   = $p[8]
    })
}

if ($rows.Count -eq 0) { throw 'strings.tsv contains no rows' }

$dupes = $rows | Group-Object Id | Where-Object Count -gt 1
if ($dupes) { throw "Duplicate ids in strings.tsv: $($dupes.Name -join ', ')" }

# 运行时按英文原文查表，同一个英文只能有一条译文。
# 有两条时后写入的那条会被静默丢弃，界面永远显示第一条——正是难查的“某处翻译不生效”。
$dupeEn = $rows | Group-Object En -CaseSensitive | Where-Object Count -gt 1
if ($dupeEn) {
    $detail = ($dupeEn | ForEach-Object { "'$($_.Name)' (ids: $(($_.Group | ForEach-Object { $_.Id }) -join ', '))" }) -join '; '
    throw "Duplicate English keys in strings.tsv: $detail"
}

$rows = $rows | Sort-Object Id

# ------------------------------------------------- validate printf placeholders
$specRe = [regex]'%(?:%|[-+ 0#]*\d*(?:\.\d+)?[a-zA-Z])'
$problems = New-Object System.Collections.Generic.List[string]

$columns = @(
    @{ Name = 'zh-CN'; Get = { param($r) $r.ZhCn } },
    @{ Name = 'zh-TW'; Get = { param($r) $r.ZhTw } },
    @{ Name = 'ja';    Get = { param($r) $r.Ja   } },
    @{ Name = 'ko';    Get = { param($r) $r.Ko   } },
    @{ Name = 'es';    Get = { param($r) $r.Es   } },
    @{ Name = 'fr';    Get = { param($r) $r.Fr   } },
    @{ Name = 'de';    Get = { param($r) $r.De   } }
)

foreach ($r in $rows) {
    $enSpecs = ($specRe.Matches($r.En) | ForEach-Object { $_.Value } | Where-Object { $_ -ne '%%' } | Sort-Object) -join '|'
    foreach ($c in $columns) {
        $value = & $c.Get $r
        if ([string]::IsNullOrEmpty($value)) { continue }
        if ($value.Contains('##')) {
            $problems.Add("id $($r.Id) [$($c.Name)]: contains '##' - the widget id is appended by Tr()")
        }
        $trSpecs = ($specRe.Matches($value) | ForEach-Object { $_.Value } | Where-Object { $_ -ne '%%' } | Sort-Object) -join '|'
        if ($trSpecs -ne $enSpecs) {
            $problems.Add("id $($r.Id) [$($c.Name)]: placeholders '$trSpecs' do not match English '$enSpecs'")
        }
    }
}

if ($problems.Count -gt 0) {
    $problems | ForEach-Object { Write-Host "ERROR: $_" -ForegroundColor Red }
    throw "Placeholder validation failed ($($problems.Count) problem(s)); dllmain/ImGuiI18n.h was not written."
}

# ------------------------------------------------------------------- emit table
$sb = New-Object System.Text.StringBuilder
[void]$sb.Append((Read-Normalized $headPath).TrimEnd("`n") + "`n")

foreach ($r in $rows) {
    $enLit = ConvertTo-CLiteral $r.En -Verbatim
    # Each element must be wrapped in parentheses: in PowerShell the comma
    # operator binds tighter than '+', so an unparenthesised list would collapse
    # into a single space-joined string.
    $cells = @(
        ('"' + (ConvertTo-CLiteral $r.ZhCn) + '"'),
        ('"' + (ConvertTo-CLiteral $r.ZhTw) + '"'),
        ('"' + (ConvertTo-CLiteral $r.Ja)   + '"'),
        ('"' + (ConvertTo-CLiteral $r.Ko)   + '"'),
        ('"' + (ConvertTo-CLiteral $r.Es)   + '"'),
        ('"' + (ConvertTo-CLiteral $r.Fr)   + '"'),
        ('"' + (ConvertTo-CLiteral $r.De)   + '"')
    )
    [void]$sb.Append('    { "' + $enLit + '", { ')
    $first = $true
    foreach ($cell in $cells) {
        if (-not $first) { [void]$sb.Append(', ') }
        [void]$sb.Append($cell)
        $first = $false
    }
    [void]$sb.Append(' } },' + "`n")
}
[void]$sb.Append("};`n`n")

$names = @('English', '简体中文', '繁體中文', '日本語', '한국어', 'Español', 'Français', 'Deutsch')
[void]$sb.Append("static const char* const kI18nLanguageNames[I18N_LANG_COUNT] =`n{`n")
foreach ($n in $names) { [void]$sb.Append(('    "' + (ConvertTo-CLiteral $n) + '",') + "`n") }
[void]$sb.Append("};`n`n")
[void]$sb.Append("inline const char* ImGuiI18n_LanguageName(int nLang)`n{`n")
[void]$sb.Append("    if (nLang < 0 || nLang >= I18N_LANG_COUNT) return kI18nLanguageNames[I18N_LANG_ENGLISH];`n")
[void]$sb.Append("    return kI18nLanguageNames[nLang];`n}`n`n")
[void]$sb.Append((Read-Normalized $tailPath).TrimStart("`n"))

[System.IO.File]::WriteAllText($outPath, $sb.ToString(), $utf8)

Write-Host "rows:       $($rows.Count)"
Write-Host "placeholders: ok"
Write-Host "written:    $outPath"
