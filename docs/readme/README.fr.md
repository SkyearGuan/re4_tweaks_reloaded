<div align="center">

# RE4 Tweaks Reloaded

**Corrections, réglages d'affichage et interface entièrement traduite pour la version Steam de 2014 de Resident Evil 4.**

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

Les correctifs et réglages sont ceux du plugin d'origine ; cette liste plus bas n'a pas été réécrite. Ce que cette version ajoute, c'est la localisation — une interface traduite, un rendu des glyphes par langue et une saisie de texte qui accepte les IME —, plus une page À propos avec vérification de version et un menu réorganisé pour être plus lisible.

Le projet n'est pas affilié à Capcom. Il ne contient aucune ressource du jeu : c'est un unique `dinput8.dll` qui s'accroche au jeu à l'exécution.

## Le jeu visé

Une seule version : celle pour Windows publiée par Capcom sur Steam en février 2014, **app 254700**. Elle est sortie sous le nom **Resident Evil 4 Ultimate HD Edition** et a été renommée **Resident Evil 4 (2005)** sur la boutique Steam le 22 décembre 2022 ; les boutiques japonaise et coréenne l'affichent comme **Biohazard 4 (2005)**. La communauté des mods dit simplement *RE4 UHD*.

Ce n'est ni le portage PC de 2007, ni le remaster Xbox 360 / PlayStation 3 de 2011, ni le remake de 2023 : la DLL accroche `bio4.exe` dans `Bin32` et n'a rien à accrocher ailleurs.

**Versions du jeu prises en charge :** `1.0.6`, celle de 2014, et `1.1.0`, la mise à jour de février 2018, y compris la japonaise `1.0.6j`, l'allemande censurée `1.0.6g` et la version de débogage. La version est lue dans la chaîne affichée par l'écran titre. Toute autre version, comme l'ancienne `1.0.2`, affiche un message « This version of Resident Evil 4 is not supported » et la DLL se désactive au lieu de s'accrocher à l'aveugle.

## Différences par rapport à 1.9.1

Toutes les corrections et tous les réglages du plugin d'origine sont conservés (la liste complète se trouve dans [Fonctionnalités](#fonctionnalités)). Par-dessus, cette compilation ajoute :

| Changement | Détail |
| --- | --- |
| **Interface en huit langues** | English, 简体中文, 繁體中文, 日本語, 한국어, Español, Français et Deutsch. Le menu, chaque option et infobulle, la console, le trainer, l'éditeur de flags et toutes les fenêtres de débogage sont traduits. |
| **Glyphes par langue** | Chaque langue est dessinée avec sa propre chaîne de polices système (微软雅黑 pour le chinois simplifié, 微軟正黑體 pour le traditionnel, 游ゴシック pour le japonais, 맑은 고딕 pour le coréen) au lieu d'une police CJK commune : aucun fichier de police n'est livré. |
| **Données du jeu traduites** | 275 noms d'objets et d'armes, 15 catégories, costumes, noms de difficulté, 359 noms de salles, 12 catégories de flags et 81 descriptions de flags. |
| **Recherche multilingue** | Chaque champ de recherche correspond à l'original anglais et à la traduction : `Water`, `水面` ou `물` trouvent la même ligne. |
| **Saisie par IME** | Le texte chinois, japonais et coréen saisi via un IME est lu en Unicode au lieu d'être lu octet par octet. |
| **Page À propos** | Version, auteur, licence et crédit au projet d'origine, avec des boutons pour rechercher des mises à jour, ouvrir le dépôt et signaler un problème. |
| **Connexion à la demande** | L'ancien programme de mise à jour en arrière-plan a disparu ; la seule requête sortante est celle que fait la page À propos quand on appuie sur son bouton. |
| **Menu plus lisible** | Titre plus grand avec la version sur sa propre ligne, libellés de la barre latérale en gras, un titre et un filet en haut de chaque page, descriptions en gris adouci. Le réglage `+` / `-` de taille de police est supprimé : il saccadait à chaque appui et déformait la mise en page. |
| **Une apparence à régler** | Nouvelle page **Interface** : opacité du panneau, des cartes et du texte séparément, ombre du texte avec son intensité, vrai flou d'arrière-plan, huit couleurs de thème plus un choix libre pour la dernière, coins arrondis et cadre optionnel. |
| **Immédiat et réversible** | Tout ce qui est sur cette page change le menu pendant le glissement, sans redémarrage ni réouverture, et un bouton remet l'ensemble dans son état d'origine. |

## Apparence

Tout ce qui fait l'allure du menu se règle dans **F1 → Interface**. Les changements s'appliquent pendant le réglage et rien sur cette page ne touche au jeu.

| Réglage | Effet | Valeur d'origine |
| --- | --- | --- |
| Couleur du thème | Boutons, onglets, curseurs, coches et cadre. Sept préréglages — Cramoisi, Azur, Bleu canard, Émeraude, Violet, Ambre, Ardoise — plus une pastille arc-en-ciel qui ouvre la roue chromatique. | Azur |
| Cadre du panneau | Un filet fin de la couleur du thème autour du panneau, avec son épaisseur. | activé, 1,4 px |
| Coins du panneau | Une seule valeur d'arrondi partagée par le panneau, le flou et le cadre : les trois ne peuvent pas se désaligner. | 8,5 px |
| Opacité du fond | La solidité du panneau lui-même, indépendamment des cartes qu'il contient. | 65 % |
| Opacité des contrôles | La carte derrière chaque option et les cases qu'elle porte. Les curseurs gardent leur propre base pour ne jamais devenir des barres opaques. | 70 % |
| Opacité du texte | N'atténue que le texte ; le panneau et les cartes restent en place. | 100 % |
| Ombre du texte | Un contour sombre derrière chaque glyphe, avec son intensité, pour les panneaux très transparents. | activé, 35 % |
| Flou du fond | Floute le jeu derrière le panneau au quart de la résolution, le coût reste donc négligeable. | activé |

Le panneau est désormais dessiné par le plugin, et c'est ce qui rend le reste possible : la poignée de redimensionnement en bas à droite est une seule équerre qui suit l'arrondi, et la barre de défilement n'est plus celle d'ImGui — un curseur court qui s'atténue avec l'opacité des contrôles, sans rigole grise ni masque noir.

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

`LangVer` enregistre l'ordre des numéros. Un `language.ini` écrit par une compilation précédente est migré automatiquement au chargement, il n'y a donc pas besoin de supprimer le fichier ; depuis le changement d'ordre, seuls l'anglais, le chinois simplifié et le chinois traditionnel gardent leur numéro.

Les glyphes CJK viennent des polices système et non de fichiers embarqués : le téléchargement garde donc la taille du plugin d'origine, la seule police intégrée étant celle du latin déjà fournie en amont. Si la chaîne de polices d'une langue ne peut pas être résolue, cette langue disparaît du menu déroulant, et une valeur inconnue dans `language.ini` revient à l'anglais.

> **À propos des traductions.** Les textes de l'interface et les versions de ce README ont été rédigés à l'aide de traduction automatique et d'outils linguistiques à IA, puis relus et corrigés à la main. Ce ne sont pas des traductions professionnelles. Si une phrase sonne mal dans votre langue, ouvrez une issue ou envoyez une pull request.

## Installation

**Téléchargement :** prends le `.zip` de la [dernière version](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest) — aucun outil de compilation n'est nécessaire, c'est une `dinput8.dll` à copier.

Nécessite la version Steam de 2014, build `1.0.6` ou `1.1.0`, sous Windows 10 ou 11. Le jeu est en 32 bits ; le remake de 2023 n'est pas pris en charge.

1. Ferme le jeu.
2. Ouvre `Steam\steamapps\common\Resident Evil 4\Bin32`.
3. Extrais dans ce dossier :
   - `dinput8.dll`
   - `dinput8.ini`
   - le dossier `re4_tweaks` complet, y compris `re4_tweaks/language.ini`
4. Lance le jeu et appuie sur **F1** pour ouvrir le menu de configuration.

Chaque option peut aussi être modifiée à la main dans `dinput8.ini` ; le fichier s'explique de lui-même.

**Mettre à jour une installation existante** — copie uniquement `dinput8.dll`. Tes réglages vivent dans `dinput8.ini`, la langue dans `re4_tweaks/language.ini` ; les deux sont créés au premier lancement puis t'appartiennent. En ne remplaçant que la DLL, tout ce que tu as réglé reste en place, et les options ajoutées par une mise à jour démarrent à leur nouvelle valeur par défaut. Les deux fichiers du zip sont les **valeurs par défaut** : tout extraire par-dessus réinitialise tes réglages et ta langue.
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
