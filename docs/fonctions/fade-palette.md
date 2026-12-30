# Fondus et palettes

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

`Fade_SetMode` (`0x0204ee30`) choisit les calques et la couleur (0 noir, 1 blanc), puis `Fade_StartOut` (`0x0204ee58`) ferme et `Fade_StartIn` (`0x0204eea4`) ouvre. `Palette_...` charge les couleurs et anime les cycles.

### Pour un mod

- **Fondus plus rapides** : accrochez `Fade_StartOut` (`0x0204ee58`) et `Fade_StartIn` (`0x0204eea4`) pour changer leur durée ; ne les supprimez pas, le jeu attend leur fin avec `Fade_IsActive` (`0x0204ed28`).
- **Teinter un fond** : modifiez la palette juste après `Palette_LoadBgFile` (`0x0203f298`).

## Toutes les fonctions

49 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [itcm](#itcm).

### main

Module principal, toujours chargé, 48 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `s32 CFadeControllerParams_Dtor(s32 arg0)` | `0x0201c6b4` | Destructeur des paramètres de CFadeController : appelle seulement le destructeur de base et renvoie l’adresse reçue. | sûr |
| `M2C_UNK **CFadeController_Dtor(M2C_UNK **arg0)` | `0x0201d888` | Destructeur du contrôleur de fondu de transparence d’un acteur (type 0x46) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CFadeController_DeletingDtor(u8 **arg0)` | `0x0201d8b8` | Destructeur avec suppression du contrôleur de fondu de transparence d’un acteur (type 0x46) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CFadeController_GetParams(s32 arg0)` | `0x0201d8f0` | Renvoie l’adresse des paramètres (+0x18) du contrôleur de fondu de transparence d’un acteur (type 0x46). | sûr, original |
| `void CFadeController_OnActivate(u8 *arg0)` | `0x0201d8f8` | Prépare le fondu : compteur à zéro, durée, acteur par défaut, mémorise si son interaction est active et réserve l’alpha du matériau. | sûr, original |
| `void CFadeController_Update(Self *self)` | `0x0201d968` | Interpole l’opacité de l’acteur (+0x210, 0 à 31) et, si demandé, de ses objets tenus ; coupe ou supprime l’interaction pendant le fondu. | sûr, original |
| `void CFadeController_SetParams(void *arg0, void *arg1)` | `0x0201dbdc` | Règle le contrôleur de fondu de transparence d’un acteur (type 0x46) : copie acteur (+0x10), opacités de départ (+0x14) et d’arrivée (+0x18), durée (+0x1C), sens inversé (+0x20) et options (+0x21 à +0x23). | sûr, original |
| `void *CFadeController_Ctor(void *arg0, void *arg1)` | `0x0201dc48` | Constructeur du contrôleur de fondu de transparence d’un acteur (type 0x46) : par défaut fait disparaître son propre acteur en 32 images. | sûr, original |
| `void *CFadeControllerParams_Ctor(void *arg0)` | `0x0201dcf0` | Constructeur des paramètres de CFadeController : opacité de 1.0 (+0x14) à 0 (+0x18) en 32 images (+0x1C) ; +0x20 = 1 inverse, +0x22 supprime l’interaction, +0x23 inclut les objets tenus. | sûr |
| `void Bg_CopyFilePalette(void *arg0, void *arg1, s32 arg2, s32 arg3)` | `0x0203de20` | Copie vers arg0 jusqu'à arg3 couleurs de la palette du fichier de fond arg1 de rom.bin, à partir de la couleur arg2. | sûr |
| `void Palette_UpdateFade(Fade *e)` | `0x0203e648` | Avance d'un pas un fondu de palette (0x18 octets) vers ses couleurs cibles, puis le libère ou passe à la palette suivante. | sûr |
| `u8 Palette_AddFade(s8 arg0, s16 arg1, u8 arg2, u8 arg3, s32 arg4, u16 arg5, s32 arg6)` | `0x0203e8ac` | Ajoute un fondu : arg0 première couleur, arg1 nombre, arg2 étapes, arg3 délai, arg4 drapeaux, arg5 fichier rom.bin, arg6 décalage ; renvoie l'indice. | sûr |
| `s32 Palette_AddFadeSequence(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5, s32 arg6, s32 arg7)` | `0x0203e98c` | Ajoute un fondu qui enchaîne arg7 palettes de 16 couleurs ; mêmes premiers arguments que Palette_AddFade. | sûr |
| `void Palette_AddCycles(List *l)` | `0x0203e9e8` | Ajoute les rotations de couleurs de la liste arg0 : première couleur, nombre, délai et drapeaux pour chacune. | sûr |
| `void Palette_FlushObjQueue(void)` | `0x0203ead4` | Pendant le VBlank, copie en VRAM les palettes de sprites mises en attente pour l'écran courant. | sûr |
| `void Palette_UploadEffects(void)` | `0x0203eb9c` | Pendant le VBlank, envoie en VRAM les couleurs modifiées par les rotations et les fondus. | sûr |
| `void Palette_UpdateEffects(void)` | `0x0203ed6c` | Avance chaque image les 12 rotations de couleurs et les 12 fondus de palette de l'écran courant. | sûr |
| `void Palette_ResetEffects(void)` | `0x0203eed4` | Supprime rotations, fondus et copies en attente de l'écran courant et libère leurs fichiers. | sûr |
| `void Palette_QueueObjFile(s32 a0, u16 a1, u16 a2)` | `0x0203efec` | Met en attente pour le prochain VBlank la palette de sprites arg0 de rom.bin, à la couleur arg1, sur arg2 couleurs. | sûr |
| `void Palette_LoadObjData(M2C_UNK arg0, s32 arg1, s32 arg2)` | `0x0203f05c` | Copie arg2 couleurs depuis arg0 dans la palette des sprites à partir de la couleur arg1. | sûr |
| `void Palette_LoadObjFileAt(s32 resource, s32 offset, s32 index, s32 count)` | `0x0203f0c8` | Charge arg3 couleurs du fichier rom.bin arg0, décalage arg1 octets, dans la palette des sprites à la couleur arg2. | sûr |
| `void Palette_LoadObjFile(s32 arg0, s32 arg1, s32 arg2)` | `0x0203f144` | Charge arg2 couleurs du fichier rom.bin arg0 dans la palette des sprites à la couleur arg1. | sûr |
| `void Palette_LoadBgData(M2C_UNK arg0, s32 arg1, s32 arg2)` | `0x0203f1b8` | Copie arg2 couleurs depuis arg0 dans la palette des fonds à partir de la couleur arg1. | sûr |
| `void Palette_LoadBgFileAt(void *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x0203f220` | Charge arg3 couleurs du fichier rom.bin arg0, décalage arg1 octets, dans la palette des fonds à la couleur arg2. | sûr |
| `void Palette_LoadBgFile(s32 arg0, s32 arg1, s32 arg2)` | `0x0203f298` | Charge arg2 couleurs du fichier rom.bin arg0 dans la palette des fonds à la couleur arg1. | sûr |
| `void Palette_Init(void)` | `0x0203f308` | Alloue pour chaque écran les copies des palettes de fond et de sprites et vide tous les effets. | sûr |
| `void Palette_UpdateAnimations(void)` | `0x0203f514` | Met à jour toutes les animations de palette de la liste donnée (une liste par écran, gPaletteAnims (0x02139c3c)). | sûr |
| `void Palette_UpdateAnimation(u8 *arg0)` | `0x0203f55c` | Avance le temps de l'animation de palette arg0 et inverse sa vitesse aux bornes 0 et 1 (aller-retour). | sûr |
| `void Palette_SetAnimationTime(Pal *p, Fx32 t, s32 force)` | `0x0203f628` | Calcule les couleurs de l'animation arg0 au temps arg1 (0 à 0x1000) entre deux clés ; arg2 force le calcul. | sûr |
| `s32 Palette_StopAnimation(s32 arg0)` | `0x0203f878` | Retire l'animation de palette arg0 de la liste de l'écran courant et la renvoie. | sûr |
| `void *Palette_StartAnimation(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x0203f8b8` | Démarre l'animation arg0 : arg1 couleurs de sortie, arg2 palettes sources, arg3 table des clés, arg4 vitesse. | sûr |
| `void Screen_SetMainBrightness(M2C_UNK arg0)` | `0x02045314` | Règle la luminosité générale de l'écran principal à arg0 (registre 0x0400006C). | sûr |
| `void Screen_SetSubBrightness(M2C_UNK arg0)` | `0x0204532c` | Règle la luminosité générale de l'écran secondaire à arg0 (registre 0x0400106C). | sûr |
| `s32 Fade_StepToWhite(s32 arg0)` | `0x0204e814` | Avance d'un pas de 2 le fondu vers le blanc (luminosité jusqu'à +16) ; renvoie 0 quand il est terminé. | sûr |
| `s32 Fade_StepFromWhite(s32 arg0)` | `0x0204e938` | Avance d'un pas de 2 le retour depuis le blanc (luminosité vers 0) ; renvoie 0 quand il est terminé. | sûr |
| `s32 Fade_StepToBlack(s32 arg0)` | `0x0204ea5c` | Avance d'un pas de 2 le fondu vers le noir (luminosité jusqu'à -16) ; renvoie 0 quand il est terminé. | sûr |
| `s32 Fade_StepFromBlack(s32 arg0)` | `0x0204eb80` | Avance d'un pas de 2 le retour depuis le noir (luminosité vers 0) ; renvoie 0 quand il est terminé. | sûr |
| `s32 Fade_IsAnyActive(void)` | `0x0204eca4` | Renvoie 1 si un fondu est en cours sur l'un ou l'autre écran. | sûr |
| `s32 Fade_IsActive(void)` | `0x0204ed28` | Renvoie 1 si un fondu est en cours sur l'écran courant (gFades (0x0213d920), 0x20 octets par écran). | sûr |
| `s32 Fade_Update(void)` | `0x0204ed50` | Avance le fondu de l'écran courant, en ouverture (bit 1) ou fermeture (bit 2), et efface ses drapeaux à la fin. | sûr |
| `void Fade_SetMode(s32 arg0, s32 arg1)` | `0x0204ee30` | Règle le fondu de l'écran courant : arg0 = calques touchés (0x3F tout l'écran), arg1 = 0 noir ou 1 blanc. | sûr |
| `void Fade_StartOut(void)` | `0x0204ee58` | Lance le fondu de fermeture de l'écran courant, vers le noir ou le blanc selon le mode réglé. | sûr |
| `void Fade_StartIn(void)` | `0x0204eea4` | Lance le fondu d'ouverture de l'écran courant, depuis le noir ou le blanc selon le mode réglé. | sûr |
| `void Fade_SetBrightness(s32 arg0, s32 arg1)` | `0x0204ef80` | Fixe immédiatement la luminosité du fondu de l'écran courant à arg1 (-16 noir, 16 blanc). | sûr |
| `void Fade_Init(void)` | `0x0204efa8` | Règle au démarrage le fondu des deux écrans : tout l'écran (0x3F), mode blanc, aucun fondu en cours. | sûr |
| `u16 Palette_LerpColor(u16 from, u16 to, Fx32 t)` | `0x020855b4` | Mélange deux couleurs BGR555 (arg0 vers arg1) selon la proportion Fx32 arg2 et renvoie la couleur obtenue. | sûr |
| `void Palette_CopyColor(u16 *arg0, u16 *arg1)` | `0x02085d30` | Copie une couleur 16 bits de *arg1 vers *arg0. | sûr |
| `void CMusicGame_UpdatePulseColors(Obj *o)` | `0x020a58c4` | Mélange deux couleurs de la palette 0x13CE selon le temps du battement (+0x8E0 modulo 4) pour faire clignoter en rythme des sprites du mixeur. | sûr |

### itcm

ITCM (mémoire rapide), toujours chargé, 1 fonction.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void Fade_QueueBrightness(s32 arg0)` | `0x01ffb1f0` | Range la luminosité demandée pour un écran dans gPendingDisplay (0x027e00c4) et lève un indicateur ; elle est appliquée au prochain VBlank. | sûr |
