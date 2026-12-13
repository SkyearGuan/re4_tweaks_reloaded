<div align="center">

# RE4 Tweaks Reloaded

**『바이오하자드 4』 UHD판을 위한 버그 수정, 화면 조정, 그리고 완전히 번역된 인터페이스.**

[![download](https://img.shields.io/github/v/release/SkyearGuan/re4_tweaks_reloaded?style=flat-square&label=download&color=2ea44f)](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest)
[![build](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml/badge.svg)](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml)
[![플랫폼](https://img.shields.io/badge/platform-Windows%20x86-lightgrey?style=flat-square)](#설치)
[![언어](https://img.shields.io/badge/languages-8-orange?style=flat-square)](#언어)
[![라이선스](https://img.shields.io/badge/license-zlib--style-green?style=flat-square)](../../LICENSE)

[English](../../README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md)

</div>

---

## 소개

RE4 Tweaks Reloaded는 **nipkownix**의 [re4_tweaks](https://github.com/nipkownix/re4_tweaks)를 1.9.1 소스에서 이어받은 독립적인 후속 버전입니다.

들어 있는 수정과 조정은 원본 플러그인이 이미 갖고 있던 것이며, 목록은 아래에 그대로 두었습니다. 이 포크가 더한 것은 번역입니다. 번역된 인터페이스, 언어별 글리프 렌더링, IME 입력을 받는 텍스트 입력이 그것입니다.

이 프로젝트는 Capcom과 아무런 관계가 없습니다. 게임 리소스는 포함하지 않으며, 실행 중에 게임에 후킹되는 `dinput8.dll` 파일 하나가 전부입니다.

혼자 운영하는 프로젝트라 답장까지 며칠이 걸릴 수 있습니다.

## 2.1의 변경 사항

| 변경 | 내용 |
| --- | --- |
| **한국어 인터페이스** | 모든 번역 표에 한국어 열을 추가했습니다. 메뉴, 트레이너 아이템 목록, 방 이름, 플래그 설명이 한국어로 바뀝니다. |
| **정보(About) 페이지** | 왼쪽 사이드바에 새 페이지를 넣었습니다. 버전, 플러그인 소개, 제작자, 라이선스, 원본 프로젝트 표시와 함께 업데이트 확인 · 저장소 열기 · 문제 신고 버튼이 있습니다. |
| **업데이트 확인 동작** | `releases/latest`를 직접 읽고 리디렉션도 자체적으로 처리합니다. 연결이 안 되면 일정 시간 뒤 시간 초과 안내를 띄웁니다. 새 버전이 있으면 다운로드 링크가 있는 대화 상자를, 없으면 최신 버전이라는 문구를 아래에 표시합니다. |
| **화면 위계 정리** | 제목을 키우고 버전은 별도 줄로 내렸습니다. 왼쪽 탭 이름은 굵게, 각 페이지 위에는 페이지 제목과 구분선을 넣고, 설명 문구는 한 단계 흐린 회색으로 바꿨습니다. |
| **글자 크기 버튼 삭제** | 왼쪽 위의 `+` / `-`는 반응이 느리고 배치도 틀어졌습니다. 버튼과 `FontSizeScale` 설정을 함께 제거했습니다. |
| **언어 순서** | English, 简体中文, 繁體中文, 日本語, 한국어, Español, Français, Deutsch 순으로 드롭다운과 `language.ini`를 통일했습니다. |

## 2.0의 변경 사항

| 변경 | 내용 |
| --- | --- |
| **인터페이스 전체 번역** | 메뉴, 각 옵션, 툴팁, 트레이너 각 페이지, 플래그 편집기, 디버그 창을 English / 日本語 / 简体中文 / 繁體中文 / Español / Français / Deutsch로 번역했습니다. |
| **언어별 글리프** | 중국어 간체는 微软雅黑, 번체는 微軟正黑體, 일본어는 游ゴシック으로 각자 그립니다. 하나의 CJK 글꼴을 공유하지 않습니다. |
| **게임 데이터 번역** | 아이템과 무기 이름, 분류 필터, 의상, 난이도, 352개 방 이름, 플래그 분류와 설명을 중국어와 일본어로 번역했습니다. |
| **다국어 검색** | 모든 검색창이 영어 원문과 각 언어 번역을 동시에 비교합니다. `Water`, `水面`, `水面の` 중 무엇을 넣어도 같은 줄이 걸립니다. |
| **IME 입력 수정** | 입력기로 넣은 중국어와 일본어를 바이트 단위가 아니라 Unicode로 읽습니다. DBCS 2바이트와 완전한 코드 포인트를 모두 처리합니다. |
| **백그라운드 통신 없음** | 예전 자동 업데이트는 제거했습니다. 외부 요청은 정보 페이지의 업데이트 확인 버튼을 눌렀을 때 한 번뿐이고, 누르지 않으면 나가지 않습니다. |

## 스크린샷

<p align="center">
  <a href="../images/menu-zh-cn.webp"><img src="../images/menu-zh-cn.webp" width="32%" alt="중국어 간체 설정 메뉴"></a>
  <a href="../images/menu-ja.webp"><img src="../images/menu-ja.webp" width="32%" alt="일본어 설정 메뉴"></a>
  <a href="../images/trainer-zh-cn.webp"><img src="../images/trainer-zh-cn.webp" width="32%" alt="아이템 이름이 번역된 트레이너"></a>
</p>

## 언어

인터페이스 언어는 게임 안 메뉴(**F1 → 언어**)에서 바꾸며, 설정은 `re4_tweaks/language.ini`에 저장됩니다.

```ini
[IMGUI]
Language=4
LangVer=3
```

| 값 | 언어 | 한글·한자에 쓰는 글꼴 |
| --- | --- | --- |
| `0` | English (기본값) | — |
| `1` | 简体中文 | 微软雅黑 / 黑体 / 等线 / 宋体 |
| `2` | 繁體中文 | 微軟正黑體 / 細明體 |
| `3` | 日本語 | 游ゴシック / Meiryo / MS ゴシック |
| `4` | 한국어 | 맑은 고딕 / 굴림 / 바탕 |
| `5` | Español | — |
| `6` | Français | — |
| `7` | Deutsch | — |

2.1에서 값 순서가 바뀌었습니다. 이전 버전의 `language.ini`는 `LangVer` 키를 보고 자동으로 옮겨 주므로, 파일을 지울 필요는 없습니다. 다만 영어·중국어 간체·중국어 번체는 값이 그대로이고, 일본어 · 스페인어 · 프랑스어 · 독일어는 값이 달라졌습니다.

CJK 글리프는 글꼴 파일을 넣지 않고 시스템 글꼴에서 읽습니다. 그래서 배포 용량이 원본과 같고, 내장된 글꼴은 원본이 이미 갖고 있던 라틴 글꼴 하나뿐입니다. 어떤 언어에 필요한 글꼴을 시스템에서 찾지 못하면 그 언어는 드롭다운에서 빠지고, `language.ini`에 알 수 없는 값을 적으면 영어로 돌아갑니다.

> **번역에 대해.** 인터페이스 문구와 이 문서의 각 언어판은 기계 번역과 AI 언어 도구로 초안을 잡은 뒤 직접 검토하고 고쳤습니다. 전문 번역가의 작업이 아닙니다. 한국어 표현이 어색한 곳이 있으면 이슈나 풀 리퀘스트로 알려 주세요.

## 설치

**다운로드**: [최신 릴리스](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest)에서 `.zip`을 받으세요. 빌드 도구는 필요 없고, 압축을 풀어 넣으면 끝입니다.

Steam판 **Resident Evil 4 (2005) / UHD**, Windows 10 또는 11이 필요합니다. 게임 본체는 32비트입니다.

1. 게임을 종료합니다.
2. `Steam\steamapps\common\Resident Evil 4\Bin32` 폴더를 엽니다.
3. 그 폴더에 다음을 풀어 넣습니다.
   - `dinput8.dll`
   - `dinput8.ini`
   - `re4_tweaks/language.ini`를 포함한 `re4_tweaks` 폴더 전체
4. 게임을 실행하고 **F1**을 눌러 설정 메뉴를 엽니다.

모든 옵션은 `dinput8.ini`에서 직접 고쳐도 됩니다. 파일 안에 설명이 들어 있습니다.

**Linux / Proton** — 게임 실행 옵션에 다음을 추가하세요.

```
WINEDLLOVERRIDES="dinput8=n,b" %command%
```

**다른 `dinput8.dll` 모드를 함께 쓰는 경우** — 플러그인은 같은 파일 이름을 공유할 수 없습니다. Raz0r의 *Ultimate Trainer Companion* 등 다른 `dinput8` 모드를 함께 쓴다면 이 파일을 `winmm.dll` 또는 `xinput1_3.dll`로 바꾸고, ini 파일 이름도 맞춰 바꾸세요.

**삭제** — `dinput8.dll`, `dinput8.ini`, `re4_tweaks` 폴더를 지우면 됩니다. 세이브와 게임 설정은 건드리지 않습니다.

## 기능

원본 플러그인의 기능은 모두 그대로 들어 있습니다.

<details>
<summary><b>화면 및 성능</b></summary>

- 시야각(FOV) 확대
- 울트라와이드 화면비 수정 (21:9, 32:9)
- 16:10의 검은 띠 제거
- DPI 스케일링 및 고해상도 문제 수정
- 수직 동기화 끄기
- 60Hz가 아닌 모니터의 전체 화면 검은 화면 문제 수정
- 흐릿한 화면 수정 (정점 버퍼 정밀도)
- 필름 그레인 끄기
- GC 블러 및 GC 스코프 블러 켜기
- 테두리 없는 창 모드
- CPU 사용량이 낮은 프레임 제한기로 교체
- DXVK를 통한 Vulkan 렌더러
- 멀티스레드 DirectX 9 수정
- EnableFastMath, PrecacheModels, RaiseVertexAlloc, RaiseInventoryAlloc
</details>

<details>
<summary><b>입력</b></summary>

- 마우스 회전 (RE5 방식)
- 마우스 원시 입력
- 인벤토리에서 키보드·마우스로 아이템 넘기기
- 키보드·마우스로 제트스키 묘기
- QTE 키 재지정과 화면 표시 연동
- 컨트롤러 감도와 XInput 데드존 조정
- 조준 시 카메라 분리, 저격 확대와 초점 수정
- "Retry/Load" 마우스 선택 버그 수정
- 조준하지 않고 재장전
- 달리기 토글
</details>

<details>
<summary><b>게임플레이, 수정 및 복원</b></summary>

- 60 FPS 관련 수정 (떨어지는 아이템, 문, 서랍, QTE 타이밍, 뒤돌기, Ashley 물리)
- 레이저 색상 지정, 무지개 레이저 포함
- 아이템 획득 화면 투명도 복원
- 깨진 Filter03 주황색 틴트 끄기
- 음악 / 효과음 / 컷신 음량 분리
- 데모 영상 복원
- NTSC 모드
- 인트로 로고 건너뛰기
- 일본판 전용 Ashley 고정 카메라 앵글
- 컷신에서 Leon의 마피아 의상
- 폭력 수위 지정, 조용한 갑옷 Ashley, Ashley 수플렉스
- Matilda를 든 채로 퀵턴
- 미국 외 키보드 배열을 위한 키 아이콘 대체
- 세이브 파일 이전 (SteamID 검사 제거)
- 4GB 패치 자동 적용
</details>

<details>
<summary><b>모딩 및 디버그</b></summary>

- 사용되지 않던 게임 내 디버그 메뉴("툴 메뉴")를 항목을 더해 활성화
- ModExpansion 훅 (스폰 시 적 속도와 크기)
- 명령줄 인자 지원
- Ditman 글리치 수정
- QTE 끄기 / QTE 자동 연타
- 고해상도 SFD 영상 지원
- **트레이너** — 체력, 탄약, 아이템 관리, 플래그 편집, 방 이동 등, 전부 번역됨
</details>

## 소스에서 빌드

Visual Studio 2022와 **Desktop development with C++** 워크로드가 필요합니다.

```bat
git clone https://github.com/SkyearGuan/re4_tweaks_reloaded.git
cd re4_tweaks_reloaded
msbuild re4_tweaks.sln /p:Configuration=Release /p:Platform=Win32 /p:PostBuildEventUseInBuild=false
```

빌드 결과는 `Release\dinput8.dll`입니다. 배포용 폴더를 만들려면:

```bat
copy settings\settings.ini dinput8.ini
xcopy /E /I dist\Bin32\re4_tweaks Release\re4_tweaks
```

서드파티 라이브러리는 모두 `external/` 아래에 들어 있어 서브모듈 초기화가 필요 없습니다. `dllmain/gitparams.h`는 빌드할 때 현재 git 리비전으로 생성되며 저장소에 올리지 않습니다.

번역은 생성된 헤더에서 직접 고치지 않습니다. 유일한 원본은 `tools/i18n/data/strings.tsv`이며, 고친 뒤에는 다음을 실행합니다.

```powershell
pwsh -File tools/i18n/generate.ps1
```

이 스크립트는 모든 `printf` 자리 표시자를 영어 원문과 대조하고 `dllmain/ImGuiI18n.h`를 다시 씁니다. 열 구성과 언어 추가 절차는 [docs/LANGUAGES.md](../LANGUAGES.md)에 있습니다.

새 버전 배포(버전 올리기, 태그, 패키지)는 [docs/RELEASING.md](../RELEASING.md)를 보세요.

## 알려진 제한

- 코드베이스는 원본 **1.9.1**을 기준으로 합니다. 그 이후의 원본 커밋은 아직 합치지 않았습니다.
- 글리프 렌더링은 시스템 글꼴에 의존합니다. CJK 글꼴이 빠진 Windows에서는 해당 언어를 고를 수 없습니다.
- IME 후보 창이 입력 칸을 따라오지 않고, 조합 중인 문자열은 확정된 뒤에만 보입니다. 번역 문제가 아니라 즉시 모드 UI의 한계입니다.
- Windows 10, 11의 Steam판에서만 확인했습니다. 다른 스토어 판은 확인하지 않았습니다.

## 크레딧

- **nipkow / [nipkownix](https://github.com/nipkownix)** — 원본 [re4_tweaks](https://github.com/nipkownix/re4_tweaks)의 제작자.
- **[emoose](https://github.com/emoose)** — 대부분의 수정 뒤에 있는 리버스 엔지니어링과 조사.
- **MeganGrass** — 리버스 엔지니어링 지원.
- 이 트리에 패치가 남아 있는 모든 원본 기여자.

함께 들어 있는 서드파티 코드: [Dear ImGui](https://github.com/ocornut/imgui), [spdlog](https://github.com/gabime/spdlog), [SimpleIni](https://github.com/brofield/simpleini), [DirectXMath](https://github.com/microsoft/DirectXMath), [nlohmann/json](https://github.com/nlohmann/json), [injector](https://github.com/thelink2012/injector), [ModUtils](https://github.com/CookiePLMonster/ModUtils), [Logging](https://github.com/elishacloud/Logging), [ImGuiFileDialog](https://github.com/aiekick/ImGuiFileDialog), [freetype](https://freetype.org/), [miniz](https://github.com/richgel999/miniz), [DXVK](https://github.com/doitsujin/dxvk).

## 라이선스

원본과 같은 zlib 계열 라이선스로 배포합니다. [LICENSE](../../LICENSE)를 보세요. 이 프로젝트는 re4_tweaks의 수정 버전이며, 라이선스가 요구하는 대로 변경 내용을 [CHANGELOG.md](../../CHANGELOG.md)와 [NOTICE.md](../../NOTICE.md)에 적어 두었습니다.