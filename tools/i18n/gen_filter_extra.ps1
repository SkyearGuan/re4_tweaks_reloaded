# 生成菜单搜索框的补充别名表
#
# 背景：dllmain/ImGuiI18nFilter.h 是手写的别名表，历史上只有英/简/繁/日/西/法/德，
# 韩语整个缺、日语也漏了几条，于是韩语和日语界面下用母语关键词搜不到东西。
# 另外别名表的 key 是源码里的过滤标识（如 FixWaterScaling），而屏幕上显示的往往是
# 另一条译文键（Tr("ImproveWater")），两者对不上时，照着屏幕打字也会搜不到。
#
# 这里不再手抄，直接以 tools/i18n/data/strings.tsv 为准生成候选串：
#   1. 解析 ImGuiI18nFilter.h，得到每个 szKey 现有的候选串（已按八进制转义解码）
#   2. 解析 cfgMenu.cpp：每个 ImGuiI18n_FilterMatch(...) 到下一个之间的代码里，
#      所有 Tr / TrPlain / ImGui_Desc* 的英文原文，就是这一段真正画在屏幕上的文字
#   3. 用这些原文去 strings.tsv 捞整行，把 简/繁/日/韩/西/法/德 各列都登记为候选串
#   4. 旧做法（按候选串反查行）只取韩语、日语，作为兜底保留
#   5. 少数在表里找不到源文的 key 用下面的 MANUAL 兜底
#
# 用法：pwsh -NoProfile -File tools/i18n/gen_filter_extra.ps1
# 输出：dllmain/ImGuiI18nFilterExtra.h（生成物，勿手改）

$ErrorActionPreference = 'Stop'

$repoRoot = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$filterHeader = Join-Path $repoRoot 'dllmain\ImGuiI18nFilter.h'
$cfgSource = Join-Path $repoRoot 'dllmain\cfgMenu.cpp'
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
$rowByEn = @{}
foreach ($line in Get-Content $tsvPath) {
	if ($line -match '^#' -or $line.Trim() -eq '') { continue }
	$f = $line -split "`t"
	if ($f.Count -lt 9) { continue }
	$r = [pscustomobject]@{
		en = $f[1]; zhcn = $f[2]; zhtw = $f[3]; ja = $f[4]; ko = $f[5]
		es = $f[6]; fr = $f[7]; de = $f[8]
	}
	$rows.Add($r)
	if (-not $rowByEn.ContainsKey($r.en)) { $rowByEn[$r.en] = $r }
}
Write-Host "译文行: $($rows.Count)"

# ── 从源码收集每个 key 这一段真正显示出来的英文原文
$fmRx = [regex]'ImGuiI18n_FilterMatch\([^,]+,\s*"((?:[^"\\]|\\.)*)"\)'
$shownRx = [regex]'(?:Tr|TrPlain|ImGui_DescWrapped|ImGui_DescBulletText)\(\s*"((?:[^"\\]|\\.)*)"'
$shownByKey = @{}
$srcFiles = @(
	$cfgSource,
	(Join-Path $repoRoot 'dllmain\Trainer.cpp'),
	(Join-Path $repoRoot 'dllmain\Trainer_ItemMgr.cpp')
)
foreach ($srcPath in $srcFiles) {
	if (-not (Test-Path $srcPath)) { continue }
	$src = [System.IO.File]::ReadAllText($srcPath)
	$fmHits = $fmRx.Matches($src)
	for ($i = 0; $i -lt $fmHits.Count; $i++) {
		$k = Decode-Octal $fmHits[$i].Groups[1].Value
		$start = $fmHits[$i].Index
		$end = if ($i + 1 -lt $fmHits.Count) { $fmHits[$i + 1].Index } else { [Math]::Min($src.Length, $start + 6000) }
		$slice = $src.Substring($start, $end - $start)
		if (-not $shownByKey.ContainsKey($k)) {
			$shownByKey[$k] = New-Object System.Collections.Generic.List[string]
		}
		foreach ($sm in $shownRx.Matches($slice)) {
			$en = Decode-Octal $sm.Groups[1].Value
			if ($en -and -not $shownByKey[$k].Contains($en)) { $shownByKey[$k].Add($en) }
		}
	}
}
Write-Host "源码里带过滤段落的 key: $($shownByKey.Count)"

# 表里找不到源文时的手工兜底（key -> 候选串）
$manualKo = @{
	'FixWaterScaling'      = @('물 효과', '물 표면')
	'MouseTurningModifier' = @('마우스 회전', '보조 키')
	'JetSkiTricks'         = @('제트스키', '제트 스키 묘기')
}
$manualJa = @{
	'Audio volume'        = @('音量', '音声')
	'Invincibility'       = @('無敵')
	'Infinite Ammo'       = @('無限弾薬')
	'Enemy HP multiplier' = @('敵 HP', '倍率')
}

$body = New-Object System.Text.StringBuilder
$tableRows = New-Object System.Text.StringBuilder
$nWithKo = 0
$nWithJa = 0
$nWithShown = 0

for ($i = 0; $i -lt $keys.Count; $i++) {
	$key = $keys[$i]
	$cands = $groups[$key.Idx]

	# ① 源码里这一段显示出来的原文 -> 整行译文
	$out = New-Object System.Collections.Generic.List[string]
	if ($shownByKey.ContainsKey($key.Key)) {
		foreach ($en in $shownByKey[$key.Key]) {
			if (-not $rowByEn.ContainsKey($en)) { continue }
			$row = $rowByEn[$en]
			foreach ($v in @($row.zhcn, $row.zhtw, $row.ja, $row.ko, $row.es, $row.fr, $row.de)) {
				if ([string]::IsNullOrWhiteSpace($v)) { continue }
				$v = $v.Trim()
				if ($cands -contains $v) { continue }
				if ($out.Contains($v)) { continue }
				$out.Add($v)
			}
		}
	}
	if ($out.Count -gt 0) { $nWithShown++ }

	# ② 旧做法：按候选串反查行，补韩语 / 日语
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
		if ($k -and $k.Trim() -ne '' -and $k -match '[\uAC00-\uD7A3]' -and $koList.Count -lt 4 -and $koList -notcontains $k -and $existingKo -notcontains $k -and $out -notcontains $k) {
			$koList.Add($k)
		}
		if ($j -and $j.Trim() -ne '' -and $j -match '[\u3040-\u30FF]' -and $jaList.Count -lt 4 -and $jaList -notcontains $j -and $existingJa -notcontains $j -and $out -notcontains $j) {
			$jaList.Add($j)
		}
	}

	if ($manualKo.ContainsKey($key.Key)) {
		foreach ($s in $manualKo[$key.Key]) { if ($koList -notcontains $s -and $out -notcontains $s -and $existingKo -notcontains $s) { $koList.Add($s) } }
	}
	if ($manualJa.ContainsKey($key.Key)) {
		foreach ($s in $manualJa[$key.Key]) { if ($jaList -notcontains $s -and $out -notcontains $s -and $existingJa -notcontains $s) { $jaList.Add($s) } }
	}

	# 统计：这个 key 现在有没有韩语 / 日语覆盖（含源码派生出来的那一批）
	$allOut = New-Object System.Collections.Generic.List[string]
	foreach ($s in $out) { $allOut.Add($s) }
	foreach ($s in $koList) { $allOut.Add($s) }
	foreach ($s in $jaList) { $allOut.Add($s) }

	if (@($cands + $allOut | Where-Object { $_ -match '[\uAC00-\uD7A3]' }).Count -gt 0) { $nWithKo++ }
	else { Write-Host ("[warn] 韩语无候选: {0}" -f $key.Key) -ForegroundColor Yellow }

	if (@($cands + $allOut | Where-Object { $_ -match '[\u3040-\u30FF]' }).Count -gt 0) { $nWithJa++ }
	else { Write-Host ("[warn] 日语无候选: {0}" -f $key.Key) -ForegroundColor Yellow }

	[void]$body.AppendLine(("static const char* const g_aFilterExtra{0}[] = {{" -f $i))
	foreach ($s in $out) { [void]$body.AppendLine(("`t`"{0}`"," -f (Escape-Cpp $s))) }
	foreach ($s in $koList) { [void]$body.AppendLine(("`t`"{0}`"," -f (Escape-Cpp $s))) }
	foreach ($s in $jaList) { [void]$body.AppendLine(("`t`"{0}`"," -f (Escape-Cpp $s))) }
	if ($out.Count + $koList.Count + $jaList.Count -eq 0) {
		[void]$body.AppendLine(("`t`"{0}`"," -f (Escape-Cpp $key.Key)))
	}
	[void]$body.AppendLine('};')

	[void]$tableRows.AppendLine(("`t{{ `"{0}`", g_aFilterExtra{1}, (int)(sizeof(g_aFilterExtra{1}) / sizeof(g_aFilterExtra{1}[0])) }}," -f (Escape-Cpp $key.Key), $i))
}

$header = @'
// ── 生成物，请勿手改 ───────────────────────────────────────────────
// 由 tools/i18n/gen_filter_extra.ps1 从 tools/i18n/data/strings.tsv 与 dllmain/cfgMenu.cpp 生成。
// 作用：给 dllmain/ImGuiI18nFilter.h 的每个搜索 key 补上它这一段实际显示的各语言译文，
// 让八种语言下照着屏幕上的字都能搜到对应选项。
// 改译文请改 strings.tsv 后重新跑生成脚本。
#pragma once

'@

$footer = @'

static const I18nFilterAlias g_aI18nFilterExtraAliases[] = {
'@

$text = $header + $body.ToString() + $footer + "`n" + $tableRows.ToString() + "`n};`n"
[System.IO.File]::WriteAllText($outPath, $text, (New-Object System.Text.UTF8Encoding($false)))

Write-Host "写入 $outPath"
Write-Host "有源码派生候选: $nWithShown / $($keys.Count)"
Write-Host "有韩语候选: $nWithKo / $($keys.Count)"
Write-Host "有日语候选: $nWithJa / $($keys.Count)"
