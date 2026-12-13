<div align="center">

# RE4 Tweaks Reloaded

**Correcciones, ajustes gráficos y una interfaz completamente traducida para la versión de Steam de 2014 de Resident Evil 4.**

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

Las correcciones y ajustes son los que ya tenía el plugin original; esa lista está más abajo y no se ha reescrito. Lo que añade esta versión es la localización —interfaz traducida, dibujo de glifos por idioma y entrada de texto que acepta IME—, además de una página Acerca de con comprobación de versión y un menú reorganizado para que se lea mejor.

El proyecto no está afiliado a Capcom. No incluye recursos del juego: es un solo `dinput8.dll` que se engancha al juego en tiempo de ejecución.

## El juego al que apunta

Una sola versión: la de Windows que Capcom publicó en Steam en febrero de 2014, **app 254700**. Salió como **Resident Evil 4 Ultimate HD Edition** y el 22 de diciembre de 2022 pasó a llamarse **Resident Evil 4 (2005)** en la tienda de Steam; las tiendas japonesa y coreana lo listan como **Biohazard 4 (2005)**. En la comunidad de mods se le dice simplemente *RE4 UHD*.

No es el port de PC de 2007, ni el remaster de Xbox 360 / PlayStation 3 de 2011, ni el remake de 2023: el DLL engancha `bio4.exe` dentro de `Bin32` y en cualquier otra versión no tiene a qué engancharse.

**Compilaciones compatibles:** `1.0.6`, la de 2014, y `1.1.0`, la actualización de febrero de 2018, incluida la japonesa `1.0.6j`, la alemana censurada `1.0.6g` y la de depuración. La versión se lee de la cadena que imprime la pantalla de título. Cualquier otra compilación, como la antigua `1.0.2`, muestra un diálogo de "This version of Resident Evil 4 is not supported" y el DLL se desactiva en lugar de engancharse a ciegas.

## Diferencias respecto a 1.9.1

Todas las correcciones y ajustes del plugin original siguen estando (la lista completa está en [Funciones](#funciones)). Sobre esa base, esta compilación añade:

| Cambio | Detalle |
| --- | --- |
| **Interfaz en ocho idiomas** | English, 简体中文, 繁體中文, 日本語, 한국어, Español, Français y Deutsch. Traducidos el menú, cada opción y tooltip, la consola, el entrenador, el editor de flags y todas las ventanas de depuración. |
| **Glifos por idioma** | Cada idioma se dibuja con su propia cadena de fuentes del sistema (微软雅黑 para simplificado, 微軟正黑體 para tradicional, 游ゴシック para japonés, 맑은 고딕 para coreano) en lugar de una tipografía CJK común, así que no se incluye ningún archivo de fuente. |
| **Datos del juego traducidos** | 275 nombres de objetos y armas, 15 categorías, trajes, nombres de dificultad, 359 nombres de salas, 12 categorías de flags y 81 descripciones de flags. |
| **Búsqueda multilingüe** | Cada cuadro de búsqueda coincide con el original en inglés y con la traducción: `Water`, `水面` o `물` encuentran la misma fila. |
| **Entrada por IME** | El texto chino, japonés y coreano escrito con un IME se lee como Unicode en lugar de byte a byte. |
| **Página Acerca de** | Versión, autor, licencia y crédito al proyecto original, con botones para buscar actualizaciones, abrir el repositorio y reportar un problema. |
| **Conexión solo a petición** | El antiguo actualizador en segundo plano ya no está; la única petición saliente es la que hace la página Acerca de al pulsar su botón. |
| **Menú más legible** | Título más grande con la versión en una línea aparte, etiquetas de la barra lateral en negrita, un encabezado y una línea en cada página, descripciones en gris suave. El control `+` / `-` de tamaño de letra se ha eliminado: se trababa en cada pulsación y deformaba la maquetación. |
| **Aspecto a tu gusto** | Nueva página **Interfaz**: opacidad de panel, tarjetas y texto por separado, sombra de texto con su propia intensidad, desenfoque real del fondo, ocho colores de tema con selector libre para el último, esquinas redondeadas y borde opcional. |
| **En vivo y reversible** | Todo lo de esa página cambia el menú mientras arrastras, sin reiniciar ni reabrir, y un botón devuelve el conjunto al aspecto de fábrica. |

## Aspecto

Todo lo que se ve del menú está en **F1 → Interfaz**. Los cambios se aplican al mover el control y nada de esa página toca el juego.

| Control | Qué hace | Valor de fábrica |
| --- | --- | --- |
| Color del tema | Botones, pestañas, deslizadores, marcas y borde. Siete ajustes — Carmesí, Azul, Verde azulado, Esmeralda, Violeta, Ámbar, Pizarra — más una muestra arcoíris que abre la rueda de color. | Azul |
| Borde del panel | Un marco fino del color del tema alrededor de todo el panel, con grosor propio. | activo, 1,4 px |
| Esquinas del panel | Un solo valor de redondeo compartido por el panel, el desenfoque y el borde, así que no pueden separarse. | 8,5 px |
| Opacidad del fondo | Lo sólido que es el panel, independiente de las tarjetas de dentro. | 65% |
| Opacidad de los controles | La tarjeta detrás de cada opción y las casillas que lleva. Los deslizadores conservan su propia base para no volverse barras sólidas. | 70% |
| Opacidad del texto | Atenúa solo el texto; el panel y las tarjetas se quedan igual. | 100% |
| Sombra del texto | Un contorno oscuro detrás de cada letra, con intensidad propia, para paneles muy transparentes. | activo, 35% |
| Desenfoque del fondo | Desenfoca el juego tras el panel a un cuarto de resolución, así que el coste sigue siendo mínimo. | activo |

El panel lo dibuja ahora el propio plugin, y de ahí sale el resto: el tirador de tamaño de la esquina inferior derecha es un solo corchete que sigue el redondeo, y la barra de desplazamiento ya no es la de ImGui — un mango corto que se atenúa con la opacidad de los controles, sin canal gris ni máscara negra.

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

`LangVer` registra el orden de los números. Un `language.ini` escrito por una compilación anterior se migra solo al cargarse, así que no hace falta borrar el archivo; tras el cambio de orden solo el inglés, el chino simplificado y el chino tradicional conservan su número.

Los glifos CJK salen de fuentes del sistema en lugar de archivos incluidos, así que la descarga mantiene el tamaño del plugin original: la única tipografía incrustada es la latina que ya traía el proyecto original. Si no se puede resolver la cadena de fuentes de un idioma, ese idioma se oculta del desplegable, y un valor desconocido en `language.ini` vuelve al inglés.

> **Sobre las traducciones.** Los textos de la interfaz y las versiones de este README se redactaron con traducción automática y herramientas de lenguaje con IA, y después se revisaron y corrigieron a mano. No son traducciones profesionales. Si algo suena mal en tu idioma, abre un issue o manda un pull request.

## Instalación

**Descarga:** toma el `.zip` de la [última versión](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest); no hace falta compilar nada, es un `dinput8.dll` que se copia y ya.

Requiere la versión de Steam de 2014, compilación `1.0.6` o `1.1.0`, con Windows 10 u 11. El juego es de 32 bits; el remake de 2023 no es compatible.

1. Cierra el juego.
2. Abre `Steam\steamapps\common\Resident Evil 4\Bin32`.
3. Extrae en esa carpeta:
   - `dinput8.dll`
   - `dinput8.ini`
   - la carpeta `re4_tweaks` completa, incluido `re4_tweaks/language.ini`
4. Inicia el juego y pulsa **F1** para abrir el menú de configuración.

Todas las opciones también se pueden editar a mano en `dinput8.ini`; el archivo se explica solo.

**Actualizar una instalación existente** — copia solo `dinput8.dll`. Tus ajustes viven en `dinput8.ini` y el idioma en `re4_tweaks/language.ini`; ambos se crean en el primer arranque y desde entonces son tuyos. Si cambias solo la DLL, todo lo que hayas ajustado se mantiene, y las opciones que añada una actualización empiezan en su nuevo valor por defecto. Los dos archivos del zip son los **valores por defecto**: extraerlo entero encima reinicia tus ajustes y tu idioma.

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
