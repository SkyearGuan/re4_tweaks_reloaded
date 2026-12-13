<div align="center">

# RE4 Tweaks Reloaded

**为《生化危机 4》2014 年 Steam 版提供修复、画面调节与完整中文界面的插件。**

[![download](https://img.shields.io/github/v/release/SkyearGuan/re4_tweaks_reloaded?style=flat-square&label=download&color=2ea44f)](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest)
[![build](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml/badge.svg)](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml)
[![平台](https://img.shields.io/badge/platform-Windows%20x86-lightgrey?style=flat-square)](#安装)
[![语言](https://img.shields.io/badge/languages-8-orange?style=flat-square)](#语言)
[![许可](https://img.shields.io/badge/license-zlib--style-green?style=flat-square)](../../LICENSE)

[English](../../README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md)

</div>

---

## 这是什么

RE4 Tweaks Reloaded 是 [re4_tweaks](https://github.com/nipkownix/re4_tweaks)（作者 **nipkownix**）的独立延续版，从 1.9.1 的源码开始做。

修复与调节功能沿用原插件，一项没改，功能列表在下面。这个版本加的是本地化部分：界面翻译、按语言调用字形、能接收输入法的文本输入；另外加了带版本检查的 About 页，并把菜单重排过，读起来更有层次。

本项目与 Capcom 无关，不包含也不修改任何游戏资源，只是一个在运行时挂进游戏的 `dinput8.dll`。

## 适用的游戏版本

只针对一个版本：Capcom 于 2014 年 2 月在 Steam 上架的 Windows 版，**app 254700**。发行时名为 **Resident Evil 4 Ultimate HD Edition**（中文玩家一般叫「终极高清版」），2022 年 12 月 22 日在 Steam 商店改名为 **Resident Evil 4 (2005)**；日区、韩区商店显示为 **Biohazard 4 (2005)**。

它不是 2007 年的 PC 移植版，不是 2011 年的 Xbox 360 / PS3 高清合集，也不是 2023 年的重制版 —— 插件挂的是 `Bin32` 里的 `bio4.exe`，别的版本没有可挂的目标。

**支持的游戏版本：** `1.0.6`（2014 年原版）与 `1.1.0`（2018 年 2 月更新），包含日版 `1.0.6j`、德国删减版 `1.0.6g` 与调试版。版本号读的是标题画面输出的字符串。其他版本（例如更早的 `1.0.2`）会弹出「This version of Resident Evil 4 is not supported」，插件自行停用，不会硬挂上去。

## 相对 1.9.1 的改动

原版插件原有的修改全部保留，完整清单见下方[功能一览](#功能一览)。在这个基础上，本版本额外做了：

| 改动 | 说明 |
| --- | --- |
| **八语言界面** | English、简体中文、繁體中文、日本語、한국어、Español、Français、Deutsch。菜单、每个选项与悬停提示、控制台、修改器、标志位编辑器、所有调试窗口都已翻译。 |
| **各语言使用本地字形** | 简体用微软雅黑、繁体用微軟正黑體、日语用游ゴシック、韩语用 맑은 고딕，各画各的，不共用一套中日韩字体，因此不附带任何字体文件。 |
| **游戏数据本地化** | 275 个物品与武器名、15 个物品分类、服装、难度名、359 个房间名、12 个标志位分类、81 条标志位说明。 |
| **多语言搜索** | 所有搜索框同时匹配英文原名与译名，输入 `Water`、`水面` 或 `물` 命中的是同一行。 |
| **输入法修复** | 通过输入法打出的中文、日文、韩文按 Unicode 解码，不再逐字节读出乱码。 |
| **关于页** | 显示版本号、作者、许可与上游致谢，并提供检查更新、打开仓库、反馈问题三个按钮。 |
| **按需联网** | 原来在后台运行的自动更新已移除，唯一的外部请求是「关于」页按钮被按下时发出的那一次。 |
| **菜单更好读** | 标题更大、版本号单独一行；左侧标签加粗；每页顶部有页面标题和分隔线；说明文字改为偏淡的灰。左上角 `+` / `-` 字号按钮已删除，它每按一次都会卡顿，排版也会走形。 |
| **外观随你调** | 新增「界面」页：面板、卡片、文字三档不透明度各自独立；文字阴影带浓度滑块；真正的背景毛玻璃；七套主题配色外加任意自选色；面板圆角与可选描边。 |
| **改完立刻生效** | 那一页所有控件都是拖动即变，不用重启也不用重开菜单；一个按钮就能把整套数值恢复成出厂样子。 |

## 外观自定义

菜单长什么样，全部集中在 **F1 → 界面**。拖动滑块即时生效，这一页不会碰到游戏本体。

| 控件 | 作用 | 出厂值 |
| --- | --- | --- |
| 主题配色 | 按钮、标签页、滑块、勾选标记与描边共用一套颜色。七套预设——绯红、湛蓝、青碧、翠绿、紫罗兰、琥珀、石墨灰——外加一块彩虹色块，点开是完整色轮。 | 湛蓝 |
| 面板描边 | 用主题色在整个面板外面画一圈细线，粗细可调。 | 开，1.4 px |
| 面板圆角 | 面板底色、毛玻璃、描边共用一个圆角值，三者不会对不上。 | 8.5 px |
| 背景不透明度 | 面板底色本身有多实，和里面的卡片分开调。 | 65% |
| 控件框不透明度 | 每个选项背后那块卡片以及卡片上的输入框、滑块、按钮。滑块自有一套底色，不会变成实心长条。 | 70% |
| 文字不透明度 | 只让文字变淡，面板和卡片不动。 | 100% |
| 文字阴影 | 给每个字后面加一层深色描影，浓度可调，面板很透时靠它保住可读性。 | 开，35% |
| 背景毛玻璃 | 把菜单后面的游戏画面按 1/4 分辨率糊掉，开销小到集显也扛得住。 | 开 |

面板现在由插件自己绘制，所以其余效果才做得出来：右下角的缩放手把是一整条跟着圆角走的折线，滚动条也不再交给 ImGui——一截短把，跟着控件不透明度一起变淡，没有灰底槽，也没有黑遮罩。

## 语言

界面语言在游戏内菜单切换（**F1 → 语言**），设置保存在 `re4_tweaks/language.ini`：

```ini
[IMGUI]
Language=1
LangVer=3
```

| 数值 | 语言 | 汉字/假名字体 |
| --- | --- | --- |
| `0` | English（默认） | — |
| `1` | 简体中文 | 微软雅黑 / 黑体 / 等线 / 宋体 |
| `2` | 繁體中文 | 微軟正黑體 / 細明體 |
| `3` | 日本語 | 游ゴシック / Meiryo / MS ゴシック |
| `4` | 한국어 | 맑은 고딕 / 굴림 / 바탕 |
| `5` | Español | — |
| `6` | Français | — |
| `7` | Deutsch | — |

`LangVer` 记录的是数值顺序。旧版写出的 `language.ini` 在读取时会自动迁移，不需要手动删文件；顺序调整之后，只有英文、简体中文、繁体中文的数值没变，其余语种都换了。

中日文字形全部调用系统自带字体，不打包字体文件，体积与原版一致——内置的只有原版本来就带的拉丁字体。系统中缺少某语言文字所需字体时，该语言不会出现在下拉框里；`language.ini` 里写入未知数值则回退英文。

> **关于译文**：界面文字与本文档的各语言版本，先用机器翻译和 AI 语言工具起草，再逐条人工校对修改。译文并非出自专业译者，措辞若有不当，欢迎开 issue 或直接提 PR 指正。

## 安装

**下载**：到 [最新版本](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest) 页面下载 `.zip`，解压即用，不需要装任何编译工具。

需要 2014 年 Steam 版，游戏版本 `1.0.6` 或 `1.1.0`，Windows 10 或 11，游戏本体为 32 位。2023 年重制版不支持。

1. 关闭游戏。
2. 打开 `Steam\steamapps\common\Resident Evil 4\Bin32`。
3. 把压缩包里的以下内容解压到该目录：
   - `dinput8.dll`
   - `dinput8.ini`
   - 整个 `re4_tweaks` 文件夹（含 `re4_tweaks/language.ini`）
4. 启动游戏，按 **F1** 打开设置菜单。

所有选项也可以直接改 `dinput8.ini`，文件内有逐条注释。

**覆盖升级**——只复制 `dinput8.dll`。设置存在 `dinput8.ini`，语言选择存在 `re4_tweaks/language.ini`，两个文件在首次运行时自动生成，之后归你所有。只换 DLL，你调过的一切原样保留；更新新增的选项，第一次运行时会取它自己的默认值。压缩包里那两个文件是**默认值**，整包覆盖会把你调好的设置和语言选择重置掉。

**Linux / Proton**——在游戏启动项里加入：

```
WINEDLLOVERRIDES="dinput8=n,b" %command%
```

**同时使用其他 `dinput8.dll` 模组**——同类插件不能共用同一个文件名。如果你还装了 Raz0r 的 *Ultimate Trainer Companion* 或别的 `dinput8` 模组，把本插件的文件改名为 `winmm.dll` 或 `xinput1_3.dll`，ini 同步改名即可。

**卸载**——删除 `dinput8.dll`、`dinput8.ini` 和 `re4_tweaks` 文件夹。存档与游戏设置不受影响。

## 功能一览

原版插件的功能全部保留。

<details>
<summary><b>画面与性能</b></summary>

- 调整视野（FOV）
- 修复超宽屏比例（21:9 / 32:9）
- 去除 16:10 下的上下黑边
- 修复高 DPI 缩放导致的分辨率异常
- 关闭垂直同步
- 修复非 60Hz 全屏黑屏
- 修复画面轻微模糊（顶点缓冲精度）
- 关闭胶片颗粒
- 恢复 GC 版景深模糊与开镜模糊
- 无边框窗口
- 用低 CPU 占用的帧率限制器替换原版
- 通过 DXVK 启用 Vulkan 渲染
- 多线程 DirectX 9 修复
- EnableFastMath、PrecacheModels、RaiseVertexAlloc、RaiseInventoryAlloc
</details>

<details>
<summary><b>操作</b></summary>

- 鼠标转身（生化 5 式）
- 原始鼠标输入
- 键鼠翻转物品栏物品
- 键鼠做摩托艇特技
- QTE 按键可自定义，屏幕提示同步变化
- 手柄灵敏度与 XInput 死区调节
- 镜头与瞄准分离、狙击镜缩放与聚焦修复
- 修复「重试/读取」界面的鼠标误选
- 无需举枪即可换弹
- 冲刺改为切换
</details>

<details>
<summary><b>玩法、修复与还原</b></summary>

- 60 FPS 相关修复（掉落物速度、门与抽屉、QTE 判定、后退转身、艾什莉物理）
- 激光颜色自定义（含彩虹激光）
- 恢复拾取界面的透明效果
- 关闭失效的 Filter03 橙色滤镜
- 音乐 / 音效 / 过场音量分开调节
- 恢复演示视频
- NTSC 模式
- 跳过开场厂标
- 艾什莉章节的日版固定视角
- 过场中里昂的黑帮装
- 暴力等级覆盖、静音铠甲艾什莉、艾什莉背摔
- 持玛蒂尔达时快速转身
- 非美式键盘的按键图标回退
- 存档跨账号转移（移除 SteamID 校验）
- 自动应用 4GB 补丁
</details>

<details>
<summary><b>模组与调试</b></summary>

- 启用游戏内未使用的调试菜单（“tool menu”）并追加自定义项
- ModExpansion 挂钩（生成敌人时指定速度与体型）
- 命令行参数支持
- Ditman 技巧修复
- 关闭 QTE / 自动完成连打 QTE
- 高分辨率 SFD 影片支持
- **修改器**——生命、弹药、物品管理、标志位编辑、房间跳转等，界面与数据均已翻译
</details>

## 从源码编译

需要 Visual Studio 2022，并安装 **使用 C++ 的桌面开发**工作负载。

```bat
git clone https://github.com/SkyearGuan/re4_tweaks_reloaded.git
cd re4_tweaks_reloaded
msbuild re4_tweaks.sln /p:Configuration=Release /p:Platform=Win32 /p:PostBuildEventUseInBuild=false
```

产物为 `Release\dinput8.dll`。要组装成可发布的目录：

```bat
copy settings\settings.ini dinput8.ini
xcopy /E /I dist\Bin32\re4_tweaks Release\re4_tweaks
```

第三方库已全部内置在 `external/`，无需初始化子模块。`dllmain/gitparams.h` 由编译过程根据 git 版本自动生成，不纳入版本管理。

译文不要直接改生成出来的头文件。唯一的数据源是 `tools/i18n/data/strings.tsv`，改完后运行：

```powershell
pwsh -File tools/i18n/generate.ps1
```

脚本会逐条核对 `printf` 占位符与英文原文是否一致，然后重写 `dllmain/ImGuiI18n.h`。列的含义与新增语言的步骤见 [docs/LANGUAGES.md](../LANGUAGES.md)。

## 已知限制

- 代码基线是上游 **1.9.1**，之后的上游提交尚未合并。
- 字形依赖系统字体。若系统精简掉了中日文字体，对应语言无法选择。
- 输入法的候选框不会跟随输入位置，拼音未上屏时也不会显示在框内。这属于即时渲染界面的限制，与译文无关。
- 仅在 Steam 版、Windows 10 / 11 上验证过，其他商店版本未测试。

## 致谢

- **nipkow / [nipkownix](https://github.com/nipkownix)**——原版 [re4_tweaks](https://github.com/nipkownix/re4_tweaks) 的作者。
- **[emoose](https://github.com/emoose)**——大部分修复背后的逆向分析与研究。
- **MeganGrass**——逆向分析协助。
- 以及所有上游贡献者，他们的补丁仍在当前代码中。

内置第三方代码：[Dear ImGui](https://github.com/ocornut/imgui)、[spdlog](https://github.com/gabime/spdlog)、[SimpleIni](https://github.com/brofield/simpleini)、[DirectXMath](https://github.com/microsoft/DirectXMath)、[nlohmann/json](https://github.com/nlohmann/json)、[injector](https://github.com/thelink2012/injector)、[ModUtils](https://github.com/CookiePLMonster/ModUtils)、[Logging](https://github.com/elishacloud/Logging)、[ImGuiFileDialog](https://github.com/aiekick/ImGuiFileDialog)、[freetype](https://freetype.org/)、[miniz](https://github.com/richgel999/miniz)、[DXVK](https://github.com/doitsujin/dxvk)。

## 许可

沿用原项目的 zlib 式许可，详见 [LICENSE](../../LICENSE)。本项目是 re4_tweaks 的修改版本，改动记录见 [CHANGELOG.md](../../CHANGELOG.md) 与 [NOTICE.md](../../NOTICE.md)，这是许可条款的要求。
