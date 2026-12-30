# Images 2D : fonds et sprites

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Deux familles : les **fonds** (`Bg_...`, quatre calques par écran, 0x74 octets par calque à `0x02139438`) et les **sprites** (`Oam_...`, `CActorSprite_...`). La variable `0x027e0000` dit sur quel écran on travaille ; `Screen_PushCurrent` (`0x02001944`) et `Screen_PopCurrent` (`0x02001914`) la changent.

### Pour un mod

- **Déplacer un calque** : `Bg_SetScrollPixels` (`0x0203c234`) ; le cacher ou le montrer : `Bg_HideLayer` (`0x0203d078`), `Bg_ShowLayer` (`0x0203d0a4`).
- **Placer un sprite** : les champs +0x50 et +0x54 d'un `CActorSprite` sont sa position (0x1000 = 1 pixel).
- Limites par écran : 128 sprites, 16 palettes, 32 rotations.
- Pour ajouter du texte ou une image par-dessus le jeu, l'app offre `nds.on_present` : plus simple, et sans prendre de mémoire vidéo.

## Toutes les fonctions

163 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [itcm](#itcm).

### main

Module principal, toujours chargé, 160 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CActorSprite_UpdateScaleTween(Unk02015484 *obj)` | `0x02015484` | Avance d'une image le changement d'échelle progressif d'un sprite et applique la nouvelle valeur. | sûr |
| `void CActorSprite_StartScaleTween(u8 *arg0, Vec p, s32 arg3)` | `0x020154e4` | Lance un changement d'échelle progressif du sprite vers les valeurs cibles x et y en un nombre d'images donné. | sûr |
| `void CActorSprite_SetScale(Obj *o, Vec2 v, u16 c)` | `0x02015578` | Fixe l'échelle x (+0x30), y (+0x34) et l'angle (+0x40) du sprite, en réservant au besoin un emplacement affine. | sûr |
| `void CActorSprite_FreeAffine(void *arg0)` | `0x020156b0` | Rend l'emplacement affine du sprite et le repasse en affichage normal, sans échelle ni rotation. | sûr |
| `s32 CActorSprite_DrawOam(Obj *o)` | `0x02015980` | Écrit dans l'OAM les cellules du sprite avec position, décalage, palette, priorité et échelle éventuelle. | sûr, original |
| `void Oam_CopyAttributes(Func02015EE8Pair *arg0, Func02015EE8Pair *arg1)` | `0x02015ee8` | Copie les attributs matériels d'un sprite OAM de la source vers la destination. | sûr |
| `u8 CActorSprite_UpdateTiles(Obj *o, s32 arg1)` | `0x02015f04` | Réserve ou partage la mémoire vidéo du sprite grâce au cache de tuiles (0x38 octets par case, +0x4A), puis y charge l'image voulue. | sûr |
| `void CActorSprite_FreeTiles(u8 *arg0)` | `0x02016358` | Libère les tuiles vidéo du sprite, ou diminue le compteur du cache si elles sont partagées. | sûr |
| `s32 CActorSprite_GetFrameVramSize(Obj *o)` | `0x02016468` | Calcule la place nécessaire en mémoire vidéo pour les images de la ressource du sprite. | sûr |
| `s32 CActorSprite_GetAnchorPoint(void *arg0, u32 arg1, void *arg2)` | `0x02016550` | Lit le point d'ancrage arg1 de l'image courante du sprite et range ses deux coordonnées signées ; renvoie 0 si l'indice est hors limites. | sûr |
| `void CActorSprite_SetFrame(Unk020165bc *obj, u32 requested)` | `0x020165bc` | Choisit l'image à afficher (+0x1B) et marque le sprite à redessiner. | sûr |
| `void CActorSprite_SetResource(P *p, Q *q)` | `0x02016708` | Associe au sprite une ressource de 8 octets : fichier de tuiles, fichier de cellules, palette (+4) et durée d'image (+6). | sûr |
| `void CActorSprite_AllocTiles(Func02016878Obj *arg0, M2C_UNK arg1)` | `0x02016878` | Réserve les tuiles vidéo du sprite et mémorise leur position en +0x46 (0xFFFF = aucune). | sûr |
| `void CActorSprite_SetPriority(Func020168a4Obj *arg0, s32 arg1)` | `0x020168a4` | Fixe la priorité d'affichage du sprite, de 0 à 3, dans les bits 10 et 11 de +0x14. | sûr |
| `s32 CActorSprite_Draw(void *arg0)` | `0x020168bc` | Prépare le dessin du sprite : recharge ses tuiles si nécessaire, puis appelle CActorSprite_DrawOam. | sûr, original |
| `s32 CActorSprite_Update(void *arg0)` | `0x02016c18` | Mise à jour d'un sprite : animation, déplacement du décalage (+0x68) et changement d'échelle progressif. | sûr, original |
| `void CActorSprite_Setup(u8 **arg0, s32 a1, u8 *arg2, ST a3)` | `0x02016da4` | Initialise un sprite déjà construit : emplacement de palette, ressource, position x et y, priorité d'affichage. | sûr |
| `s32 CActorSprite_Create(s32 *arg0, s32 a1, s32 a2, W a3, s32 a4, u8 a5)` | `0x02016f40` | Alloue un sprite de 0x74 octets, l'initialise avec CActorSprite_Setup et range son adresse dans arg0. | sûr |
| `void *CActorSprite_BaseDtor(void *arg0)` | `0x02016fb4` | Destructeur de base de CActorSprite : libère emplacement affine et tuiles vidéo, puis retire l'acteur. | sûr, original |
| `void *CActorSprite_DeletingDtor(void *arg0)` | `0x0201700c` | Destructeur de CActorSprite avec suppression : libère tuiles et emplacement affine, puis la mémoire du sprite. | sûr, original |
| `void *CActorSprite_Dtor(void *arg0)` | `0x0201706c` | Destructeur complet de CActorSprite : libère tuiles vidéo et emplacement affine, sans libérer la mémoire. | sûr, original |
| `u8 *CActorSprite_CtorAlloc(u8 *arg0, s32 arg1)` | `0x020170c4` | Constructeur de CActorSprite, identique à CActorSprite_Ctor : arg1 = identifiant, aucune tuile ni ressource au départ. | sûr, original |
| `void *CActorSprite_Ctor(u8 *arg0, u32 arg1)` | `0x0201716c` | Constructeur de CActorSprite appelé par les classes dérivées : arg1 = identifiant, aucune tuile ni ressource au départ. | sûr, original |
| `void Oam_GetSpriteSize(s32 arg0, s32 arg1, Func0203A6D4Out *arg2)` | `0x0203a6d4` | Donne la taille en pixels d'un sprite matériel : arg0 = forme, arg1 = taille, arg2 reçoit largeur puis hauteur (table gSpriteSizes (0x0211e4c0)). | sûr |
| `u8 *Bg_GetTileAddress(s32 block, s32 index)` | `0x0203b980` | Renvoie l'adresse VRAM de la tuile arg1 (32 octets) du bloc de tuiles arg0 (0x4000) pour l'écran courant. | sûr |
| `s32 Bg_GetMapBlockAddress(s32 arg0)` | `0x0203b9a8` | Renvoie l'adresse VRAM du bloc de carte arg0 (0x800 octets chacun) de l'écran courant. | sûr |
| `s32 Bg_GetTileBlockAddress(s32 arg0)` | `0x0203b9c4` | Renvoie l'adresse VRAM du bloc de tuiles arg0 (0x4000 octets chacun) de l'écran courant. | sûr |
| `s32 Bg_IsAffineLayer(s32 arg0, s32 arg1)` | `0x0203b9e0` | Renvoie 1 si le calque arg1 est de type affine simple dans le mode vidéo arg0 (modes 1, 2 et 4). | sûr |
| `s32 Bg_IsExtendedLayer(s32 arg0, s32 arg1)` | `0x0203ba20` | Renvoie 1 si le calque arg1 est de type affine étendu dans le mode vidéo arg0 (modes 3, 4 et 5). | sûr |
| `void Bg_ApplyWave(s32 i)` | `0x0203ba60` | Ajoute au défilement affiché du calque arg0 une ondulation sinusoïdale : angle +0x5C, vitesse +0x64, amplitude +0x6C. | sûr |
| `void Bg_SetWaveY(s32 idx, Fx a1, Fx a2, Fx a3)` | `0x0203bbf8` | Règle l'ondulation verticale du calque arg0 : arg1 = angle de départ, arg2 = vitesse, arg3 = amplitude. | sûr |
| `void Bg_SetWaveX(s32 idx, Fx a1, Fx a2, Fx a3)` | `0x0203bc50` | Règle l'ondulation horizontale du calque arg0 : arg1 = angle de départ, arg2 = vitesse, arg3 = amplitude. | sûr |
| `void Bg_ApplyRegisters(void)` | `0x0203bca8` | Pendant le VBlank, écrit défilement et matrices affines des quatre calques de l'écran courant dans les registres. | sûr |
| `void Bg_Update(void)` | `0x0203be64` | Avance chaque image le défilement, le zoom, la rotation et l'ondulation des quatre calques de l'écran courant (état gBgLayers (0x02139438), 0x74 octets par calque). | sûr |
| `void Bg_SetScrollSpeedX(s32 i, s32 x)` | `0x0203c0e8` | Donne au calque arg0 une vitesse de défilement horizontal continue arg1 et active son animation (drapeau 1). | sûr |
| `void Bg_SetScrollYPixels(s32 arg0, s32 arg1)` | `0x0203c14c` | Place le défilement vertical du calque arg0 à arg1 pixels, sur l'écran courant. | sûr |
| `void Bg_SetScrollXPixels(s32 i, s32 x)` | `0x0203c1c0` | Place le défilement horizontal du calque arg0 à arg1 pixels, sur l'écran courant. | sûr |
| `void Bg_SetScrollPixels(s32 i, s32 x, s32 y)` | `0x0203c234` | Place le défilement du calque arg0 à arg1, arg2 pixels sur l'écran courant. | sûr |
| `void Bg_SetScrollY(s32 i, s32 y)` | `0x0203c2c4` | Place le défilement vertical du calque arg0 à arg1, en virgule fixe 16.16 (0x10000 = un pixel). | sûr |
| `void Bg_SetScrollX(s32 i, s32 y)` | `0x0203c334` | Place le défilement horizontal du calque arg0 à arg1, en virgule fixe 16.16 (0x10000 = un pixel). | sûr |
| `void Bg_SetScroll(s32 i, s32 x, s32 y)` | `0x0203c3a4` | Place le défilement du calque arg0 à arg1, arg2, en virgule fixe 16.16 (0x10000 = un pixel). | sûr |
| `void Bg_GetScroll(s32 index, s32 *x, s32 *y)` | `0x0203c42c` | Lit le défilement du calque arg0 en 16.16 et l'écrit dans *arg1 (x) et *arg2 (y). | sûr |
| `void Bg_ResetLayer(s32 idx)` | `0x0203c484` | Remet à zéro position, vitesse, cible et drapeaux du calque arg0 ainsi que ses registres de défilement. | sûr |
| `void Bg_ResetAllLayers(void)` | `0x0203c540` | Réinitialise et masque les quatre calques de l'écran courant ; appelée à la fermeture de presque tous les menus. | sûr |
| `void Bg_ScrollTo(s32 arg0, s32 arg1, s32 arg2, s16 arg3)` | `0x0203c58c` | Fait défiler le calque arg0 jusqu'à la position arg1, arg2 (16.16) en arg3 images. | sûr |
| `void Bg_DrawTileFrame(s32 layer, u16 tile, s32 pal, s32 x, s32 y, u32 w, u32 h)` | `0x0203c5f0` | Dessine un cadre de neuf tuiles consécutives dès arg1, palette arg2, à (arg3, arg4), taille arg5 x arg6, sur le calque arg0. | sûr |
| `void Bg_FillMapRectAt(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5)` | `0x0203c744` | Remplit de la valeur arg5 le rectangle x arg1, y arg2, largeur arg3, hauteur arg4 de la carte pointée par arg0. | sûr |
| `void Bg_FillMapRect(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s16 arg5)` | `0x0203c7b0` | Remplit de l'entrée arg5 le rectangle x arg1, y arg2, largeur arg3, hauteur arg4 de la carte du calque arg0. | sûr |
| `void Bg_ClearMapRect(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x0203c844` | Met à zéro le rectangle x arg1, y arg2, largeur arg3, hauteur arg4 de la carte du calque arg0. | sûr |
| `void Bg_CopyTiles(s32 arg0, u16 arg1, u16 arg2, M2C_UNK arg3)` | `0x0203c8cc` | Copie par DMA arg2 tuiles depuis arg3 vers la tuile arg1 du calque arg0, en 16 ou 256 couleurs. | sûr |
| `void Bg_FillTileByControl(BgControl0203c954 *control, s32 tile, u16 palette)` | `0x0203c954` | Remplit la tuile arg1 d'une couleur unie arg2, d'après le registre de contrôle de calque pointé par arg0. | sûr |
| `void Bg_FillTile(s32 bg, s32 tile, s32 color)` | `0x0203c9f4` | Remplit la tuile arg1 du calque arg0 avec l'indice de couleur arg2. | sûr |
| `void Bg_FillLayerWithColor(s32 layer, s32 tile, s32 col)` | `0x0203cab0` | Remplit la tuile arg1 du calque arg0 de la couleur arg2, puis toute la carte du calque avec cette tuile. | sûr |
| `void Bg_ClearLayerWithTile(s32 bg, s32 tile)` | `0x0203cc08` | Vide la tuile arg1 du calque arg0 puis remplit toute sa carte avec cette tuile. | sûr |
| `void Bg_ClearLayerByControl(BgCnt *cnt)` | `0x0203cd00` | Vide la tuile 0 et toute la carte du calque décrit par le registre de contrôle pointé par arg0. | sûr |
| `void Bg_ClearLayer(s32 bg)` | `0x0203cdd4` | Vide la tuile 0 du calque arg0 et remplit toute sa carte avec elle. | sûr |
| `void Screen_SetDisplayBits(u32 arg0)` | `0x0203cec4` | Active les bits arg0 dans le registre DISPCNT de l'écran courant. | sûr |
| `void Screen_ClearDisplayBits(s32 arg0)` | `0x0203cee8` | Efface les bits arg0 du registre DISPCNT de l'écran courant. | sûr |
| `void Screen_SetVisiblePlanes(s32 arg0)` | `0x0203cf10` | Remplace les bits de visibilité des calques et sprites (0x1F00) de DISPCNT par arg0. | sûr |
| `s32 Bg_IsExtPaletteEnabled(void)` | `0x0203cf38` | Renvoie 1 si les palettes étendues de fond (bit 0x40000000 de DISPCNT) sont actives sur l'écran courant. | sûr |
| `void Screen_SetVideoMode(M2C_UNK arg0, s32 arg1)` | `0x0203cf60` | Règle le mode vidéo arg0 de l'écran courant ; arg1 non nul active la 3D sur l'écran principal. | sûr |
| `void Screen_SetVideoModeAndReset(s32 arg)` | `0x0203cfb0` | Règle le mode vidéo arg0 sans 3D, remet le zoom des calques 2 et 3 à 0x100 et réinitialise tous les calques. | sûr |
| `u16 Screen_GetVideoMode(void)` | `0x0203d020` | Renvoie le mode vidéo (0 à 7) lu dans DISPCNT pour l'écran courant. | sûr |
| `s32 Bg_IsLayerVisible(s32 arg0)` | `0x0203d048` | Renvoie 1 si le calque arg0 est affiché sur l'écran courant. | sûr |
| `void Bg_HideLayer(s32 arg0)` | `0x0203d078` | Masque le calque arg0 de l'écran courant dans DISPCNT. | sûr |
| `void Bg_ShowLayer(s32 arg0)` | `0x0203d0a4` | Affiche le calque arg0 de l'écran courant dans DISPCNT. | sûr |
| `void Bg_SetPriority(s32 arg0, s32 arg1)` | `0x0203d0cc` | Change la priorité (0 à 3, arg1) du calque arg0 sur l'écran courant. | sûr |
| `s16 Bg_GetControl(s32 arg0)` | `0x0203d130` | Renvoie la copie du registre de contrôle BGxCNT du calque arg0. | sûr |
| `void Bg_SetControlHidden(s32 arg0, S16 s)` | `0x0203d15c` | Règle le registre de contrôle du calque arg0 et ses adresses de carte et de tuiles, sans l'afficher. | sûr |
| `void Bg_SetControl(s32 arg0, volatile u16 arg1, ...)` | `0x0203d208` | Règle le registre BGxCNT du calque arg0 à arg1, calcule ses adresses de carte et de tuiles et affiche le calque. | sûr |
| `s32 Bg_Is256Colors(s32 arg0)` | `0x0203d2e0` | Renvoie 1 si le calque arg0 est en 256 couleurs. | sûr |
| `void Bg_Init(void)` | `0x0203d31c` | Au démarrage, met les deux écrans en mode vidéo 0 et efface les drapeaux de l'état des fonds. | sûr |
| `void Bg_CopyTextMapRect(u16 *src0, s32 stride, u16 *dst, s32 mode, Rect8 r, Pos16 p, s32 g, s32 pal, u8 flip)` | `0x0203d6c0` | Copie un rectangle de carte 16 bits vers un calque texte, avec décalage de tuile, palette, miroir horizontal et découpage par blocs de 32. | sûr |
| `void Bg_CopyAffineMapRect(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, S s)` | `0x0203da88` | Copie un rectangle de carte 8 bits vers un calque affine en ajoutant un décalage de tuile. | sûr |
| `void Bg_CopyExtendedMapRect(s32 arg0, s32 arg1, s32 arg2, s32 arg3, Bytes4 p4, Shorts2 p6, s32 g, s32 h)` | `0x0203db78` | Copie un rectangle de carte 16 bits vers un calque affine étendu, avec décalage de tuile et de palette. | sûr |
| `U16Pair Bg_CopyMapRect(U16Pair *a, u32 b, s32 c, s32 d, U8x4 e, U16Pair f, s32 g, s32 h, u8 i)` | `0x0203dc44` | Copie une carte (largeur, hauteur puis entrées) vers le bloc arg1 selon le type de calque arg3, et renvoie la taille copiée. | sûr |
| `U16Pair Bg_LoadFileWithControl(U16One a0, void *a1, s32 a2, void *a3, s32 a4, s32 a5, s32 a6, U16Pair a7, U8Quad a8, s32 flags)` | `0x0203de9c` | Charge un fichier de fond de rom.bin (palette, carte, tuiles ou image) selon un registre de contrôle ; drapeaux 1 sans palette, 2 sans carte, 4 sans tuiles. | sûr |
| `U16Pair Bg_LoadFile(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5, U16Pair arg6, U8Quad arg7, s32 arg8)` | `0x0203e23c` | Charge le fichier de fond arg1 de rom.bin dans le calque arg0 à partir de la tuile arg2 et de la palette arg3 ; renvoie largeur et hauteur. | sûr |
| `void SpriteGroup_SetFlag1(void *arg0, s32 arg1)` | `0x02046898` | Active ou efface, selon arg1, le bit 1 des drapeaux de tous les sprites du groupe arg0. | probable |
| `void SpriteGroup_CreateAt(u8 *arg0, s32 arg1, s32 arg2)` | `0x020468e8` | Crée un sprite à l'indice arg2 du groupe arg0 d'après la description arg1. | sûr |
| `void SpriteGroup_AddFromTable(Func02046944Mgr *o, Func02046944Entry *e, u32 n)` | `0x02046944` | Ajoute au groupe arg0 les arg2 sprites de la table arg1 : image, position +8/+0xA, +0xC, palette +0xD. | sûr |
| `u8 *SpriteGroup_Dtor(u8 *arg0)` | `0x02046a58` | Détruit tous les sprites du groupe arg0 puis libère son tableau. | sûr |
| `void *SpriteGroup_Ctor(void *arg0, u16 arg1)` | `0x02046acc` | Construit un groupe de sprites vide pouvant contenir arg1 sprites (capacité +4, nombre +6). | sûr |
| `void SpriteGroup_SetField8(void *arg0, s32 arg1)` | `0x02046b1c` | Écrit arg1 dans le champ +8 de arg0 ; rôle exact inconnu, appelée seulement au démarrage du jeu de musique. | à vérifier |
| `void Bg_StopPerspective(void *arg0)` | `0x020482f8` | Arrête l'effet de perspective du fond et rend l'interruption HBlank à son éventuel autre utilisateur. | sûr |
| `void Bg_StartPerspectiveWithHandler(void *arg0, M2C_UNK arg1)` | `0x02048368` | Démarre l'effet de perspective du fond (générique) avec la routine HBlank arg1 fournie par l'appelant. | sûr |
| `void Bg_StartPerspective(void *arg0)` | `0x020483e8` | Démarre l'effet de perspective du fond avec la routine HBlank par défaut func_01ffb8d0. | sûr |
| `void Bg_UpdatePerspective(Cam *o)` | `0x02048470` | Calcule les 192 matrices de lignes du fond en perspective selon distance +0x14, zoom +0x18, inclinaison +0x20 et angle +0x24. | sûr |
| `void Bg_SetPerspectiveYaw(u8 *arg0, volatile s32 arg1, s32 arg2, s32 arg3)` | `0x020488d8` | Règle l'angle horizontal arg1 du fond en perspective ; arg2 choisit de garder fixe la caméra ou la cible. | sûr |
| `void Bg_SetPerspectivePitch(u8 *arg0, volatile s32 arg1, s32 arg2, s32 arg3)` | `0x0204891c` | Règle l'inclinaison arg1 (+0x20) du fond en perspective, en gardant la caméra ou la cible fixe. | sûr |
| `void Bg_SetPerspectiveDistance(void *arg0, volatile s32 spC, s32 a2, s32 a3)` | `0x02048960` | Règle la distance de vue arg1 (+0x14) du fond en perspective et recalcule la position liée. | sûr |
| `void Bg_SetPerspectivePosition(s32 *arg0, volatile s32 a, volatile s32 b, ...)` | `0x02048988` | Place le fond en perspective à x = arg1, y = arg2 et déplace aussi le point visé. | sûr |
| `void Oam_HideUnusedEntries(void)` | `0x020490e4` | Masque toutes les entrées OAM non utilisées pendant cette image sur l'écran courant (128 au total). | sûr |
| `void Oam_HideEntry(s32 arg0)` | `0x02049180` | Masque l'entrée OAM arg0 de l'écran courant, dans la copie courante ou la seconde selon arg1. | sûr |
| `void Oam_WriteAffineMatrices(In *in, u8 *out, s32 n, s32 stride)` | `0x020491bc` | Écrit arg2 matrices affines depuis les paramètres arg0 vers la table OAM arg1, avec le pas arg3. | sûr |
| `void Oam_UpdateAffineMatrices(void)` | `0x020492a0` | Recopie dans la table OAM de l'écran courant les matrices affines des sprites tournés ou zoomés. | sûr |
| `void Oam_FreeAffineSlot(u16 i)` | `0x0204933c` | Libère l'emplacement de matrice affine arg0 de l'écran courant (table d'occupation +0x1308). | sûr |
| `u16 Oam_AllocAffineSlot(void)` | `0x020493d8` | Réserve un des 32 emplacements de matrice affine de l'écran courant et renvoie son indice. | sûr |
| `void Oam_SetAffineIndex(void *arg0, s32 arg1)` | `0x0204946c` | Écrit l'indice de matrice affine (0 à 31) dans les attributs d'une entrée OAM. | sûr |
| `u16 Oam_GetAffineIndex(void *arg0)` | `0x02049488` | Lit l'indice de matrice affine (0 à 31) dans les attributs d'une entrée OAM. | sûr |
| `s32 Oam_WriteEntry(s32 arg0, s32 *arg1)` | `0x020494a0` | Écrit les attributs arg1 dans l'entrée OAM arg0 de l'écran courant ; renvoie -1 au-delà de 128 entrées. | sûr |
| `void Oam_Init(void)` | `0x0204953c` | Initialise l'état des sprites matériels des deux écrans (gOam (0x0213af10), 0x132C octets chacun) et masque toutes les entrées. | sûr |
| `u32 Oam_FindPaletteSlot(u16 *arg0)` | `0x020497b0` | Cherche parmi 16 emplacements de palette de sprites celui qui contient déjà la palette, sinon un libre ; 0xFF = aucun. | sûr |
| `void CActorSprite_ReleasePalette(u8 *arg0)` | `0x02049844` | Retire la référence du sprite arg0 sur son emplacement de palette et libère celui-ci s'il n'est plus utilisé. | sûr |
| `void CActorSprite_ReleasePaletteOnUpdate(u8 *arg0)` | `0x020498dc` | Copie identique de CActorSprite_ReleasePalette, appelée pendant la mise à jour du sprite. | sûr |
| `void CActorSprite_ReloadPalette(s32 arg0)` | `0x0204997c` | Recharge la palette du sprite arg0 d'après son numéro de palette (+0x4C). | sûr |
| `void CActorSprite_AssignPalette(Obj *o, u16 *p)` | `0x020499a8` | Attribue au sprite arg0 un emplacement de palette pour la table d'ids arg1, en partageant une palette déjà chargée. | sûr |
| `void CActorSprite_SetPaletteSlot(u32 *arg0, u32 arg1)` | `0x02049b00` | Force l'emplacement de palette arg1 (0 à 15) du sprite arg0 ; 0xFF ne change rien. | sûr |
| `void Oam_LoadPaletteSlot(s32 arg0, u16 *arg1)` | `0x02049c08` | Charge dans l'emplacement arg0 la palette de sprites correspondante de la table d'ids arg1. | sûr |
| `void Oam_ResetPaletteSlots(void)` | `0x02049c74` | Libère les 16 emplacements de palette de sprites de l'écran courant (gOamPaletteSlots (0x0213d568)). | sûr |
| `void Vram_ClearAll(void)` | `0x0204c6c8` | Au démarrage, met à zéro toute la VRAM et les palettes et masque tous les sprites. | sûr |
| `void Screen_SetBlendAlpha(s32 arg0, s32 arg1)` | `0x0204eef0` | Règle les coefficients de transparence arg0 et arg1 (0 à 16) de l'écran courant, registre BLDALPHA. | sûr |
| `void Screen_SetBlendPlanes(s32 arg0, s32 arg1)` | `0x0204ef3c` | Active la transparence de l'écran courant : arg0 = premiers plans, arg1 = seconds plans du registre BLDCNT. | sûr |
| `void Screen_DisableBlend(void)` | `0x0204ef60` | Coupe les effets de transparence de l'écran courant en mettant BLDCNT à zéro. | sûr |
| `M2C_UNK **CSimpleScroller_Dtor(M2C_UNK **arg0)` | `0x0204efd8` | Destructeur du défileur de fond : le retire de la liste des processus de VBlank. | sûr, original |
| `M2C_UNK **CSimpleScroller_DeletingDtor(M2C_UNK **arg0)` | `0x0204effc` | Destructeur du défileur de fond qui le retire du VBlank puis libère l'objet. | sûr, original |
| `void CSimpleScroller_DrawTiles(BgLayer *o, s32 y, s32 n, s32 x, s32 w)` | `0x0204f028` | Copie dans la carte de l'écran les lignes arg1 (arg2 lignes) et colonnes arg3 (arg4 colonnes) de la grande carte du défileur. | sûr |
| `void CSimpleScroller_OnVBlank(ScrollBg *o)` | `0x0204f1c0` | Fait glisser le fond vers sa position cible et ne redessine que les lignes et colonnes de tuiles nouvellement visibles. | sûr, original |
| `void *CSimpleScroller_Ctor(u8 *arg0, S16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5, s32 arg6)` | `0x0204f4f4` | Constructeur du défileur d'une grande carte sur le calque arg2 : arg1 = BGxCNT, arg3 = calque affine, arg5 = décalage de tuile. | sûr, original |
| `u32 Oam_FindFreeTiles(u8 *arg0, s32 arg1, u32 arg2)` | `0x0204fd48` | Cherche dans la table de bits arg0 une suite de arg1 tuiles de sprites libres dès arg2 ; renvoie 0xFFFF si aucune. | sûr |
| `void Oam_FlushFreedTiles(void)` | `0x0204fdec` | Rend disponibles les tuiles de sprites libérées pendant l'image précédente sur l'écran courant. | sûr |
| `void Oam_MarkTilesFreedLater(u32 arg0, s32 arg1)` | `0x0204fe4c` | Note arg1 tuiles de sprites à partir de arg0 comme à libérer à la prochaine image (gOamTilesToFree (0x0213dab8)). | sûr |
| `void Oam_MarkTilesFree(u32 arg0, s32 arg1)` | `0x0204feec` | Libère tout de suite arg1 tuiles de sprites à partir de arg0 dans la table gOamTileUse (0x0213d9b8). | sûr |
| `void Oam_FreeTilesDeferred(M2C_UNK arg0, u32 arg1, s32 arg2)` | `0x0204ff8c` | Libère à la prochaine image arg1 octets de tuiles de sprites dès arg0 ; arg2 = unités de 32 octets, sinon 64. | sûr |
| `void Oam_FreeTiles(M2C_UNK arg0, s32 arg1, s32 arg2)` | `0x0204ffc8` | Libère immédiatement arg1 octets de tuiles de sprites dès arg0 ; arg2 = unités de 32 octets, sinon 64. | sûr |
| `void CActorSprite_UnpackTiles(void *arg0, M2C_UNK arg1)` | `0x0204ffe8` | Décompresse les données arg1 dans la VRAM des sprites, à la tuile réservée (+0x46) du sprite arg0. | sûr |
| `u32 Oam_AllocTiles(Res *res, u32 size, s32 mode)` | `0x02050014` | Réserve arg1 octets de tuiles de sprites sur l'écran courant, y charge les images de arg0 s'il est donné ; renvoie la tuile ou 0xFFFF. | sûr |
| `void Oam_ResetTiles(void)` | `0x02050218` | Déclare libres toutes les tuiles de sprites de l'écran courant (1024, un bit chacune). | sûr |
| `void Oam_ResetTilesCopy(void)` | `0x02050270` | Copie identique de Oam_ResetTiles, appelée seulement par l'overlay 9. | sûr |
| `void Oam_InitTiles(void)` | `0x020502c8` | Au démarrage, déclare libres toutes les tuiles de sprites des deux écrans. | sûr |
| `void BgControl_Assign(u16 *arg0, u16 *arg1)` | `0x02058d08` | Copie une valeur de contrôle de fond de 16 bits de arg1 vers arg0 ; petit opérateur d'affectation généré par le compilateur. | sûr |
| `void CHBlankHeatWave_OnHBlank(s32 arg0)` | `0x020714fc` | À chaque ligne arg0, écrit dans le défilement horizontal de la couche 0 (0x04000010) le décalage lu dans la table gHBlankEffect (0x0213e558). | sûr |
| `void CHBlankHeatWave_OnVBlank(void *arg0)` | `0x02071520` | Au VBlank, active la fenêtre 0 et choisit la table de décalages terminée parmi les deux (+6, 0x180 octets chacune). | sûr, original |
| `void CHBlankHeatWave_UpdateTable(u8 *o)` | `0x02071554` | Calcule les 192 décalages de lignes de l'effet de chaleur avec une onde sinus, plus forte en haut de l'écran, puis change de table (+0x306). | sûr, original |
| `void **CHBlankHeatWave_DeletingDtor(void **arg0)` | `0x020715f4` | Arrête l'effet de chaleur (interruption HBlank, fenêtre, défilement remis à 0) et libère sa mémoire. | sûr, original |
| `void **CHBlankHeatWave_Dtor(void **arg0)` | `0x020716a4` | Arrête l'effet de chaleur : coupe l'interruption HBlank et la fenêtre et remet le défilement à 0, sans libérer l'objet. | sûr, original |
| `void *CHBlankHeatWave_Ctor(void *arg0)` | `0x0207174c` | Démarre l'effet d'air chaud du désert sur l'écran principal : deux tables vides, fenêtre 0 et interruption à chaque ligne. | sûr, original |
| `void HBlank_IrqHandler(void)` | `0x02071858` | Traitement de l'interruption HBlank : appelle la fonction de gHBlankCallback (0x0213e55c) avec le numéro de ligne si l'écran est en cours de dessin (&lt; 192). | sûr |
| `void HBlank_ClearHandler(void)` | `0x020718a8` | Retire la fonction appelée à chaque ligne et coupe l'interruption HBlank si elle est encore gérée par le jeu. | sûr |
| `void HBlank_SetHandler(s32 arg0)` | `0x02071914` | Installe arg0 comme fonction appelée à chaque ligne d'écran et active l'interruption HBlank si elle était coupée. | sûr |
| `void IHBlankEffect_UpdateTable(void)` | `0x02071980` | Version vide de la mise à jour de table des effets ligne par ligne ; les effets qui en ont besoin la remplacent. | sûr, original |
| `void CArtGallery_DrawCanvas(Obj *o)` | `0x0209ce3c` | Recopie la toile de travail 48x32 (+0x650) dans les tuiles du tampon d'écran caché, chaque case devenant un carré de 4x4 pixels. | sûr |
| `void CArtGallery_OnVBlank(u8 *arg0)` | `0x0209d5a8` | À chaque retour d'écran, échange les deux tampons du plan 1 (drapeau +0xC69) pour afficher la toile sans scintillement. | sûr, original |
| `void CMusicGame_LoadGraphics(void *arg0)` | `0x020a746c` | Prépare l'écran du mixeur : fond 0x13C8 avec mots traduits selon la langue, palettes et 42 sprites créés depuis la table data_02125784. | sûr |
| `u8 *Painting_Unpack(s32 arg0, u8 *arg1)` | `0x020b3854` | Décompresse une peinture de 48x32 : arg1 = 0x300 octets à 4 bits par case, arg0 = toile à un octet par case ; renvoie la fin de la source. | sûr |
| `s8 *Painting_Pack(s32 arg0, s8 *arg1)` | `0x020b38ac` | Comprime une toile de 48x32 octets (arg0) à 4 bits par case dans arg1 (0x300 octets) ; renvoie la fin de la destination. | sûr |
| `s32 Painting_FillEdges(G *g)` | `0x020b38f8` | Étape du remplissage : propage la valeur 0 le long des quatre bords de la toile sur les cases de la couleur visée ; renvoie 1 si une case a changé. | sûr |
| `void Painting_FloodFill(Grid *g, s32 x, s32 y)` | `0x020b3a20` | Remplit la zone de couleur +0x604 contenant (arg1, arg2) : la marque par des 0 de proche en proche, puis y met la couleur +0x600. | sûr |
| `void Painting_DrawRect(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5)` | `0x020b3b8c` | Dessine un rectangle de (arg1, arg2) à (arg3, arg4) avec la couleur +0x600 ; arg5 non nul = plein, sinon le contour seulement. | sûr |
| `void Painting_DrawLine(G *g, s32 x, s32 y, s32 x1, s32 y1)` | `0x020b3cbc` | Trace une ligne d'une case d'épaisseur de (arg1, arg2) à (arg3, arg4) avec la couleur +0x600 de la toile arg0. | sûr |
| `void Painting_CtorEmpty(void *arg0)` | `0x020b3d90` | Constructeur d'une peinture enregistrée (0x302 octets, 6 en gPaintings (0x0213e710)) : met à zéro les drapeaux +0x300 et la palette +0x301. | sûr |
| `void *G2S_GetBG3CharPtr(void)` | `0x020f7790` | Fonction de bibliothèque : plans 2D, écran secondaire. | sûr, bibliothèque |
| `void *G2_GetBG3CharPtr(void)` | `0x020f77e0` | Fonction de bibliothèque : plans 2D. | sûr, bibliothèque |
| `void *G2S_GetBG2CharPtr(void)` | `0x020f7840` | Fonction de bibliothèque : plans 2D, écran secondaire. | sûr, bibliothèque |
| `void *G2_GetBG2CharPtr(void)` | `0x020f7888` | Fonction de bibliothèque : plans 2D. | sûr, bibliothèque |
| `void *G2S_GetBG3ScrPtr(void)` | `0x020f7988` | Fonction de bibliothèque : plans 2D, écran secondaire. | sûr, bibliothèque |
| `void *G2_GetBG3ScrPtr(void)` | `0x020f7a08` | Fonction de bibliothèque : plans 2D. | sûr, bibliothèque |
| `void *G2S_GetBG2ScrPtr(void)` | `0x020f7a94` | Fonction de bibliothèque : plans 2D, écran secondaire. | sûr, bibliothèque |
| `void *G2_GetBG2ScrPtr(void)` | `0x020f7b14` | Fonction de bibliothèque : plans 2D. | sûr, bibliothèque |
| `void G2x_SetBlendBrightness_(void *arg0, s32 arg1, s32 arg2)` | `0x020f7c48` | Fonction de bibliothèque : plans 2D. | sûr, bibliothèque |

### itcm

ITCM (mémoire rapide), toujours chargé, 3 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void Bg_PerspectiveUpdateEye(Obj *o)` | `0x01ffb598` | Recalcule la position de l'œil (+0, +4) d'un fond en perspective à partir de la cible, de la distance (+0x14) et des angles (+0x20, +0x24). | sûr |
| `void Bg_PerspectiveUpdateTarget(s32 *arg0)` | `0x01ffb700` | Recalcule le point visé (+8, +0xC) d'un fond en perspective à partir de l'œil, de la hauteur (+0x10) et des angles. | sûr |
| `void Bg_PerspectiveHBlank(void)` | `0x01ffb8d0` | Interruption HBlank du fond en perspective (crédits) : écrit pour chaque ligne les paramètres affines de gBgPerspectiveLines (0x027e10fc), puis appelle un rappel facultatif. | sûr |
