<div align="center">

# RE4 Tweaks Reloaded

**『バイオハザード4』UHD 版の不具合修正・描画調整と、完全な日本語 UI を提供するプラグイン。**

[![download](https://img.shields.io/github/v/release/SkyearGuan/re4_tweaks_reloaded?style=flat-square&label=download&color=2ea44f)](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest)
[![build](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml/badge.svg)](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml)
[![対応環境](https://img.shields.io/badge/platform-Windows%20x86-lightgrey?style=flat-square)](#インストール)
[![言語](https://img.shields.io/badge/languages-8-orange?style=flat-square)](#対応言語)
[![ライセンス](https://img.shields.io/badge/license-zlib--style-green?style=flat-square)](../../LICENSE)

[English](../../README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md)

</div>

---

## 概要

RE4 Tweaks Reloaded は、**nipkownix** 氏による [re4_tweaks](https://github.com/nipkownix/re4_tweaks) を 1.9.1 のソースから引き継いだ後継版です。

修正・調整機能はオリジナルのままで、一覧は下にあります。この版で加えたのはローカライズ部分です。UI の翻訳、言語ごとの字形レンダリング、IME からの入力を扱えるテキスト入力です。

本プロジェクトは Capcom とは無関係です。ゲームのアセットを同梱・改変することはなく、実行時にゲームへ読み込まれる `dinput8.dll` ひとつで動作します。

## 2.1 の変更点

| 変更 | 内容 |
| --- | --- |
| **韓国語 UI** | すべての翻訳テーブルに韓国語の列を追加しました。メニュー、トレーナーのアイテム一覧、部屋名、フラグの説明が 한국어 に切り替わります。 |
| **About ページ** | 左側に新しいページを追加しました。バージョン、概要、作者、ライセンス、上流プロジェクトの表示と、アップデート確認・リポジトリ・不具合報告のボタンがあります。 |
| **アップデート確認が動作** | `releases/latest` を直接読み、リダイレクトも自前で処理します。接続できないときはタイムアウトでその旨を表示します。新しい版があればダウンロード先付きのダイアログ、なければ最新である旨を表示します。 |
| **階層を整理** | タイトルを大きくしてバージョンは別の行に、左のタブは太字、各ページの先頭にページ見出しと区切り線、説明文は淡いグレーにしました。 |
| **文字サイズのボタンを削除** | 左上の `+` / `-` は動作が重くレイアウトも崩れていたため、入口と `FontSizeScale` 設定ごと削除しました。 |
| **言語の並び順を固定** | English、简体中文、繁體中文、日本語、한국어、Español、Français、Deutsch の順に、ドロップダウンと `language.ini` を統一しました。 |

## 2.0 の変更点

| 変更 | 内容 |
| --- | --- |
| **UI の完全な多言語化** | メニュー、各オプション、ツールチップ、トレーナーの各ページ、フラグエディタ、デバッグウィンドウを English / 日本語 / 简体中文 / 繁體中文 / Español / Français / Deutsch に対応。 |
| **言語ごとの字形** | 簡体字は Microsoft YaHei、繁体字は Microsoft JhengHei、日本語は游ゴシックで描画します。CJK フォントを 1 種類で共有することはありません。 |
| **ゲームデータの翻訳** | アイテム名・武器名、カテゴリ絞り込み、コスチューム、難易度、352 件の部屋名、フラグの分類と説明を中国語・日本語向けに翻訳。 |
| **多言語検索** | すべての検索ボックスが英語の原名と各言語の訳語を同時に照合します。`Water` でも `水面` でも `水面の` でも同じ行がヒットします。 |
| **IME 入力の修正** | IME からの日本語入力を Unicode として扱います。1 バイトずつ読んで文字化けすることはありません。DBCS の 2 バイトと完全なコードポイントの両方に対応します。 |
| **常時接続なし** | 従来の自動アップデータは削除しました。外部への通信は「About」ページで更新を確認したときだけです。 |

## スクリーンショット

<p align="center">
  <a href="../images/menu-zh-cn.webp"><img src="../images/menu-zh-cn.webp" width="32%" alt="簡体字中国語の設定メニュー"></a>
  <a href="../images/menu-ja.webp"><img src="../images/menu-ja.webp" width="32%" alt="日本語の設定メニュー"></a>
  <a href="../images/trainer-zh-cn.webp"><img src="../images/trainer-zh-cn.webp" width="32%" alt="翻訳されたアイテム名を持つトレーナー"></a>
</p>

## 対応言語

表示言語はゲーム内メニュー（**F1 → 言語**）で切り替え、`re4_tweaks/language.ini` に保存されます。

```ini
[IMGUI]
Language=3
LangVer=3
```

| 値 | 言語 | 漢字・かなに使うフォント |
| --- | --- | --- |
| `0` | English（既定） | — |
| `1` | 简体中文 | 微软雅黑 / 黑体 / 等线 / 宋体 |
| `2` | 繁體中文 | 微軟正黑體 / 細明體 |
| `3` | 日本語 | 游ゴシック / Meiryo / MS ゴシック |
| `4` | 한국어 | 맑은 고딕 / 굴림 / 바탕 |
| `5` | Español | — |
| `6` | Français | — |
| `7` | Deutsch | — |

2.1 で値の順序が変わりました。以前の `language.ini` は `LangVer` キーを見て自動的に移行されるので、ファイルを消す必要はありません。英語・簡体字・繁体字は値がそのまま、日本語・スペイン語・フランス語・ドイツ語は変わりました。

CJK の字形は同梱せず OS のフォントから読み込むため、配布サイズはオリジナルと変わりません（同梱しているのは上流が元から持っていたラテン文字用フォントのみ）。必要なフォントが見つからない言語はドロップダウンに表示されず、`language.ini` に未知の値を書いた場合は英語に戻ります。

> **翻訳について**：UI の文言とこの README の各言語版は、機械翻訳と AI 言語ツールで下書きし、そのあと手作業で確認と修正をしています。専門の翻訳者によるものではありません。日本語として不自然な箇所があれば、issue か pull request で知らせてください。

## インストール

**ダウンロード**：[最新リリース](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest) から `.zip` を取得してください。ビルド環境は不要です。

Steam 版『バイオハザード4（2005）/ UHD』、Windows 10 または 11 が必要です（ゲーム本体は 32 ビット）。

1. ゲームを終了します。
2. `Steam\steamapps\common\Resident Evil 4\Bin32` を開きます。
3. アーカイブから以下をそのフォルダへ展開します。
   - `dinput8.dll`
   - `dinput8.ini`
   - `re4_tweaks` フォルダ一式（`re4_tweaks/language.ini` を含む）
4. ゲームを起動し、**F1** で設定メニューを開きます。

すべての設定は `dinput8.ini` を直接編集しても変更できます。各項目にはコメントが付いています。

**Linux / Proton** — ゲームの起動オプションに以下を追加してください。

```
WINEDLLOVERRIDES="dinput8=n,b" %command%
```

**他の `dinput8.dll` を使う MOD と併用する場合** — 同じファイル名は共存できません。Raz0r 氏の *Ultimate Trainer Companion* など他の `dinput8` MOD を導入している場合は、本プラグインを `winmm.dll` または `xinput1_3.dll` にリネームし、ini も同じ名前に変更してください。

**アンインストール** — `dinput8.dll`、`dinput8.ini`、`re4_tweaks` フォルダを削除するだけです。セーブデータやゲーム設定には影響しません。

## 機能一覧

オリジナルの機能はすべて残しています。

<details>
<summary><b>描画とパフォーマンス</b></summary>

- FOV の変更
- ウルトラワイドのアスペクト比修正（21:9 / 32:9）
- 16:10 の上下黒帯を削除
- 高 DPI 環境での解像度不具合を修正
- V-Sync の無効化
- 60Hz 以外のフルスクリーンで起こる黒画面を修正
- 画面の軽いぼやけを修正（頂点バッファの精度）
- フィルムグレインの無効化
- GC 版の被写界深度・スコープブラーを復元
- ボーダーレスウィンドウ
- CPU 負荷の低いフレームリミッタへ置き換え
- DXVK による Vulkan レンダラー
- マルチスレッド DirectX 9 の修正
- EnableFastMath、PrecacheModels、RaiseVertexAlloc、RaiseInventoryAlloc
</details>

<details>
<summary><b>操作</b></summary>

- マウスでキャラクターを旋回（RE5 方式）
- Raw Input によるマウス入力
- キーボードで所持品を回転・裏返し
- キーボードでジェットスキーの技を発動
- QTE キーの変更（画面表示も追従）
- コントローラーの感度と XInput デッドゾーンの調整
- エイム時のカメラ固定解除、スナイパーズーム・フォーカスの修正
- 「リトライ／ロード」画面のマウス誤選択を修正
- エイムなしでのリロード
- ダッシュのトグル化
</details>

<details>
<summary><b>ゲームプレイ・修正・復元</b></summary>

- 60 FPS 関連の修正（落下物の速度、扉や引き出し、QTE の判定、後退ターン、アシュリーの物理）
- レーザーサイトの色変更（レインボーレーザー含む）
- 取得画面の半透明エフェクトを復元
- 壊れた Filter03 のオレンジ色フィルターを無効化
- BGM／効果音／ムービーの音量を個別調整
- デモ映像の再生を復元
- NTSC モード
- 起動時のロゴをスキップ
- アシュリー編の日本版固定カメラ
- ムービーでのレオンのマフィア服
- 暴力表現レベルの上書き、鎧アシュリーの足音消去、アシュリーのスープレックス
- マチルダ所持時のクイックターン
- 日本語キーボード配列でのキーアイコン代替表示
- セーブデータのアカウント間移動（SteamID チェックの削除）
- 4GB パッチの自動適用
</details>

<details>
<summary><b>MOD 制作・デバッグ</b></summary>

- 未使用のゲーム内デバッグメニュー（"tool menu"）を有効化し、独自項目を追加
- ModExpansion フック（敵の速度・スケールをスポーン時に指定）
- コマンドラインパラメータの対応
- Ditman グリッチの修正
- QTE の無効化／連打 QTE の自動化
- 高解像度 SFD ムービーのサポート
- **トレーナー** — HP、弾薬、アイテム管理、フラグ編集、部屋移動など。UI とデータの両方を翻訳済み
</details>

## ソースからのビルド

Visual Studio 2022 と **C++ によるデスクトップ開発**ワークロードが必要です。

```bat
git clone https://github.com/SkyearGuan/re4_tweaks_reloaded.git
cd re4_tweaks_reloaded
msbuild re4_tweaks.sln /p:Configuration=Release /p:Platform=Win32 /p:PostBuildEventUseInBuild=false
```

出力は `Release\dinput8.dll` です。配布用フォルダを組み立てるには次のとおりです。

```bat
copy settings\settings.ini dinput8.ini
xcopy /E /I dist\Bin32\re4_tweaks Release\re4_tweaks
```

サードパーティ製ライブラリはすべて `external/` に同梱済みのため、サブモジュールの初期化は不要です。`dllmain/gitparams.h` はビルド時に git のリビジョンから生成され、リポジトリには含まれません。

翻訳は生成されたヘッダーを直接編集しません。唯一の情報源は `tools/i18n/data/strings.tsv` で、編集後に次を実行します。

```powershell
pwsh -File tools/i18n/generate.ps1
```

スクリプトは各 `printf` プレースホルダーが英語原本と一致するか検証したうえで `dllmain/ImGuiI18n.h` を書き換えます。列の意味と新しい言語の追加手順は [docs/LANGUAGES.md](../LANGUAGES.md) を参照してください。

## 既知の制限

- コードベースは上流の **1.9.1** が基準で、それ以降の上流の変更は未取り込みです。
- 字形はシステムフォントに依存します。CJK フォントを削除した Windows では該当言語を選択できません。
- IME の変換候補ウィンドウは入力位置に追従せず、変換中の文字列も確定するまで表示されません。これは即時描画 UI 側の制約で、翻訳とは関係ありません。
- Steam 版の Windows 10 / 11 でのみ確認しています。他ストア版は未検証です。

## クレジット

- **nipkow / [nipkownix](https://github.com/nipkownix)** — オリジナル [re4_tweaks](https://github.com/nipkownix/re4_tweaks) の作者。
- **[emoose](https://github.com/emoose)** — ほとんどの修正の背景にあるリバースエンジニアリングと調査。
- **MeganGrass** — リバースエンジニアリングの支援。
- 現在のコードに残るパッチを書いた、すべての上流コントリビューター。

同梱しているサードパーティコード：[Dear ImGui](https://github.com/ocornut/imgui)、[spdlog](https://github.com/gabime/spdlog)、[SimpleIni](https://github.com/brofield/simpleini)、[DirectXMath](https://github.com/microsoft/DirectXMath)、[nlohmann/json](https://github.com/nlohmann/json)、[injector](https://github.com/thelink2012/injector)、[ModUtils](https://github.com/CookiePLMonster/ModUtils)、[Logging](https://github.com/elishacloud/Logging)、[ImGuiFileDialog](https://github.com/aiekick/ImGuiFileDialog)、[freetype](https://freetype.org/)、[miniz](https://github.com/richgel999/miniz)、[DXVK](https://github.com/doitsujin/dxvk)。

## ライセンス

オリジナルと同じ zlib 系ライセンスです。詳細は [LICENSE](../../LICENSE) を参照してください。本プロジェクトは re4_tweaks の改変版であり、変更内容は [CHANGELOG.md](../../CHANGELOG.md) と [NOTICE.md](../../NOTICE.md) に記載しています（ライセンスの条件です）。
