# Boutons et stylet

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

`Stylus_Update` (`0x0204fa4c`) lit le stylet une fois par image. Le résultat est dans la structure pointée par `[0x0213d95c]` : contact, position X à +0x2A, Y à +0x2C. Les zones à toucher sont des objets `IActorStylus` : `IActorStylus_Update` (`0x02017454`) appelle leurs fonctions `OnTouchStart`, `OnTouchMove`, `OnTouchEnd` et `OnClick`.

### Pour un mod

- **Ajouter une touche** : lisez `nds.key_down(code)` (clavier du PC) ; vous ne gênez pas les boutons du jeu.
- **Changer l'effet d'un bouton de l'écran** : accrochez la fonction `..._OnClick` ou `..._OnTouchEnd` de sa classe (par exemple dans [Manette de jeu](hud-gamepad.md)).
- `State_SetInputLock` (`0x0200fb30`) bloque ou rend les commandes du joueur.

## Toutes les fonctions

43 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 43 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void IActorStylus_OnTouchEnd(void)` | `0x0201721c` | Réaction vide par défaut quand le stylet quitte l'écran après avoir touché l'élément. | sûr, original |
| `void IActorStylus_OnTouchMove(void)` | `0x02017220` | Réaction vide par défaut quand le stylet se déplace pendant que l'élément est tenu. | sûr, original |
| `void IActorStylus_OnClick(void)` | `0x02017224` | Réaction vide par défaut quand l'élément est cliqué, c'est-à-dire touché puis relâché dans sa zone. | sûr, original |
| `void IActorStylus_OnTouchStart(void)` | `0x02017228` | Réaction vide par défaut quand le stylet commence à toucher l'élément. | sûr, original |
| `void IActorStylus_ShareRegion(void *arg0, void *arg1)` | `0x0201722c` | Fait partager à l'élément la zone tactile d'un autre (+0x74) en augmentant son compteur de références (+4). | sûr |
| `M2C_UNK **IActorStylusRegion_DeletingDtor(M2C_UNK **arg0)` | `0x02017298` | Destructeur de la zone tactile de base IActorStylusRegion, avec suppression de sa mémoire. | sûr, original |
| `void IActorStylus_SetRegionCircle(void *arg0, volatile s32 arg1, s32 arg2, s32 arg3)` | `0x020172bc` | Donne à l'élément une zone tactile circulaire du rayon demandé, conservé au carré en +8 de la zone. | sûr |
| `void IActorStylus_SetRegionBox(void *arg0, F a, F b, F c, F d)` | `0x02017380` | Donne à l'élément une zone tactile rectangulaire : gauche, haut, droite et bas par rapport à sa position. | sûr |
| `void IActorStylus_Update(u8 *arg0)` | `0x02017454` | Suit le stylet et appelle les réactions selon l'état +0x88 (0 libre, 1 tenu, 2 sorti) ; bloqué si un menu est en attente ou les commandes verrouillées. | sûr, original |
| `void *IActorStylus_BaseDtor(void *arg0)` | `0x02017640` | Destructeur de base d'IActorStylus : libère la zone tactile partagée (+0x74) si elle n'a plus d'utilisateur, puis le sprite. | sûr, original |
| `void *IActorStylus_DeletingDtor(void *arg0)` | `0x020176a0` | Destructeur d'IActorStylus avec suppression : libère la zone tactile, le sprite et la mémoire. | sûr, original |
| `void *IActorStylus_Dtor(void *arg0)` | `0x02017708` | Destructeur complet d'IActorStylus : libère la zone tactile et le sprite, sans libérer la mémoire. | sûr, original |
| `void *IActorStylus_Ctor(void *arg0)` | `0x02017768` | Constructeur d'IActorStylus, sprite sensible au stylet : aucune zone tactile (+0x74) et état libre (+0x88). | sûr, original |
| `void CRegionBox_Dtor(M2C_UNK **arg0)` | `0x0201779c` | Destructeur complet de la zone tactile rectangulaire CRegionBox. | sûr, original |
| `M2C_UNK **CRegionBox_DeletingDtor(M2C_UNK **arg0)` | `0x020177b8` | Destructeur de la zone tactile rectangulaire CRegionBox, avec suppression de sa mémoire. | sûr, original |
| `void CRegionCircle_Dtor(M2C_UNK **arg0)` | `0x020177e8` | Destructeur complet de la zone tactile circulaire CRegionCircle. | sûr, original |
| `M2C_UNK **CRegionCircle_DeletingDtor(M2C_UNK **arg0)` | `0x02017804` | Destructeur de la zone tactile circulaire CRegionCircle, avec suppression de sa mémoire. | sûr, original |
| `void IActorStylusRegion_Dtor(M2C_UNK **arg0)` | `0x02017834` | Destructeur complet de la zone tactile de base IActorStylusRegion. | sûr, original |
| `s32 CRegionBox_Contains(u8 *a, u8 *o, Pt p)` | `0x02017844` | Teste si le point touché est dans le rectangle gauche +8, haut +0xC, droite +0x10, bas +0x14, relatif à l'élément. | sûr, original |
| `bool CRegionCircle_Contains(A *a, B *b, Vec2 pos)` | `0x020178d4` | Teste si le point touché est dans le cercle en comparant la distance au carré avec +8. | sûr, original |
| `void Input_ClearKeys(s32 arg0)` | `0x020451cc` | Efface les touches tenues, anciennes, pressées et relâchées de l'état des boutons arg0. | sûr |
| `void Input_UpdateKeys(Func020451e4Pad *p)` | `0x020451e4` | Lit les boutons : tenus +2, précédents +4, pressés +6, relâchés +8 ; octet +0 non nul = désactivé. | sûr |
| `s32 Stylus_IsInRect(u8 *arg0, u16 *arg1, s32 arg2, s32 arg3)` | `0x0204f668` | Renvoie 1 si le stylet est dans le rectangle arg1 (x, y, largeur, hauteur u16) ; arg2 non nul teste la position précédente. | sûr |
| `s32 Stylus_FindRect(s32 arg0, Pt pt, Rc *r, s32 n, s32 *out)` | `0x0204f700` | Cherche le premier des arg3 rectangles de arg2 qui contient le point arg1 ; indice dans *arg4, ou -1 et renvoie 0. | sûr |
| `s32 Stylus_GetGridCell(void *arg0, Pt p, Grid *g, Pt *out)` | `0x0204f7bc` | Convertit le point arg1 en colonne et ligne de la grille arg2, écrites dans arg3 ; renvoie 0 et -1 hors des cases. | sûr |
| `s32 Stylus_GetMovement(TP *tp, u8 *cur, u8 *prev)` | `0x0204f988` | Écrit la position actuelle et la précédente du stylet dans arg1 et arg2, et renvoie 1 s'il a bougé. | sûr |
| `void Stylus_Update(TP *tp)` | `0x0204fa4c` | Lit l'écran tactile chaque image : bits touché, pressé, relâché en +0, et historique de cinq positions en +0x4A. | sûr |
| `void Stylus_Init(u8 *arg0)` | `0x0204fcc0` | Calibre l'écran tactile avec les réglages de la console, ou des valeurs par défaut s'ils manquent. | sûr |
| `s32 MusicGame_ReadInput(void *arg0, void *arg1)` | `0x020a89ac` | Lit directement touches et écran tactile dans arg1 : touches tenues, précédentes, pressées, relâchées, position +8/+0xA et bits du stylet +0xC (1 tenu, 2 posé, 4 levé). | sûr |
| `void CMusicGame_PollKeyboard(u8 *arg0)` | `0x020a9d30` | Traduit clavier tactile et touches en commandes (note, octave, mode tenu), les joue aussitôt et les ajoute à l'enregistrement du clavier si l'on enregistre. | sûr |
| `void CMusicGame_PollMixerControls(Obj *o, s32 tick)` | `0x020aa030` | Traduit pistes, curseurs de filtre, tempo, variations et bouton PREP en commandes, exécutées au battement suivant et ajoutées à l'enregistrement si l'on enregistre. | sûr |
| `void TP_WaitBusy(s32 arg0)` | `0x02100f74` | Fonction de bibliothèque : stylet. | sûr, bibliothèque |
| `void TP_GetCalibratedPoint(struct V4 *r0, struct V4 *r1)` | `0x02100f8c` | Fonction de bibliothèque : stylet. | sûr, bibliothèque |
| `u32 TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 raw_x1, u16 raw_y1, u16 dx1, u16 dy1, u16 raw_x2, u16 raw_y2, u16 dx2, u16 dy2)` | `0x021010bc` | Fonction de bibliothèque : stylet. | sûr, bibliothèque |
| `u16 TP_GetLatestIndexInAuto(void)` | `0x0210132c` | Fonction de bibliothèque : stylet. | sûr, bibliothèque |
| `void TP_WaitCalibratedResult(M2C_UNK arg0)` | `0x0210133c` | Fonction de bibliothèque : stylet. | sûr, bibliothèque |
| `u32 TP_GetCalibratedResult(TPData *result)` | `0x0210135c` | Fonction de bibliothèque : stylet. | sûr, bibliothèque |
| `u32 TP_WaitRawResult(TPData *result)` | `0x021013bc` | Fonction de bibliothèque : stylet. | sûr, bibliothèque |
| `void TP_RequestSamplingAsync(void)` | `0x02101414` | Fonction de bibliothèque : stylet. | sûr, bibliothèque |
| `void TP_SetCalibrateParam(const TPCalibrateParam *param)` | `0x021014b4` | Fonction de bibliothèque : stylet. | sûr, bibliothèque |
| `BOOL TP_GetUserInfo(TPCalibrateParam *calibrate)` | `0x021015fc` | Fonction de bibliothèque : stylet. | sûr, bibliothèque |
| `void TP_Init(void)` | `0x021016a8` | Fonction de bibliothèque : stylet. | sûr, bibliothèque |
| `void TPi_TpCallback(PXIFifoTag tag, u32 data, BOOL err)` | `0x02101738` | Fonction de bibliothèque : stylet. | sûr, bibliothèque |
