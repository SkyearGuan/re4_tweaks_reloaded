<div align="center">

# RE4 Tweaks Reloaded

**2014 年に Steam で配信された『バイオハザード4』の不具合修正・描画調整と、完全な日本語 UI を提供するプラグイン。**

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

修正・調整機能はオリジナルのままで、一覧は下にあります。この版で加えたのはローカライズ部分です。UI の翻訳、言語ごとの字形レンダリング、IME からの入力を扱えるテキスト入力。さらにバージョン確認付きの About ページと、読みやすさを優先して組み直したメニューがあります。

本プロジェクトは Capcom とは無関係です。ゲームのアセットを同梱・改変することはなく、実行時にゲームへ読み込まれる `dinput8.dll` ひとつで動作します。

## 対象となるゲーム

対象は 1 つだけです。Capcom が 2014 年 2 月に Steam で配信した Windows 版、**app 254700**。発売時の名称は **バイオハザード4 Ultimate HD Edition**、2022 年 12 月 22 日に Steam ストアで **Biohazard 4 (2005)** に改名されました（英語圏の表記は Resident Evil 4 (2005)）。MOD 界隈では単に UHD 版と呼ばれます。

2007 年の PC 移植版でも、2011 年の Xbox 360 / PlayStation 3 版でも、2023 年のリメイクでもありません。`Bin32` 内の `bio4.exe` にフックする作りなので、ほかのバージョンには掛かりません。

**対応するゲームのビルド：** `1.0.6`（2014 年の初期ビルド）と `1.1.0`（2018 年 2 月のアップデート）。日本語版 `1.0.6j`、ドイツ語の検閲版 `1.0.6g`、デバッグビルドも含みます。バージョンはタイトル画面が出力する文字列から判定しています。それ以外のビルド（古い `1.0.2` など）では「This version of Resident Evil 4 is not supported」というダイアログが出て、プラグインは読み込まれずに無効化されます。

## 1.9.1 からの変更点

オリジナルの修正・調整はすべて残しています（一覧は下の[機能一覧](#機能一覧)）。そこに加えて、このビルドは次を追加しました：

| 変更 | 内容 |
| --- | --- |
| **8 言語のインターフェース** | English、简体中文、繁體中文、日本語、한국어、Español、Français、Deutsch。メニュー、各オプションとツールチップ、コンソール、トレーナー、フラグエディタ、すべてのデバッグウィンドウを翻訳しています。 |
| **言語ごとの字形** | 簡体字は 微软雅黑、繁体字は 微軟正黑體、日本語は 游ゴシック、韓国語は 맑은 고딕 と、それぞれシステムフォントで描画します。共通の CJK 書体を使わないため、フォントファイルは同梱しません。 |
| **ゲームデータの翻訳** | アイテム・武器名 275 件、アイテム分類 15 件、コスチューム、難易度名、部屋名 359 件、フラグ分類 12 件、フラグ説明 81 件。 |
| **多言語検索** | すべての検索ボックスが英語の原名と訳名の両方に一致します。`Water`、`水面`、`물` のどれでも同じ行が見つかります。 |
| **IME 入力の修正** | IME で入力した中国語・日本語・韓国語を Unicode として読み取ります。1 バイトずつ読んで文字化けすることはありません。 |
| **概要ページ** | バージョン、作者、ライセンス、上流プロジェクトへの謝辞を表示し、更新確認・リポジトリを開く・問題を報告するボタンを用意しました。 |
| **必要時のみ通信** | 以前のバックグラウンド自動更新は削除しました。外部への通信は、概要ページでボタンを押したときの 1 回だけです。 |
| **メニューの可読性** | タイトルを大きくし、バージョンは次の行に分離。左側のラベルを太字に、各ページの先頭にページ名と区切り線、説明文は淡いグレーに。左上の `+` / `-` による文字サイズ変更は、押すたびに引っかかりレイアウトも崩れるため削除しました。 |
| **見た目を自分で詰められる** | 新しい「インターフェース」ページ。パネル・カード・文字の 3 段階の不透明度、濃さを選べるテキストの影、本物の背景ぼかし、7 種類のテーマカラーと自由に選べる色、パネルの角丸と任意の枠線。 |
| **その場で反映、すぐ戻せる** | このページの操作はドラッグした瞬間にメニューへ反映され、再起動もメニューの開き直しも要りません。ボタンひとつで出荷時の見た目に戻せます。 |

## 見た目

メニューの見た目は **F1 → インターフェース** にまとまっています。スライダーを動かした瞬間に反映され、このページはゲーム本体には一切触れません。

| 項目 | 内容 | 初期値 |
| --- | --- | --- |
| テーマカラー | ボタン、タブ、スライダー、チェックマーク、枠線が同じ色を使います。プリセット 7 種（クリムゾン、アジュール、ティール、エメラルド、バイオレット、アンバー、スレート）に加え、最後の虹色スウォッチから色相環で自由に選べます。 | アジュール |
| パネルの枠線 | テーマ色でパネル全体を囲む細い線。太さも調整できます。 | オン、1.4 px |
| パネルの角 | パネル、ぼかし、枠線が同じ角丸値を共有するので、三つがずれません。 | 8.5 px |
| 背景の不透明度 | パネル自体の濃さ。中のカードとは別に調整できます。 | 65% |
| コントロールの不透明度 | 各項目の背景カードと、その上の入力欄・スライダー・ボタン。スライダーは自前の下地を持つので、真っ黒な棒にはなりません。 | 70% |
| テキストの不透明度 | 文字だけを薄くします。パネルとカードはそのまま。 | 100% |
| テキストの影 | すべての文字の後ろに濃い影を付け、濃さを調整できます。とても透けたパネルでも読めるようにするための保険です。 | オン、35% |
| 背景のぼかし | パネルの後ろのゲーム画面を 1/4 解像度でぼかすので、内蔵 GPU でも負担はごくわずかです。 | オン |

パネルはプラグイン自身が描くようになりました。だからこそ、右下のリサイズ用グリップは角丸に沿った 1 本の折れ線になり、スクロールバーも ImGui 任せではなくなりました。短いハンドルがコントロールの不透明度と一緒に薄くなり、灰色の溝も黒い覆いもありません。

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

`LangVer` は値の並び順を記録します。以前のビルドが書いた `language.ini` は読み込み時に自動で移行されるため、ファイルを消す必要はありません。並び順の変更後、値がそのままなのは英語・簡体字・繁体字だけで、ほかの言語は変わりました。

CJK の字形は同梱せず OS のフォントから読み込むため、配布サイズはオリジナルと変わりません（同梱しているのは上流が元から持っていたラテン文字用フォントのみ）。必要なフォントが見つからない言語はドロップダウンに表示されず、`language.ini` に未知の値を書いた場合は英語に戻ります。

> **翻訳について**：UI の文言とこの README の各言語版は、機械翻訳と AI 言語ツールで下書きし、そのあと手作業で確認と修正をしています。専門の翻訳者によるものではありません。日本語として不自然な箇所があれば、issue か pull request で知らせてください。

## インストール

**ダウンロード**：[最新リリース](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest) から `.zip` を取得してください。ビルド環境は不要です。

2014 年の Steam 版（ゲームのビルド `1.0.6` または `1.1.0`）、Windows 10 または 11 が必要です（ゲーム本体は 32 ビット）。2023 年のリメイク版には対応しません。

1. ゲームを終了します。
2. `Steam\steamapps\common\Resident Evil 4\Bin32` を開きます。
3. アーカイブから以下をそのフォルダへ展開します。
   - `dinput8.dll`
   - `dinput8.ini`
   - `re4_tweaks` フォルダ一式（`re4_tweaks/language.ini` を含む）
4. ゲームを起動し、**F1** で設定メニューを開きます。

すべての設定は `dinput8.ini` を直接編集しても変更できます。各項目にはコメントが付いています。

**上書き更新** — コピーするのは `dinput8.dll` だけにしてください。設定は `dinput8.ini`、表示言語は `re4_tweaks/language.ini` に保存され、どちらも初回起動時に自動生成されたあとはあなたのものです。DLL だけ差し替えれば、これまでに決めた値はそのまま残り、更新で増えた項目は初回起動時に新しい既定値から始まります。zip 内の 2 ファイルは**既定値**なので、まるごと上書きすると設定と表示言語がリセットされます。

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
