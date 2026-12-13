<div align="center">

# RE4 Tweaks Reloaded

**Corrections, réglages d'affichage et interface entièrement traduite pour la version UHD de Resident Evil 4.**

[![download](https://img.shields.io/github/v/release/SkyearGuan/re4_tweaks_reloaded?style=flat-square&label=download&color=2ea44f)](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest)
[![build](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml/badge.svg)](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml)
[![Plateforme](https://img.shields.io/badge/platform-Windows%20x86-lightgrey?style=flat-square)](#installation)
[![Langues](https://img.shields.io/badge/languages-8-orange?style=flat-square)](#langues)
[![Licence](https://img.shields.io/badge/license-zlib--style-green?style=flat-square)](../../LICENSE)

[English](../../README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md)

</div>

---

## À propos

RE4 Tweaks Reloaded est une suite indépendante de [re4_tweaks](https://github.com/nipkownix/re4_tweaks) de **nipkownix**, repartant du code de la version 1.9.1.

Les correctifs et réglages sont ceux du plugin d'origine ; cette liste plus bas n'a pas été réécrite. Ce que cette version ajoute, c'est la localisation : une interface traduite, un rendu des glyphes par langue et une saisie de texte qui accepte les IME.

Le projet n'est pas affilié à Capcom. Il ne contient aucune ressource du jeu : c'est un unique `dinput8.dll` qui s'accroche au jeu à l'exécution.

## Nouveautés de la version 2.1

| Changement | Détail |
| --- | --- |
| **Interface coréenne** | Une colonne coréenne a été ajoutée à toutes les tables : le menu, la liste d'objets du trainer, les noms de salles et les descriptions de flags passent en 한국어, aux côtés des sept autres langues. |
| **Page À propos** | Nouvelle page dans la barre latérale : version, présentation du plugin, auteur, licence, crédit au projet d'origine, et des boutons pour vérifier les mises à jour, ouvrir le dépôt et signaler un problème. |
| **Vérification des mises à jour fonctionnelle** | Elle lit directement `releases/latest` et suit la redirection elle-même ; sans réseau, elle prévient au bout du délai. Une version plus récente ouvre une boîte de dialogue avec le lien de téléchargement, sinon la page indique que tout est à jour. |
| **Hiérarchie plus lisible** | Titre plus grand avec la version sur sa propre ligne, onglets en gras, un en-tête souligné en haut de chaque page et des descriptions dans un gris plus doux. |
| **Boutons de taille de police supprimés** | Le `+` / `-` en haut à gauche saccadait et déformait la mise en page ; il a été retiré, ainsi que le réglage `FontSizeScale`. |
| **Ordre des langues fixe** | English, 简体中文, 繁體中文, 日本語, 한국어, Español, Français, Deutsch : le même ordre dans le menu déroulant et dans `language.ini`. |

## Nouveautés de la version 2.0

| Changement | Détail |
| --- | --- |
| **Interface entièrement traduite** | Tous les menus, options, infobulles, pages du trainer, l'éditeur de flags et les fenêtres de débogage sont traduits en English, 日本語, 简体中文, 繁體中文, Español, Français et Deutsch. |
| **Glyphes par langue** | Chaque langue est dessinée avec sa propre police système —微软雅黑 pour le chinois simplifié, 微軟正黑體 pour le traditionnel, 游ゴシック pour le japonais— au lieu d'une police CJK commune. |
| **Données du jeu traduites** | Noms d'objets et d'armes, filtres de catégorie, costumes, difficultés, les 352 noms de salles, catégories et descriptions de flags sont traduits en chinois et en japonais. |
| **Recherche multilingue** | Chaque champ de recherche compare l'original anglais *et* les traductions à la fois : tape `Water`, `水面` ou `水面の` et tu obtiens la même ligne. |
| **Saisie IME corrigée** | Le texte chinois et japonais saisi via un IME est décodé en Unicode au lieu d'être lu octet par octet. Les paires d'octets DBCS comme les points de code complets sont gérés. |
| **Aucune connexion en arrière-plan** | L'ancien système de mise à jour automatique a disparu. La seule requête sortante vient du bouton « Vérifier les mises à jour » de la page À propos, et seulement quand on le presse. |

## Captures d'écran

<p align="center">
  <a href="../images/menu-zh-cn.webp"><img src="../images/menu-zh-cn.webp" width="32%" alt="Menu de configuration en chinois simplifié"></a>
  <a href="../images/menu-ja.webp"><img src="../images/menu-ja.webp" width="32%" alt="Menu de configuration en japonais"></a>
  <a href="../images/trainer-zh-cn.webp"><img src="../images/trainer-zh-cn.webp" width="32%" alt="Trainer traduit avec les noms d'objets traduits"></a>
</p>

## Langues

La langue de l'interface se choisit dans le menu du jeu (**F1 → Language**) et est enregistrée dans `re4_tweaks/language.ini` :

```ini
[IMGUI]
Language=6
LangVer=3
```

| Valeur | Langue | Police utilisée pour les glyphes CJK |
| --- | --- | --- |
| `0` | English *(par défaut)* | — |
| `1` | 简体中文 | 微软雅黑 / 黑体 / 等线 / 宋体 |
| `2` | 繁體中文 | 微軟正黑體 / 細明體 |
| `3` | 日本語 | 游ゴシック / Meiryo / MS ゴシック |
| `4` | 한국어 | 맑은 고딕 / 굴림 / 바탕 |
| `5` | Español | — |
| `6` | Français | — |
| `7` | Deutsch | — |

Les valeurs ont changé en 2.1. Un ancien `language.ini` est migré automatiquement grâce à sa clé `LangVer`, il n'y a donc pas besoin de supprimer le fichier : l'anglais, le chinois simplifié et le chinois traditionnel gardent leur numéro, tandis que le japonais, l'espagnol, le français et l'allemand ont bougé.

Les glyphes CJK viennent des polices système et non de fichiers embarqués : le téléchargement garde donc la taille du plugin d'origine, la seule police intégrée étant celle du latin déjà fournie en amont. Si la chaîne de polices d'une langue ne peut pas être résolue, cette langue disparaît du menu déroulant, et une valeur inconnue dans `language.ini` revient à l'anglais.

> **À propos des traductions.** Les textes de l'interface et les versions de ce README ont été rédigés à l'aide de traduction automatique et d'outils linguistiques à IA, puis relus et corrigés à la main. Ce ne sont pas des traductions professionnelles. Si une phrase sonne mal dans votre langue, ouvrez une issue ou envoyez une pull request.

## Installation

**Téléchargement :** prends le `.zip` de la [dernière version](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest) — aucun outil de compilation n'est nécessaire, c'est une `dinput8.dll` à copier.

Nécessite la version Steam de **Resident Evil 4 (2005) / UHD** — Windows 10 ou 11, jeu 32 bits.

1. Ferme le jeu.
2. Ouvre `Steam\steamapps\common\Resident Evil 4\Bin32`.
3. Extrais dans ce dossier :
   - `dinput8.dll`
   - `dinput8.ini`
   - le dossier `re4_tweaks` complet, y compris `re4_tweaks/language.ini`
4. Lance le jeu et appuie sur **F1** pour ouvrir le menu de configuration.

Chaque option peut aussi être modifiée à la main dans `dinput8.ini` ; le fichier s'explique de lui-même.

**Linux / Proton** — ajoute ceci aux options de lancement du jeu :

```
WINEDLLOVERRIDES="dinput8=n,b" %command%
```

**Autre mod utilisant `dinput8.dll`** — deux plugins ne peuvent pas porter le même nom de fichier. Si tu utilises aussi *Ultimate Trainer Companion* de Raz0r ou un autre mod `dinput8`, renomme celui-ci en `winmm.dll` ou `xinput1_3.dll` et renomme son ini de la même façon.

**Désinstallation** — supprime `dinput8.dll`, `dinput8.ini` et le dossier `re4_tweaks`. Les sauvegardes et les réglages du jeu ne sont pas touchés.

## Fonctionnalités

Tout ce que faisait le plugin d'origine est toujours là.

<details>
<summary><b>Affichage et performances</b></summary>

- Augmenter le champ de vision (FOV)
- Corriger le format ultra-large (21:9 et 32:9)
- Supprimer les bandes noires en 16:10
- Corriger la mise à l'échelle DPI et les problèmes de résolution en DPI élevé
- Désactiver la synchronisation verticale
- Corriger l'écran noir en plein écran sur les écrans qui ne sont pas en 60 Hz
- Corriger l'image floue (précision du vertex buffer)
- Désactiver le grain de film
- Activer le flou GC et le flou de lunette GC
- Mode fenêtré sans bordures
- Remplacer le limiteur de frames par un modèle moins gourmand en CPU
- Rendu Vulkan via DXVK
- Corrections DirectX 9 multithread
- EnableFastMath, PrecacheModels, RaiseVertexAlloc, RaiseInventoryAlloc
</details>

<details>
<summary><b>Entrées</b></summary>

- Rotation à la souris (style RE5)
- Entrée souris brute
- Retourner les objets de l'inventaire au clavier et à la souris
- Figures de jet-ski au clavier et à la souris
- Touches QTE réassignables avec les invites à l'écran correspondantes
- Sensibilité de la manette et zone morte XInput
- Détacher la caméra de la visée, corriger le zoom et la mise au point du sniper
- Corriger le bug du sélecteur souris « Retry/Load »
- Recharger sans viser
- Sprint en bascule
</details>

<details>
<summary><b>Gameplay, corrections et restauration</b></summary>

- Corrections 60 FPS (objets qui tombent, portes, tiroirs, timing des QTE, demi-tour, physique d'Ashley)
- Couleur du laser personnalisable, y compris le laser arc-en-ciel
- Restaurer la transparence de l'écran de ramassage
- Désactiver la teinte orange défectueuse de Filter03
- Curseurs séparés pour la musique, les effets et les cinématiques
- Restaurer les vidéos de démonstration
- Mode NTSC
- Passer les logos d'introduction
- Angles de caméra fixes d'Ashley réservés à la version japonaise
- Tenue mafieuse de Leon dans les cinématiques
- Forcer le niveau de violence, Ashley blindée silencieuse, suplex d'Ashley
- Demi-tour rapide avec le Matilda
- Icône de touche de secours pour les claviers non US
- Transfert de sauvegardes (vérification du SteamID supprimée)
- Patch 4 Go appliqué automatiquement
</details>

<details>
<summary><b>Modding et débogage</b></summary>

- Activer le menu de débogage inutilisé (« tool menu ») avec des entrées supplémentaires
- Hooks ModExpansion (vitesse et taille des ennemis à l'apparition)
- Prise en charge des paramètres de ligne de commande
- Correction du glitch de Ditman
- Désactiver les QTE / le matraquage automatique des QTE
- Prise en charge des vidéos SFD haute résolution
- **Trainer** — santé, munitions, gestionnaire d'objets, éditeur de flags, saut de salle et plus encore, entièrement traduit
</details>

## Compiler depuis les sources

Visual Studio 2022 avec la charge de travail **Développement Desktop en C++** est nécessaire.

```bat
git clone https://github.com/SkyearGuan/re4_tweaks_reloaded.git
cd re4_tweaks_reloaded
msbuild re4_tweaks.sln /p:Configuration=Release /p:Platform=Win32 /p:PostBuildEventUseInBuild=false
```

La compilation produit `Release\dinput8.dll`. Pour assembler un dossier distribuable :

```bat
copy settings\settings.ini dinput8.ini
xcopy /E /I dist\Bin32\re4_tweaks Release\re4_tweaks
```

Toutes les bibliothèques tierces sont intégrées sous `external/`, aucune initialisation de sous-module n'est nécessaire. `dllmain/gitparams.h` est généré à partir de la révision git courante pendant la compilation et n'est pas versionné.

Les traductions ne sont jamais modifiées dans l'en-tête généré. La source unique de vérité est `tools/i18n/data/strings.tsv` ; après modification, lance :

```powershell
pwsh -File tools/i18n/generate.ps1
```

Le script vérifie chaque format `printf` par rapport à l'original anglais et réécrit `dllmain/ImGuiI18n.h`. La disposition des colonnes et les étapes pour ajouter une langue sont dans [docs/LANGUAGES.md](../LANGUAGES.md).

Publier une nouvelle version — montée de version, étiquette et paquet joint automatiquement — est décrit dans [docs/RELEASING.md](../RELEASING.md).

## Limitations connues

- Le code part de la version **1.9.1** d'origine. Les commits suivants ne sont pas encore fusionnés.
- Le rendu des glyphes dépend des polices système. Sur une installation Windows sans polices CJK, ces langues ne peuvent pas être sélectionnées.
- La fenêtre de candidats de l'IME ne suit pas le champ de texte, et la chaîne en composition n'apparaît qu'une fois validée. C'est une limite de l'interface en mode immédiat, pas des traductions.
- Testé sous Windows 10 et 11 avec la version Steam. Les autres versions de boutique ne sont pas testées.

## Remerciements

- **nipkow / [nipkownix](https://github.com/nipkownix)** — auteur du [re4_tweaks](https://github.com/nipkownix/re4_tweaks) original.
- **[emoose](https://github.com/emoose)** — le reverse engineering et les recherches derrière la plupart des correctifs.
- **MeganGrass** — aide en reverse engineering.
- Tous les contributeurs du projet d'origine dont les patches sont toujours dans ce code.

Code tiers inclus : [Dear ImGui](https://github.com/ocornut/imgui), [spdlog](https://github.com/gabime/spdlog), [SimpleIni](https://github.com/brofield/simpleini), [DirectXMath](https://github.com/microsoft/DirectXMath), [nlohmann/json](https://github.com/nlohmann/json), [injector](https://github.com/thelink2012/injector), [ModUtils](https://github.com/CookiePLMonster/ModUtils), [Logging](https://github.com/elishacloud/Logging), [ImGuiFileDialog](https://github.com/aiekick/ImGuiFileDialog), [freetype](https://freetype.org/), [miniz](https://github.com/richgel999/miniz), [DXVK](https://github.com/doitsujin/dxvk).

## Licence

Publié sous la même licence de style zlib que le projet d'origine — voir [LICENSE](../../LICENSE). Ceci est une version modifiée de re4_tweaks ; les changements sont documentés dans [CHANGELOG.md](../../CHANGELOG.md) et [NOTICE.md](../../NOTICE.md), comme la licence l'exige.
