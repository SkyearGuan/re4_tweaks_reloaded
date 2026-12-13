<div align="center">

# RE4 Tweaks Reloaded

**Correcciones, ajustes gráficos y una interfaz completamente traducida para la versión UHD de Resident Evil 4.**

[![download](https://img.shields.io/github/v/release/SkyearGuan/re4_tweaks_reloaded?style=flat-square&label=download&color=2ea44f)](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest)
[![build](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml/badge.svg)](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml)
[![Plataforma](https://img.shields.io/badge/platform-Windows%20x86-lightgrey?style=flat-square)](#instalación)
[![Idiomas](https://img.shields.io/badge/languages-8-orange?style=flat-square)](#idiomas)
[![Licencia](https://img.shields.io/badge/license-zlib--style-green?style=flat-square)](../../LICENSE)

[English](../../README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md)

</div>

---

## Acerca de

RE4 Tweaks Reloaded es una continuación independiente de [re4_tweaks](https://github.com/nipkownix/re4_tweaks) de **nipkownix**, partiendo del código de la versión 1.9.1.

Las correcciones y ajustes son los que ya tenía el plugin original; esa lista está más abajo y no se ha reescrito. Lo que añade esta versión es la localización: una interfaz traducida, dibujo de glifos por idioma y entrada de texto que acepta IME.

El proyecto no está afiliado a Capcom. No incluye recursos del juego: es un solo `dinput8.dll` que se engancha al juego en tiempo de ejecución.

## Novedades de la versión 2.1

| Cambio | Detalle |
| --- | --- |
| **Interfaz en coreano** | Se añadió una columna en coreano a todas las tablas: el menú, la lista de objetos del trainer, los nombres de sala y las descripciones de flags cambian a 한국어 junto a los otros siete idiomas. |
| **Página Acerca de** | Nueva página en la barra lateral: versión, descripción del plugin, autor, licencia, crédito al proyecto original y botones para comprobar actualizaciones, abrir el repositorio y reportar un problema. |
| **Comprobación de actualizaciones que funciona** | Lee `releases/latest` directamente y sigue la redirección por su cuenta; si no hay red, avisa al agotarse el tiempo de espera. Si hay versión nueva abre un diálogo con el enlace de descarga; si no, la página indica que ya estás al día. |
| **Jerarquía más clara** | Título más grande con la versión en su propia línea, pestañas en negrita, un encabezado con línea al inicio de cada página y descripciones en gris suave. |
| **Botones de tamaño de letra eliminados** | El `+` / `-` de la esquina superior izquierda iba a trompicones y deformaba la maquetación; se eliminó junto con el ajuste `FontSizeScale`. |
| **Orden de idiomas fijo** | English, 简体中文, 繁體中文, 日本語, 한국어, Español, Français, Deutsch: el mismo orden en el desplegable y en `language.ini`. |

## Novedades de la versión 2.0

| Cambio | Detalle |
| --- | --- |
| **Interfaz completamente traducida** | Todos los menús, opciones, textos emergentes, páginas del trainer, editor de flags y ventanas de depuración están traducidos a English, 日本語, 简体中文, 繁體中文, Español, Français y Deutsch. |
| **Glifos por idioma** | Cada idioma se dibuja con su propia fuente del sistema —微软雅黑 para chino simplificado, 微軟正黑體 para tradicional, 游ゴシック para japonés— en lugar de una única tipografía CJK compartida. |
| **Datos del juego traducidos** | Nombres de objetos y armas, filtros de categoría, trajes, dificultades, los 352 nombres de sala, categorías de flags y sus descripciones están traducidos al chino y al japonés. |
| **Búsqueda multilingüe** | Todas las cajas de búsqueda comparan el original en inglés *y* las traducciones a la vez: escribe `Water`, `水面` o `水面の` y obtienes la misma fila. |
| **Entrada por IME corregida** | El texto chino y japonés escrito con un IME se decodifica como Unicode en lugar de leerse byte a byte. Se manejan tanto los pares de bytes DBCS como los puntos de código completos. |
| **Sin conexión en segundo plano** | El antiguo actualizador automático ya no está. La única petición saliente la hace el botón «Buscar actualizaciones» de la página Acerca de, y solo al pulsarlo. |

## Capturas

<p align="center">
  <a href="../images/menu-zh-cn.webp"><img src="../images/menu-zh-cn.webp" width="32%" alt="Menú de configuración en chino simplificado"></a>
  <a href="../images/menu-ja.webp"><img src="../images/menu-ja.webp" width="32%" alt="Menú de configuración en japonés"></a>
  <a href="../images/trainer-zh-cn.webp"><img src="../images/trainer-zh-cn.webp" width="32%" alt="Trainer traducido con nombres de objetos traducidos"></a>
</p>

## Idiomas

El idioma de la interfaz se elige en el menú del juego (**F1 → Language**) y se guarda en `re4_tweaks/language.ini`:

```ini
[IMGUI]
Language=5
LangVer=3
```

| Valor | Idioma | Fuente usada para los glifos CJK |
| --- | --- | --- |
| `0` | English *(predeterminado)* | — |
| `1` | 简体中文 | 微软雅黑 / 黑体 / 等线 / 宋体 |
| `2` | 繁體中文 | 微軟正黑體 / 細明體 |
| `3` | 日本語 | 游ゴシック / Meiryo / MS ゴシック |
| `4` | 한국어 | 맑은 고딕 / 굴림 / 바탕 |
| `5` | Español | — |
| `6` | Français | — |
| `7` | Deutsch | — |

Los valores cambiaron en 2.1. Un `language.ini` antiguo se migra solo mediante su clave `LangVer`, así que no hace falta borrar el archivo: inglés, chino simplificado y tradicional conservan su número, mientras que japonés, español, francés y alemán se han movido.

Los glifos CJK salen de fuentes del sistema en lugar de archivos incluidos, así que la descarga mantiene el tamaño del plugin original: la única tipografía incrustada es la latina que ya traía el proyecto original. Si no se puede resolver la cadena de fuentes de un idioma, ese idioma se oculta del desplegable, y un valor desconocido en `language.ini` vuelve al inglés.

> **Sobre las traducciones.** Los textos de la interfaz y las versiones de este README se redactaron con traducción automática y herramientas de lenguaje con IA, y después se revisaron y corrigieron a mano. No son traducciones profesionales. Si algo suena mal en tu idioma, abre un issue o manda un pull request.

## Instalación

**Descarga:** toma el `.zip` de la [última versión](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest); no hace falta compilar nada, es un `dinput8.dll` que se copia y ya.

Requiere la versión de Steam de **Resident Evil 4 (2005) / UHD**: Windows 10 u 11, juego de 32 bits.

1. Cierra el juego.
2. Abre `Steam\steamapps\common\Resident Evil 4\Bin32`.
3. Extrae en esa carpeta:
   - `dinput8.dll`
   - `dinput8.ini`
   - la carpeta `re4_tweaks` completa, incluido `re4_tweaks/language.ini`
4. Inicia el juego y pulsa **F1** para abrir el menú de configuración.

Todas las opciones también se pueden editar a mano en `dinput8.ini`; el archivo se explica solo.

**Linux / Proton** — añade esto a las opciones de lanzamiento del juego:

```
WINEDLLOVERRIDES="dinput8=n,b" %command%
```

**Otro mod que use `dinput8.dll`** — dos plugins no pueden compartir nombre de archivo. Si también usas el *Ultimate Trainer Companion* de Raz0r o cualquier otro mod `dinput8`, renombra este a `winmm.dll` o `xinput1_3.dll` y renombra su ini igual.

**Desinstalar** — borra `dinput8.dll`, `dinput8.ini` y la carpeta `re4_tweaks`. Las partidas guardadas y los ajustes del juego no se tocan.

## Funciones

Todo lo del plugin original sigue aquí.

<details>
<summary><b>Gráficos y rendimiento</b></summary>

- Aumentar el FOV
- Corregir la relación de aspecto ultraancha (21:9 y 32:9)
- Quitar las barras negras en 16:10
- Corregir el escalado DPI y los problemas de resolución con DPI alto
- Desactivar la sincronización vertical
- Corregir la pantalla en negro a pantalla completa en monitores que no son de 60 Hz
- Corregir la imagen borrosa (precisión del vertex buffer)
- Desactivar el grano de película
- Activar el desenfoque GC y el desenfoque de la mira GC
- Modo ventana sin bordes
- Sustituir el limitador de fotogramas por uno que consume menos CPU
- Renderizador Vulkan mediante DXVK
- Correcciones de DirectX 9 multihilo
- EnableFastMath, PrecacheModels, RaiseVertexAlloc, RaiseInventoryAlloc
</details>

<details>
<summary><b>Controles</b></summary>

- Giro con ratón (estilo RE5)
- Entrada de ratón sin procesar
- Girar objetos del inventario con teclado y ratón
- Trucos de moto acuática con teclado y ratón
- Teclas QTE reasignables con los avisos en pantalla correspondientes
- Sensibilidad del mando y zona muerta de XInput
- Separar la cámara de la puntería, corregir el zoom y el enfoque del rifle
- Corregir el fallo del selector de ratón de «Retry/Load»
- Recargar sin apuntar
- Sprint como interruptor
</details>

<details>
<summary><b>Jugabilidad, correcciones y restauración</b></summary>

- Correcciones para 60 FPS (objetos que caen, puertas, cajones, ritmo de los QTE, giro hacia atrás, físicas de Ashley)
- Color del láser personalizable, incluido el láser arcoíris
- Restaurar la transparencia de la pantalla de recogida
- Desactivar el tinte naranja defectuoso de Filter03
- Controles separados de música / efectos / cinemáticas
- Restaurar los vídeos de demostración
- Modo NTSC
- Saltar los logotipos de introducción
- Ángulos de cámara fijos de Ashley exclusivos de la versión japonesa
- Traje de mafioso de Leon en las cinemáticas
- Forzar el nivel de violencia, Ashley blindada silenciosa, suplex de Ashley
- Giro rápido con la Matilda
- Icono de tecla alternativo para teclados que no son US
- Transferencia de partidas (comprobación de SteamID eliminada)
- Parche de 4 GB aplicado automáticamente
</details>

<details>
<summary><b>Modding y depuración</b></summary>

- Activar el menú de depuración sin usar («tool menu») con entradas adicionales
- Hooks de ModExpansion (velocidad y escala de los enemigos al aparecer)
- Soporte de parámetros de línea de comandos
- Corrección del fallo de Ditman
- Desactivar QTE / machaque automático de QTE
- Soporte de vídeos SFD en alta resolución
- **Trainer** — salud, munición, gestor de objetos, editor de flags, salto de sala y más, ahora totalmente traducido
</details>

## Compilar desde el código fuente

Se necesita Visual Studio 2022 con la carga de trabajo **Desarrollo para el escritorio con C++**.

```bat
git clone https://github.com/SkyearGuan/re4_tweaks_reloaded.git
cd re4_tweaks_reloaded
msbuild re4_tweaks.sln /p:Configuration=Release /p:Platform=Win32 /p:PostBuildEventUseInBuild=false
```

La compilación genera `Release\dinput8.dll`. Para montar una carpeta distribuible:

```bat
copy settings\settings.ini dinput8.ini
xcopy /E /I dist\Bin32\re4_tweaks Release\re4_tweaks
```

Todas las bibliotecas de terceros están incluidas en `external/`, así que no hay que inicializar submódulos. `dllmain/gitparams.h` se genera a partir de la revisión git actual durante la compilación y no se versiona.

Las traducciones nunca se editan en el encabezado generado. La única fuente de verdad es `tools/i18n/data/strings.tsv`; después de editarlo, ejecuta:

```powershell
pwsh -File tools/i18n/generate.ps1
```

El script comprueba cada marcador `printf` contra el original en inglés y reescribe `dllmain/ImGuiI18n.h`. La disposición de las columnas y los pasos para añadir un idioma están en [docs/LANGUAGES.md](../LANGUAGES.md).

Publicar una versión nueva — subir el número, crear la etiqueta y el paquete que se adjunta automáticamente — se describe en [docs/RELEASING.md](../RELEASING.md).

## Limitaciones conocidas

- El código parte de la versión **1.9.1** original. Las confirmaciones posteriores todavía no están fusionadas.
- El dibujo de glifos depende de las fuentes del sistema. En una instalación de Windows sin fuentes CJK, esos idiomas no se pueden seleccionar.
- La ventana de candidatos del IME no sigue al campo de texto, y la cadena en composición solo aparece al confirmarla. Es una limitación de la interfaz en modo inmediato, no de las traducciones.
- Probado en Windows 10 y 11 con la versión de Steam. Otras versiones de tienda no están probadas.

## Créditos

- **nipkow / [nipkownix](https://github.com/nipkownix)** — autor del [re4_tweaks](https://github.com/nipkownix/re4_tweaks) original.
- **[emoose](https://github.com/emoose)** — la ingeniería inversa y la investigación detrás de la mayoría de las correcciones.
- **MeganGrass** — asistencia en ingeniería inversa.
- Todos los colaboradores del proyecto original cuyos parches siguen en este código.

Código de terceros incluido: [Dear ImGui](https://github.com/ocornut/imgui), [spdlog](https://github.com/gabime/spdlog), [SimpleIni](https://github.com/brofield/simpleini), [DirectXMath](https://github.com/microsoft/DirectXMath), [nlohmann/json](https://github.com/nlohmann/json), [injector](https://github.com/thelink2012/injector), [ModUtils](https://github.com/CookiePLMonster/ModUtils), [Logging](https://github.com/elishacloud/Logging), [ImGuiFileDialog](https://github.com/aiekick/ImGuiFileDialog), [freetype](https://freetype.org/), [miniz](https://github.com/richgel999/miniz), [DXVK](https://github.com/doitsujin/dxvk).

## Licencia

Publicado bajo la misma licencia de estilo zlib que el proyecto original — consulta [LICENSE](../../LICENSE). Esta es una versión modificada de re4_tweaks; los cambios están documentados en [CHANGELOG.md](../../CHANGELOG.md) y [NOTICE.md](../../NOTICE.md), como exige la licencia.
