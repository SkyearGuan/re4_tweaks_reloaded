<div align="center">

# RE4 Tweaks Reloaded

**為《惡靈古堡 4》2014 年 Steam 版提供修正、畫面調整與完整中文介面的外掛。**

[![download](https://img.shields.io/github/v/release/SkyearGuan/re4_tweaks_reloaded?style=flat-square&label=download&color=2ea44f)](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest)
[![build](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml/badge.svg)](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml)
[![平台](https://img.shields.io/badge/platform-Windows%20x86-lightgrey?style=flat-square)](#安裝)
[![語言](https://img.shields.io/badge/languages-8-orange?style=flat-square)](#語言)
[![授權](https://img.shields.io/badge/license-zlib--style-green?style=flat-square)](../../LICENSE)

[English](../../README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md)

</div>

---

## 這是什麼

RE4 Tweaks Reloaded 是 [re4_tweaks](https://github.com/nipkownix/re4_tweaks)（作者 **nipkownix**）的獨立續作，從 1.9.1 原始碼開始。

修正與調整功能原外掛一項沒改，功能清單在下面。這個版本加的是在地化部分：介面翻譯、依語言呈現字形、能接受輸入法的文字輸入；另外加了帶版本檢查的 About 頁，並把選單重新排版，讀起來更有層次。

本專案與 Capcom 無關，不含也不修改任何遊戲資源，只是一個在執行時掛入遊戲的 `dinput8.dll`。

## 適用的遊戲版本

只針對一個版本：Capcom 於 2014 年 2 月在 Steam 上架的 Windows 版，**app 254700**。發行時名為 **Resident Evil 4 Ultimate HD Edition**（中文圈一般稱「終極高畫質版」），2022 年 12 月 22 日在 Steam 商店改名為 **Resident Evil 4 (2005)**；日區、韓區商店顯示為 **Biohazard 4 (2005)**。

它不是 2007 年的 PC 移植版，不是 2011 年的 Xbox 360 / PS3 高畫質合集，也不是 2023 年的重製版 —— 外掛掛的是 `Bin32` 裡的 `bio4.exe`，其他版本沒有可掛的目標。

**支援的遊戲版本：** `1.0.6`（2014 年原版）與 `1.1.0`（2018 年 2 月更新），包含日版 `1.0.6j`、德國刪減版 `1.0.6g` 與偵錯版。版本號讀的是標題畫面輸出的字串。其他版本（例如更早的 `1.0.2`）會跳出「This version of Resident Evil 4 is not supported」，外掛自行停用，不會硬掛上去。

## 相對 1.9.1 的改動

原始外掛原有的修改全部保留，完整清單見下方[功能一覽](#功能一覽)。在此基礎上，本版本另外做了：

| 改動 | 說明 |
| --- | --- |
| **八語言介面** | English、簡體中文、繁體中文、日本語、한국어、Español、Français、Deutsch。選單、每個選項與懸停提示、主控台、修改器、旗標編輯器、所有偵錯視窗皆已翻譯。 |
| **各語言使用本機字形** | 簡體用微软雅黑、繁體用微軟正黑體、日文用游ゴシック、韓文用 맑은 고딕，各自繪製，不共用一套中日韓字型，因此不附帶任何字型檔案。 |
| **遊戲資料在地化** | 275 個物品與武器名、15 個物品分類、服裝、難度名、359 個房間名、12 個旗標分類、81 條旗標說明。 |
| **多語言搜尋** | 所有搜尋框同時比對英文原名與譯名，輸入 `Water`、`水面` 或 `물` 命中的是同一列。 |
| **輸入法修正** | 透過輸入法打出的中文、日文、韓文以 Unicode 解碼，不再逐位元組讀成亂碼。 |
| **關於頁面** | 顯示版本號、作者、授權與上游致謝，並提供檢查更新、開啟儲存庫、回報問題三個按鈕。 |
| **需要時才連網** | 原本在背景執行的自動更新已移除，唯一的外部請求是「關於」頁面按下按鈕時發出的那一次。 |
| **選單更好讀** | 標題更大、版本號獨立一行；左側標籤加粗；每頁頂端有頁面標題與分隔線；說明文字改為偏淡的灰。左上角 `+` / `-` 字級按鈕已刪除，它每按一次都會卡頓，版面也會變形。 |
| **外觀隨你調** | 新增「介面」頁：面板、卡片、文字三種不透明度各自獨立；文字陰影帶濃度滑桿；真正的背景毛玻璃；七套主題配色外加任意自選色；面板圓角與可選描邊。 |
| **改完立刻生效** | 那一頁所有控制項都是拖動即變，不用重新啟動也不用重開選單；一個按鈕就能把整組數值恢復成出廠樣子。 |

## 外觀自訂

選單長什麼樣子，全部集中在 **F1 → 介面**。拖動滑桿即時生效，這一頁不會碰到遊戲本體。

| 控制項 | 作用 | 出廠值 |
| --- | --- | --- |
| 主題配色 | 按鈕、頁籤、滑桿、勾選標記與描邊共用一套顏色。七套預設——緋紅、湛藍、青碧、翠綠、紫羅蘭、琥珀、石墨灰——外加一塊彩虹色塊，點開是完整色環。 | 湛藍 |
| 面板描邊 | 用主題色在整個面板外面畫一圈細線，粗細可調。 | 開，1.4 px |
| 面板圓角 | 面板底色、毛玻璃、描邊共用一個圓角值，三者不會對不上。 | 8.5 px |
| 背景不透明度 | 面板底色本身有多實，和裡面的卡片分開調。 | 65% |
| 控制項不透明度 | 每個選項背後那塊卡片以及卡片上的輸入框、滑桿、按鈕。滑桿自有一套底色，不會變成實心長條。 | 70% |
| 文字不透明度 | 只讓文字變淡，面板和卡片不動。 | 100% |
| 文字陰影 | 給每個字後面加一層深色描影，濃度可調，面板很透時靠它保住可讀性。 | 開，35% |
| 背景毛玻璃 | 把選單後面的遊戲畫面按 1/4 解析度糊掉，開銷小到內顯也扛得住。 | 開 |

面板現在由外掛自己繪製，所以其餘效果才做得出來：右下角的縮放手把是一整條跟著圓角走的折線，捲軸也不再交給 ImGui——一截短把，跟著控制項不透明度一起變淡，沒有灰底槽，也沒有黑遮罩。

## 語言

介面語言在遊戲內選單切換（**F1 → 語言**），設定儲存在 `re4_tweaks/language.ini`：

```ini
[IMGUI]
Language=2
LangVer=3
```

| 數值 | 語言 | 漢字／假名字型 |
| --- | --- | --- |
| `0` | English（預設） | — |
| `1` | 简体中文 | 微软雅黑 / 黑体 / 等线 / 宋体 |
| `2` | 繁體中文 | 微軟正黑體 / 細明體 |
| `3` | 日本語 | 游ゴシック / Meiryo / MS ゴシック |
| `4` | 한국어 | 맑은 고딕 / 굴림 / 바탕 |
| `5` | Español | — |
| `6` | Français | — |
| `7` | Deutsch | — |

`LangVer` 記錄的是數值順序。舊版寫出的 `language.ini` 會在讀取時自動移轉，不需要手動刪檔；順序調整之後，只有英文、簡體中文、繁體中文的數值沒變，其餘語種都換了。

中日文字形全部取自系統字型，不打包字型檔，體積與原版相同——內建的只有原版本來就附的拉丁字型。系統若缺少某語言所需的字型，該語言不會出現在下拉選單中；`language.ini` 填入未知數值則回復為英文。

> **關於譯文**：介面文字與本文件的各語言版本，先以機器翻譯和 AI 語言工具起草，再逐條人工校對修改。譯文並非出自專業譯者，措辭若有不當，歡迎開 issue 或直接送 PR 指正。

## 安裝

**下載**：到 [最新版本](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest) 頁面下載 `.zip`，解壓即用，不需要安裝任何編譯工具。

需要 2014 年 Steam 版，遊戲版本 `1.0.6` 或 `1.1.0`，Windows 10 或 11，遊戲本體為 32 位元。2023 年重製版不支援。

1. 關閉遊戲。
2. 開啟 `Steam\steamapps\common\Resident Evil 4\Bin32`。
3. 將壓縮檔中的下列內容解壓縮到該目錄：
   - `dinput8.dll`
   - `dinput8.ini`
   - 整個 `re4_tweaks` 資料夾（含 `re4_tweaks/language.ini`）
4. 啟動遊戲，按 **F1** 開啟設定選單。

所有選項也可以直接編輯 `dinput8.ini`，檔案內有逐項註解。

**覆蓋升級**——只複製 `dinput8.dll`。設定存在 `dinput8.ini`，語言選擇存在 `re4_tweaks/language.ini`，兩個檔案在首次執行時自動產生，之後歸你所有。只換 DLL，你調過的一切原樣保留；更新新增的選項，第一次執行時會取它自己的預設值。壓縮檔裡那兩個檔案是**預設值**，整包覆蓋會把你調好的設定與語言選擇重置掉。

**Linux / Proton**——在遊戲啟動選項加入：

```
WINEDLLOVERRIDES="dinput8=n,b" %command%
```

**同時使用其他 `dinput8.dll` 模組**——同類外掛不能共用檔名。若你另外安裝了 Raz0r 的 *Ultimate Trainer Companion* 或其他 `dinput8` 模組，請把本外掛改名為 `winmm.dll` 或 `xinput1_3.dll`，ini 一併改名。

**移除**——刪除 `dinput8.dll`、`dinput8.ini` 與 `re4_tweaks` 資料夾。存檔與遊戲設定不受影響。

## 功能一覽

原版外掛的功能全部保留。

<details>
<summary><b>畫面與效能</b></summary>

- 調整視野（FOV）
- 修正超寬比例（21:9 / 32:9）
- 移除 16:10 下的上下黑邊
- 修正高 DPI 縮放造成的解析度異常
- 關閉垂直同步
- 修正非 60Hz 全螢幕黑屏
- 修正畫面輕微模糊（頂點緩衝精度）
- 關閉底片顆粒
- 還原 GC 版景深模糊與開鏡模糊
- 無邊框視窗
- 以低 CPU 佔用的張數限制器取代原版
- 透過 DXVK 啟用 Vulkan 算繪
- 多執行緒 DirectX 9 修正
- EnableFastMath、PrecacheModels、RaiseVertexAlloc、RaiseInventoryAlloc
</details>

<details>
<summary><b>操作</b></summary>

- 滑鼠轉身（生化 5 式）
- 原始滑鼠輸入
- 鍵鼠翻轉物品欄物品
- 鍵鼠做水上摩托車特技
- QTE 按鍵可自訂，螢幕提示同步變化
- 手把靈敏度與 XInput 死區調整
- 鏡頭與瞄準分離、狙擊鏡縮放與對焦修正
- 修正「重試／讀取」畫面的滑鼠誤選
- 不必舉槍即可換彈
- 衝刺改為切換
</details>

<details>
<summary><b>玩法、修正與還原</b></summary>

- 60 FPS 相關修正（掉落物速度、門與抽屜、QTE 判定、倒退轉身、艾殊莉物理）
- 雷射顏色自訂（含彩虹雷射）
- 還原拾取畫面的透明效果
- 關閉失效的 Filter03 橘色濾鏡
- 音樂／音效／過場音量分開調整
- 還原示範影片
- NTSC 模式
- 略過開場廠標
- 艾殊莉章節的日版固定視角
- 過場中里昂的黑幫裝
- 暴力等級覆寫、靜音鎧甲艾殊莉、艾殊莉背摔
- 持瑪蒂爾達時快速轉身
- 非美式鍵盤的按鍵圖示退回
- 存檔跨帳號轉移（移除 SteamID 檢查）
- 自動套用 4GB 修補
</details>

<details>
<summary><b>模組與除錯</b></summary>

- 啟用遊戲內未使用的除錯選單（「tool menu」）並追加自訂項目
- ModExpansion 掛鉤（生成敵人時指定速度與體型）
- 命令列參數支援
- Ditman 技巧修正
- 關閉 QTE／自動完成連打 QTE
- 高解析度 SFD 影片支援
- **修改器**——生命、彈藥、物品管理、旗標編輯、房間跳轉等，介面與資料皆已翻譯
</details>

## 從原始碼編譯

需要 Visual Studio 2022，並安裝 **使用 C++ 的桌面開發**工作負載。

```bat
git clone https://github.com/SkyearGuan/re4_tweaks_reloaded.git
cd re4_tweaks_reloaded
msbuild re4_tweaks.sln /p:Configuration=Release /p:Platform=Win32 /p:PostBuildEventUseInBuild=false
```

產物為 `Release\dinput8.dll`。若要組成可發布的目錄：

```bat
copy settings\settings.ini dinput8.ini
xcopy /E /I dist\Bin32\re4_tweaks Release\re4_tweaks
```

第三方函式庫已全部內建於 `external/`，不需初始化子模組。`dllmain/gitparams.h` 於編譯時依 git 版本自動產生，不納入版本控制。

譯文請勿直接修改產生出來的標頭檔。唯一資料來源是 `tools/i18n/data/strings.tsv`，修改後執行：

```powershell
pwsh -File tools/i18n/generate.ps1
```

指令碼會逐條核對 `printf` 佔位符與英文原文是否一致，再改寫 `dllmain/ImGuiI18n.h`。欄位定義與新增語言的步驟見 [docs/LANGUAGES.md](../LANGUAGES.md)。

## 已知限制

- 程式碼基準為上游 **1.9.1**，之後的上游提交尚未合併。
- 字形依賴系統字型。若系統精簡掉中日文字型，對應語言無法選擇。
- 輸入法的候選視窗不會跟隨輸入位置，拼音未上畫時也不會顯示在框內。這屬於即時算繪介面的限制，與譯文無關。
- 僅在 Steam 版、Windows 10 / 11 驗證過，其他商店版本未測試。

## 致謝

- **nipkow / [nipkownix](https://github.com/nipkownix)**——原版 [re4_tweaks](https://github.com/nipkownix/re4_tweaks) 的作者。
- **[emoose](https://github.com/emoose)**——大部分修正背後的逆向分析與研究。
- **MeganGrass**——逆向分析協助。
- 以及所有上游貢獻者，他們的修補仍在目前的程式碼中。

內建第三方程式碼：[Dear ImGui](https://github.com/ocornut/imgui)、[spdlog](https://github.com/gabime/spdlog)、[SimpleIni](https://github.com/brofield/simpleini)、[DirectXMath](https://github.com/microsoft/DirectXMath)、[nlohmann/json](https://github.com/nlohmann/json)、[injector](https://github.com/thelink2012/injector)、[ModUtils](https://github.com/CookiePLMonster/ModUtils)、[Logging](https://github.com/elishacloud/Logging)、[ImGuiFileDialog](https://github.com/aiekick/ImGuiFileDialog)、[freetype](https://freetype.org/)、[miniz](https://github.com/richgel999/miniz)、[DXVK](https://github.com/doitsujin/dxvk)。

## 授權

沿用原專案的 zlib 式授權，詳見 [LICENSE](../../LICENSE)。本專案是 re4_tweaks 的修改版本，變更記錄見 [CHANGELOG.md](../../CHANGELOG.md) 與 [NOTICE.md](../../NOTICE.md)，此為授權條款的要求。
