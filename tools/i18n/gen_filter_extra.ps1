# 生成菜单搜索框的补充别名表（韩语、日语）
#
# 背景：dllmain/ImGuiI18nFilter.h 是手写的别名表，历史上只有英/简/繁/日/西/法/德，
# 韩语整个缺、日语也漏了几条，于是韩语和日语界面下用母语关键词搜不到东西。
#
# 这里不再手抄一遍译文，而是直接拿 tools/i18n/data/strings.tsv 里已有的译文当候选串：
#   1. 解析 ImGuiI18nFilter.h，得到每个 szKey 现有的候选串（已按八进制转义解码）
#   2. 用这些候选串（以及 szKey 本身）去 strings.tsv 里捞对应的行
#   3. 把命中行的韩语、日语列写成补充候选串
#   4. 少数在表里找不到源文的 key 用下面的 MANUAL 兜底
#
# 用法：pwsh -NoProfile -File tools/i18n/gen_filter_extra.ps1
# 输出：dllmain/ImGuiI18nFilterExtra.h（生成物，勿手改）

$ErrorActionPreference = 'Stop'

$repoRoot = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$filterHeader = Join-Path $repoRoot 'dllmain\ImGuiI18nFilter.h'
$tsvPath = Join-Path $PSScriptRoot 'data\strings.tsv'
$outPath = Join-Path $repoRoot 'dllmain\ImGuiI18nFilterExtra.h'

function Decode-Octal([string]$s) {
	$bytes = New-Object System.Collections.Generic.List[byte]
	$i = 0
	while ($i -lt $s.Length) {
		$c = $s[$i]
		if ($c -eq '\' -and ($i + 3) -lt $s.Length -and $s[$i + 1] -match '[0-7]') {
			$bytes.Add([Convert]::ToByte($s.Substring($i + 1, 3), 8)); $i += 4
		}
		elseif ($c -eq '\' -and ($i + 1) -lt $s.Length) {
			$n = $s[$i + 1]
			switch ($n) {
				'n' { $bytes.Add(10) }
				't' { $bytes.Add(9) }
				'"' { $bytes.Add(34) }
				'\' { $bytes.Add(92) }
				default { $bytes.Add([byte][char]$n) }
			}
			$i += 2
		}
		else {
			$bytes.Add([byte][char]$c); $i++
		}
	}
	return [System.Text.Encoding]::UTF8.GetString($bytes.ToArray())
}

function Escape-Cpp([string]$s) {
	$sb = New-Object System.Text.StringBuilder
	foreach ($b in [System.Text.Encoding]::UTF8.GetBytes($s)) {
		if ($b -eq 34) { [void]$sb.Append('\"') }
		elseif ($b -eq 92) { [void]$sb.Append('\\') }
		elseif ($b -ge 32 -and $b -lt 127) { [void]$sb.Append([char]$b) }
		else { [void]$sb.Append('\' + [Convert]::ToString($b, 8).PadLeft(3, '0')) }
	}
	return $sb.ToString()
}

# ── 解析现有别名表
$raw = [System.IO.File]::ReadAllText($filterHeader)
$groupRx = [regex]'(?s)static const char\* const g_aCand(\d+)\[\] = \{(.*?)\n\};'
$groups = @{}
foreach ($m in $groupRx.Matches($raw)) {
	$idx = [int]$m.Groups[1].Value
	$list = New-Object System.Collections.Generic.List[string]
	foreach ($it in [regex]::Matches($m.Groups[2].Value, '"((?:[^"\\]|\\.)*)"')) {
		$list.Add((Decode-Octal $it.Groups[1].Value))
	}
	$groups[$idx] = $list
}

$keyRx = [regex]'\{ "((?:[^"\\]|\\.)*)", g_aCand(\d+),'
$keys = New-Object System.Collections.Generic.List[object]
foreach ($m in $keyRx.Matches($raw)) {
	$keys.Add([pscustomobject]@{
			Key = (Decode-Octal $m.Groups[1].Value)
			Idx = [int]$m.Groups[2].Value
		})
}
Write-Host "别名表 key: $($keys.Count) 个"

# ── 读译文
$rows = New-Object System.Collections.Generic.List[object]
foreach ($line in Get-Content $tsvPath) {
	if ($line -match '^#' -or $line.Trim() -eq '') { continue }
	$f = $line -split "`t"
	if ($f.Count -lt 9) { continue }
	$rows.Add([pscustomobject]@{
			en = $f[1]; zhcn = $f[2]; zhtw = $f[3]; ja = $f[4]; ko = $f[5]
			es = $f[6]; fr = $f[7]; de = $f[8]
		})
}
Write-Host "译文行: $($rows.Count)"

# 表里找不到源文时的手工兜底（key -> 候选串）
$manualKo = @{
	'FixWaterScaling'     = @('물 효과', '물 표면', '水効果')
	'MouseTurningModifier' = @('마우스 회전', '보조 키')
	'JetSkiTricks'        = @('제트스키', '제트 스키 묘기')
}
$manualJa = @{
	'Audio volume'         = @('音量', '音声')
	'Invincibility'        = @('無敵')
	'Infinite Ammo'        = @('無限弾薬')
	'Enemy HP multiplier'  = @('敵 HP', '倍率')
}

$body = New-Object System.Text.StringBuilder
$tableRows = New-Object System.Text.StringBuilder
$nWithKo = 0
$nWithJa = 0

for ($i = 0; $i -lt $keys.Count; $i++) {
	$key = $keys[$i]
	$cands = $groups[$key.Idx]

	# 先按 key 原文精确对上标题行，再把候选串和每一列比一遍
	$matched = New-Object System.Collections.Generic.List[object]
	$hitIndex = @{}
	for ($r = 0; $r -lt $rows.Count; $r++) {
		if ($rows[$r].en -eq $key.Key) { $matched.Add($rows[$r]); $hitIndex[$r] = $true }
	}
	for ($r = 0; $r -lt $rows.Count; $r++) {
		if ($hitIndex.ContainsKey($r)) { continue }
		$row = $rows[$r]
		foreach ($c in $cands) {
			if ($row.en -eq $c -or $row.zhcn -eq $c -or $row.zhtw -eq $c -or $row.ja -eq $c -or $row.ko -eq $c -or $row.es -eq $c -or $row.fr -eq $c -or $row.de -eq $c) {
				$matched.Add($row); $hitIndex[$r] = $true; break
			}
		}
	}

	$existingKo = @($cands | Where-Object { $_ -match '[\uAC00-\uD7A3]' })
	$existingJa = @($cands | Where-Object { $_ -match '[\u3040-\u30FF]' })

	$koList = New-Object System.Collections.Generic.List[string]
	$jaList = New-Object System.Collections.Generic.List[string]

	foreach ($row in $matched) {
		$k = $row.ko; $j = $row.ja
		if ($k -and $k.Trim() -ne '' -and $k -match '[\uAC00-\uD7A3]' -and $koList.Count -lt 4 -and $koList -notcontains $k -and $existingKo -notcontains $k) {
			$koList.Add($k)
		}
		if ($j -and $j.Trim() -ne '' -and $j -match '[\u3040-\u30FF]' -and $jaList.Count -lt 4 -and $jaList -notcontains $j -and $existingJa -notcontains $j) {
			$jaList.Add($j)
		}
	}

	if ($manualKo.ContainsKey($key.Key)) {
		foreach ($s in $manualKo[$key.Key]) { if ($koList -notcontains $s) { $koList.Add($s) } }
	}
	if ($manualJa.ContainsKey($key.Key)) {
		foreach ($s in $manualJa[$key.Key]) { if ($jaList -notcontains $s) { $jaList.Add($s) } }
	}

	# 韩语一条都没有说明匹配失败，直接把 key 原样塞进去（至少不会比以前差），并报警
	if ($koList.Count -eq 0) {
		Write-Host ("[warn] 韩语无候选: {0}" -f $key.Key) -ForegroundColor Yellow
	}
	if ($jaList.Count -eq 0) {
		Write-Host ("[note] 日语已有候选，跳过: {0}" -f $key.Key) -ForegroundColor DarkGray
	}
	if ($koList.Count -gt 0) { $nWithKo++ }
	if ($jaList.Count -gt 0) { $nWithJa++ }

	[void]$body.AppendLine(("static const char* const g_aFilterExtra{0}[] = {{" -f $i))
	foreach ($s in $koList) { [void]$body.AppendLine(("`t`"{0}`"," -f (Escape-Cpp $s))) }
	foreach ($s in $jaList) { [void]$body.AppendLine(("`t`"{0}`"," -f (Escape-Cpp $s))) }
	[void]$body.AppendLine('};')

	[void]$tableRows.AppendLine(("`t{{ `"{0}`", g_aFilterExtra{1}, (int)(sizeof(g_aFilterExtra{1}) / sizeof(g_aFilterExtra{1}[0])) }}," -f (Escape-Cpp $key.Key), $i))
}

$header = @'
// ── 生成物，请勿手改 ───────────────────────────────────────────────
// 由 tools/i18n/gen_filter_extra.ps1 从 tools/i18n/data/strings.tsv 生成。
// 作用：给 dllmain/ImGuiI18nFilter.h 的每个搜索 key 补上韩语和日语候选串，
// 让韩语、日语界面下用母语关键词也能搜到选项。
// 改译文请改 strings.tsv 后重新跑生成脚本。
#pragma once

'@

$footer = @'

static const I18nFilterAlias g_aI18nFilterExtraAliases[] = {
'@

$text = $header + $body.ToString() + $footer + "`n" + $tableRows.ToString() + "`n};`n"
[System.IO.File]::WriteAllText($outPath, $text, (New-Object System.Text.UTF8Encoding($false)))

Write-Host "写入 $outPath"
Write-Host "有韩语候选: $nWithKo / $($keys.Count)"
Write-Host "有日语候选: $nWithJa / $($keys.Count)"
