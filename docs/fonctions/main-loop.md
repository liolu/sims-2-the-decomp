# Boucle principale

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

`main` prépare la console, puis appelle `Game_Update` (`0x02047bf0`) à chaque image : entrées, menu courant de chaque écran, messages, fondus. L'état de la partie avance dans `State_Update` (`0x020659cc`). Chaque écran du jeu est un **menu** numéroté (carte, console du joueur, boutique...) : `Game_OpenMenu` (`0x02048108`) demande le suivant, `Game_LoadMenuOverlay` (`0x02046b6c`) charge son code et `Game_CreateMenu` (`0x02046c24`) le crée.

### Pour un mod

- **Agir à chaque image** : `nds.on_frame` suffit presque toujours. Pour n'agir que pendant une partie, accrochez `State_Update` (`0x020659cc`).
- **Savoir quel écran est ouvert** : `Game_GetPreviousMenuId` (`0x020480d0`) et `Game_GetPendingMenuId` (`0x020480dc`). Le menu 2 est la carte (`CMap`, le jeu en 3D), le 12 la console du joueur en bas.
- **Attendre le bon moment** : `State_CanChangeRoom` (`0x02064198`) rend 1 quand le joueur a la main (pas de message, pas de menu en attente).

```lua
nds.hook(0x020659cc, function(state, r1, r2, r3, original)
	-- ici : une image de la partie va être calculée ; state = l'état de la partie
	return original(state, r1, r2, r3)
end)
```

## Toutes les fonctions

19 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [itcm](#itcm).

### main

Module principal, toujours chargé, 18 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void Screen_PopCurrent(void)` | `0x02001914` | Rétablit l'écran courant (gScreen (0x027e0000)) précédemment empilé et diminue la profondeur de pile gScreenStackDepth (0x02139224). | sûr |
| `void Screen_PushCurrent(s32 arg0)` | `0x02001944` | Empile l'écran courant dans gScreenStack (0x02139228) puis sélectionne l'écran arg0 : 0 = principal, 1 = secondaire. | sûr |
| `void VBlankIntr(void)` | `0x02001980` | Interruption de fin d'image : signale au système que le balayage vertical est arrivé (bit 0 des interruptions reçues, en DTCM). | sûr, bibliothèque |
| `void NitroStartUp(void)` | `0x0200199c` | Appelée par le point d'entrée avant main : initialise le système d'exploitation de la console, les threads et le compteur de temps. | probable |
| `void Screen_EnableVBlankIrq(void)` | `0x020452a8` | Installe et active l'interruption VBlank du jeu (func_01ffb234). | sûr |
| `void Screen_InitVBlankState(void)` | `0x020452fc` | Fait pointer gPendingDisplay (0x027e00c4) vers l'état global du VBlank (compteurs d'images, transferts). | sûr |
| `void Game_Update(Game *g)` | `0x02047bf0` | Boucle d'une image : touches, stylet, fondus, menus des deux écrans, caméra, fonds, palettes et sprites. | sûr |
| `s32 Game_GetFrameCount(void *arg0)` | `0x020480e8` | Renvoie le nombre d'images écoulées depuis le démarrage (Game+0xE30). | sûr |
| `void IVBlankProcess_RunAll(void *arg0)` | `0x020532d0` | Pendant le VBlank, appelle chaque processus inscrit ; ceux dont +4 est non nul attendent qu'une image soit prête (+0x34). | sûr |
| `void IVBlankProcess_SetFrameReady(void *arg0)` | `0x02053340` | Signale en fin d'image que les processus de VBlank peuvent s'exécuter (octet +0x34 de la liste). | sûr |
| `M2C_UNK **IVBlankProcess_BaseDtor(M2C_UNK **arg0)` | `0x0205334c` | Destructeur de base des processus de VBlank : retire l'objet de la liste gVBlankProcesses (0x0213e3d4). | sûr, original |
| `M2C_UNK **IVBlankProcess_DeletingDtor(M2C_UNK **arg0)` | `0x02053384` | Destructeur d'un processus de VBlank : le retire de la liste gVBlankProcesses (0x0213e3d4) puis libère l'objet. | sûr, original |
| `M2C_UNK **IVBlankProcess_Dtor(M2C_UNK **arg0)` | `0x020533c4` | Destructeur d'un processus de VBlank : retire l'objet de la liste gVBlankProcesses (0x0213e3d4). | sûr, original |
| `void *IVBlankProcess_Ctor(void *arg0, s8 arg1, s32 arg2)` | `0x020533fc` | Inscrit un processus appelé à chaque VBlank : arg1 = attend une image prête, arg2 = 0 en fin de liste, 1 au début. | sûr, original |
| `void State_Update(u8 *arg0)` | `0x020659cc` | Mise à jour de State à chaque image : santé mentale (+0x2164), chantiers (+0x41F8), bronzage effacé après une heure (+0x47C0, +0x47C4), effet et son 0x172 quand de l'argent est gagné. | sûr |
| `void CMap_Update(Obj *o)` | `0x02076d00` | Mise à jour de la carte de jeu : fait tourner la salle, la table des PNJ, la jauge de santé mentale et la bulle du joueur ; rien si le jeu est en pause (data_027e0004 bit 8). | sûr, original |
| `void CMap_Start(Obj *o)` | `0x02076f00` | Ouverture de la carte : +8 = mode d'arrivée (5 nouvelle partie, 6 reprise), +0xC = salle, +0x10 = entrée ; règle la caméra selon la salle, charge la salle et place le joueur. | sûr, original |
| `s32 Game_DetectSims2GbaCartridge(s32 *arg0, s32 arg1)` | `0x02077ce4` | Renvoie 1 si la cartouche GBA insérée porte le code B46E (Les Sims 2 GBA) ; si arg1 est non nul, affiche aussi le texte 0x998. *arg0 = tuile de texte suivante. | sûr |

### itcm

ITCM (mémoire rapide), toujours chargé, 1 fonction.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void Game_OnVBlank(void)` | `0x01ffb234` | Interruption VBlank : compte les images et les images par seconde, envoie textures, OAM, fonds et palettes, exécute les traitements IVBlankProcess et lance le mixage du son. | sûr |
