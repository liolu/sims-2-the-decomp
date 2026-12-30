# Les Sims 2 (Japon) : modifier le jeu, sujet par sujet

*Version `ASJJ`. [Retour à l’index](README.md)*

Mêmes explications que les [fiches de la version Europe](../../../../docs/fonctions/README.md), avec **les adresses de cette version**, calculées en comparant le code des deux versions. Les recettes ont été lancées le 2026-12-30 au début d'une partie neuve de cette version. Constaté : argent, objet dans les poches, santé mentale, compétences, amitié, caméra, personnages géants. La fonction rend bien la nouvelle valeur pour le prix des chambres, la pluie, la musique et le nom de salle. **Pas constaté ici** (la scène d'ouverture les bloque) : message à l'écran et trajet vers le Hotel Lobby.

**Particularité du Japon** : le nom du joueur prend 8 octets de plus. Dans la structure State, tout ce qui se trouve après lui (à partir de +0x5B en Europe) est décalé de 8 : l’argent est à +0x2F68 au lieu de +0x2F60. Les décalages ci-dessous en tiennent déjà compte.

Sommaire : [Boucle principale](#boucle-principale), [Mémoire et listes](#mémoire-et-listes), [Fichiers et archive rom.bin](#fichiers-et-archive-rombin), [Sauvegarde](#sauvegarde), [Boutons et stylet](#boutons-et-stylet), [Son et musique](#son-et-musique), [Vidéos](#vidéos), [Calcul et hasard](#calcul-et-hasard), [Copies mémoire et caches](#copies-mémoire-et-caches), [Images 2D : fonds et sprites](#images-2d--fonds-et-sprites), [Images 3D](#images-3d), [Animations](#animations), [Fondus et palettes](#fondus-et-palettes), [Caméra](#caméra), [Textes](#textes), [Menus et messages](#menus-et-messages), [Acteurs](#acteurs), [Contrôleurs](#contrôleurs), [Joueur : santé mentale, compétences](#joueur--santé-mentale-compétences), [Personnages, humeurs et téléphone](#personnages-humeurs-et-téléphone), [Objets et meubles](#objets-et-meubles), [Poches, argent et boutique](#poches-argent-et-boutique), [Hôtel : chambres, clients, factures](#hôtel--chambres-clients-factures), [Monde et salles](#monde-et-salles), [Collisions et déplacements](#collisions-et-déplacements), [Objectifs et missions](#objectifs-et-missions), [Scripts des salles](#scripts-des-salles), [Conversations](#conversations), [Mini-jeux](#mini-jeux), [Manette de jeu (écran du bas)](#manette-de-jeu-écran-du-bas), [Création du Sim](#création-du-sim), [Heure et météo](#heure-et-météo), [Sans fil local](#sans-fil-local), [Bibliothèque C, C++ et démarrage](#bibliothèque-c-c-et-démarrage), [Bibliothèque Nintendo](#bibliothèque-nintendo).

## Boucle principale

`main` prépare la console, puis appelle `Game_Update` (`0x02047c04`) à chaque image : entrées, menu courant de chaque écran, messages, fondus. L'état de la partie avance dans `State_Update` (`0x020659f0`). Chaque écran du jeu est un **menu** numéroté (carte, console du joueur, boutique...) : `Game_OpenMenu` (`0x0204811c`) demande le suivant, `Game_LoadMenuOverlay` (`0x02046b80`) charge son code et `Game_CreateMenu` (`0x02046c38`) le crée.

**Pour un mod**

- **Agir à chaque image** : `nds.on_frame` suffit presque toujours. Pour n'agir que pendant une partie, accrochez `State_Update` (`0x020659f0`).
- **Savoir quel écran est ouvert** : `Game_GetPreviousMenuId` (`0x020480e4`) et `Game_GetPendingMenuId` (`0x020480f0`). Le menu 2 est la carte (`CMap`, le jeu en 3D), le 12 la console du joueur en bas.
- **Attendre le bon moment** : `State_CanChangeRoom` (`0x02064254`) rend 1 quand le joueur a la main (pas de message, pas de menu en attente).

```lua
nds.hook(0x020659f0, function(state, r1, r2, r3, original)
	-- ici : une image de la partie va être calculée ; state = l'état de la partie
	return original(state, r1, r2, r3)
end)
```

## Mémoire et listes

Le jeu a cinq tas créés par `Mem_InitHeaps` (`0x0204667c`) ; `Mem_New` (`0x020468a0`) et `Mem_Alloc` (`0x020464ec`) réservent, `Mem_Delete` (`0x02046858`) et `Mem_Free` (`0x020464b0`) libèrent. Les acteurs, contrôleurs et effets sont rangés dans des listes chaînées (`CListManager_...`).

**Pour un mod**

- Ne gardez jamais une adresse d'acteur ou de menu d'une image à l'autre : relisez le pointeur global, l'objet a pu être détruit.
- Un mod n'a presque jamais besoin de mémoire du DS : gardez vos données dans vos propres variables. Il en faut seulement pour donner un nouveau texte ou une nouvelle image au jeu ; prenez-la alors avec `Mem_Alloc` (`0x020464ec`).
- `Mem_Copy` (`0x020462e0`) et `Mem_Set` (`0x02046398`) sont les copies et remplissages les plus utilisés du jeu.

## Fichiers et archive rom.bin

Presque tout est dans une seule archive, `rom.bin` : un fichier = un numéro. `RomBin_Load` (`0x020445ec`) charge le fichier tel quel, `RomBin_LoadUnpacked` (`0x020445b4`) le décompresse, `RomBin_Unload` (`0x0204450c`) le rend. Les fichiers restent dans un cache. Les vidéos et les sons (`SoundData.rom`) sont à part et passent par les fonctions `FS_...`.

**Pour un mod**

- **Savoir quel fichier est lu** : accrochez `RomBin_LoadUnpacked` (`0x020445b4`) et `RomBin_Load` (`0x020445ec`), et notez leur numéro.
- **Remplacer un fichier** : le plus simple est l'export et la réimportation de l'app, sans code. En code, passez par `nds.on_rom_read`.
- Un fond d'écran commence par quatre u16 : palette, contenu, compression, numéro de palette.

## Sauvegarde

`State_Save` (`0x02064758`) écrit toute la partie dans un tampon de 0xAA0 octets, morceau par morceau (`..._WriteSave`), et `State_Load` (`0x02064954`) la relit (`..._ReadSave`). La mémoire de la cartouche est découpée en pages par `Card_...` : partie, tableaux, musiques, sons, chacune avec une somme de contrôle.

**Pour un mod**

- **Modifier la partie au chargement** : accrochez `State_Load` (`0x02064954`), appelez `original`, puis changez les champs de State.
- **Partie neuve** : `State_Reset` (`0x02064fb8`) fixe l'argent de départ (2000), les salles déjà construites et les drapeaux.
- N'écrivez pas vous-même dans la mémoire de la cartouche : les sommes de contrôle seraient fausses, et `Card_CleanCorruptPages` (`0x0204dfe4`) **efface les pages abîmées** au démarrage. Travaillez sur une copie de votre sauvegarde.

## Boutons et stylet

`Stylus_Update` (`0x0204f9e8`) lit le stylet une fois par image. Le résultat est dans la structure pointée par `[0x0213d43c]` : contact, position X à +0x2A, Y à +0x2C. Les zones à toucher sont des objets `IActorStylus` : `IActorStylus_Update` (`0x0201744c`) appelle leurs fonctions `OnTouchStart`, `OnTouchMove`, `OnTouchEnd` et `OnClick`.

**Pour un mod**

- **Ajouter une touche** : lisez `nds.key_down(code)` (clavier du PC) ; vous ne gênez pas les boutons du jeu.
- **Changer l'effet d'un bouton de l'écran** : accrochez la fonction `..._OnClick` ou `..._OnTouchEnd` de sa classe (par exemple dans [Manette de jeu](../../../../docs/fonctions/hud-gamepad.md)).
- `State_SetInputLock` (`0x0200fb30`) bloque ou rend les commandes du joueur.

## Son et musique

Le moteur sonore est propre au jeu : les musiques sont des morceaux de type « module » (Impulse Tracker), lus par trois lecteurs (0 musique, 1 jingle, 2 sonnerie) et mélangés aux bruitages par `SoundMixer_...`.

**Pour un mod**

- **Jouer un bruitage** : `Sound_Play` (`0x020d54a8`) (numéro). La table `gSoundTable (0x021367a4)` donne ses variantes, `gSoundSamples (0x02137224)` l'échantillon et la fréquence.
- **Lancer une musique** : `Music_Play` (`0x020d4f38`) (0 à 0x29). `CScene_PlayMusic` (`0x02084bd0`) choisit celle de la salle ; `Room_GetMusic` (`0x02088134`) rend le numéro selon l'heure.
- **Volumes** : `Music_SetVolume` (`0x020d5830`), `SoundMixer_SetSfxVolume` (`0x020d82dc`) (0 à 0x7F).

```lua
-- toujours la même musique dans les salles
nds.hook(0x02088134, function(salle, moment, r2, r3, original)
	return 3, 0  -- numéro de musique, 0 à 0x29
end)

-- F9 : joue un bruitage
local avant = false
nds.on_frame(function()
	local appui = nds.key_down(0x42)
	local nouveau = appui and not avant
	avant = appui  -- avant l'appel, voir l'index
	if nouveau then nds.call(0x020d54a8, 0x15A) end
end)
```

## Vidéos

Les films sont des fichiers `.bik` : `Video_Open` (`0x02048d98`) les ouvre, `Video_Update` (`0x02048bf4`) avance d'une image, `Video_Close` (`0x02048b90`) ferme. Le décodage est celui de la bibliothèque Bink (`BinkOpen`, `BinkVideo_...`, `BinkAudio_...`).

**Pour un mod**

- **Passer les vidéos** : faites rendre 1 à `Video_IsFinished` (`0x02048bec`) ; le jeu ferme alors le film comme s'il était terminé. Non essayé.
- **Remplacer une vidéo** : l'app sait réimporter un film dans ce format, sans code.

## Calcul et hasard

Les nombres à virgule sont en virgule fixe : 0x1000 = 1,0. Vecteurs `Vec3_...`, matrices `MTX_...`, trigonométrie `FX_...`. Le hasard vient de `Random_GetUpTo` (`0x0204ca7c`), `Random_GetRange` (`0x0204cbc0`) et `Random_Chance` (`0x0204c934`) (en pour cent).

**Pour un mod**

- Toutes les loteries du jeu passent par ces trois fonctions, mais les changer pour tout le jeu a beaucoup d'effets : visez plutôt la fonction qui les appelle.

```lua
-- observer les tirages « en pour cent »
nds.hook(0x0204c934, function(pourcent, r1, r2, r3, original)
	local oui, r = original(pourcent, r1, r2, r3)
	nds.log("tirage", pourcent, oui)
	return oui, r
end)
```

## Copies mémoire et caches

Copies rapides du SDK Nintendo (`MI_...`), DMA et caches du processeur (`DC_...`, `IC_...`).

**Pour un mod**

- Rien à accrocher ici : ces fonctions tournent des milliers de fois par image, une accroche ralentirait le jeu.
- Après avoir écrit une image ou une palette destinée au processeur graphique, le jeu appelle `DC_FlushRange` (`0x020fa980`) ; faites de même si vous écrivez en code natif.

## Images 2D : fonds et sprites

Deux familles : les **fonds** (`Bg_...`, quatre calques par écran, 0x74 octets par calque à `0x02138f18`) et les **sprites** (`Oam_...`, `CActorSprite_...`). La variable `0x027e0000` dit sur quel écran on travaille ; `Screen_PushCurrent` (`0x02001944`) et `Screen_PopCurrent` (`0x02001914`) la changent.

**Pour un mod**

- **Déplacer un calque** : `Bg_SetScrollPixels` (`0x0203c268`) ; le cacher ou le montrer : `Bg_HideLayer` (`0x0203d0ac`), `Bg_ShowLayer` (`0x0203d0d8`).
- **Placer un sprite** : les champs +0x50 et +0x54 d'un `CActorSprite` sont sa position (0x1000 = 1 pixel).
- Limites par écran : 128 sprites, 16 palettes, 32 rotations.
- Pour ajouter du texte ou une image par-dessus le jeu, l'app offre `nds.on_present` : plus simple, et sans prendre de mémoire vidéo.

## Images 3D

`Render3D_BeginFrame` (`0x020bc470`) et `Render3D_EndFrame` (`0x020bc410`) encadrent le dessin. Les modèles (`Model_...`, `ModelAnim_...`) sont au format NitroSystem ; les fonctions `NNS_G3d...` et `G3...` sont celles de Nintendo.

**Pour un mod**

- **Contours, antialiasing, transparence, lumières** : `Render3D_SetOption` (`0x020bc0cc`). Les quatre lumières sont à +0x1C0 du moteur 3D (`[0x0213f4b4]`), 0x10 octets chacune.
- **Montrer ou cacher une partie d'un modèle** : `ModelAnim_SetNodeVisible` (`0x020b8ad8`) (coiffures, vêtements).
- **Changer la peau d'un personnage** : `TexImage_LoadRawWithPalette` (`0x020bd43c`) puis `ModelRes_SetImage` (`0x020bba14`) (à +0x1A4 de l'acteur) : une palette de 0x200 octets, puis 64 × 64 pixels en 256 couleurs.
- **Éclairage des salles selon l'heure** : `RoomLight_Update` (`0x02085c14`).

## Animations

`Actor_PlayAnim` (`0x02011090`) lance une animation sur un acteur ; `ModelAnim_Play` (`0x020b8e7c`) et `ModelAnim_Queue` (`0x020b8d28`) font le travail sur le modèle. Le numéro 0x135 veut dire « aucune animation ».

**Pour un mod**

- **Vitesse** : champ +0xA8 de `ModelAnim` (acteur + 0x14C), 0x1000 = normale.
- **Animation courante** : acteur + 0x1FE.
- **Remplacer une animation par une autre** : accrochez `Actor_PlayAnim` (`0x02011090`) et changez le numéro. Les deux doivent exister dans le modèle du personnage.

## Fondus et palettes

`Fade_SetMode` (`0x0204edcc`) choisit les calques et la couleur (0 noir, 1 blanc), puis `Fade_StartOut` (`0x0204edf4`) ferme et `Fade_StartIn` (`0x0204ee40`) ouvre. `Palette_...` charge les couleurs et anime les cycles.

**Pour un mod**

- **Fondus plus rapides** : accrochez `Fade_StartOut` (`0x0204edf4`) et `Fade_StartIn` (`0x0204ee40`) pour changer leur durée ; ne les supprimez pas, le jeu attend leur fin avec `Fade_IsActive` (`0x0204ecc4`).
- **Teinter un fond** : modifiez la palette juste après `Palette_LoadBgFile` (`0x0203f300`).

## Caméra

La caméra est la structure fixe `0x02139a94` : position à +0, angles à +0xC, état à +0x264 (1 fixe, 3 tourne autour du joueur, 5 et 8 attachée à un acteur, 6 transition, 7 trajet, 9 retour), distance à +0x26C, limites à +0x278 et +0x27C, angle à +0x2B0. `Camera_Update` (`0x020bb448`) la calcule à chaque image, `Camera_UpdateOrbit` (`0x020b9d24`) quand elle suit le joueur.

**Pour un mod**

- **Voir de plus loin** : écrivez la distance juste avant `Camera_UpdateOrbit` (`0x020b9d24`) ; le jeu la réduit encore s'il y a un mur.
- **Secousse** : `Camera_StartShake` (`0x020b99c0`) ; **regarder un point** : `Camera_LookAt` (`0x020bb454`).
- **Angle de vue** : +0x88 est la vue 3D (`View3D_...`), avec l'ouverture verticale à +0x178.

```lua
-- caméra plus éloignée du joueur : 70 unités au lieu de 42
nds.hook(0x020b9d24, function(camera, r1, r2, r3, original)
	nds.write32(camera + 0x26C, 70 * 0x1000)
	return original(camera, r1, r2, r3)
end)
```

## Textes

Un texte = un numéro (2716 textes, cinq langues). `Text_GetString` (`0x020524a8`) rend le texte, `Text_ExpandParams` (`0x02051a84`) remplace `@1`, `@2`..., `Text_Draw...` dessine. La langue vient de `Text_GetLanguage` (`0x020524d8`) et de `Text_LoadLanguage` (`0x020524e8`).

**Pour un mod**

- **Changer un texte** : accrochez `Text_GetString` (`0x020524a8`). Le plus simple est de rendre un autre numéro ; pour un texte neuf, rendez l'adresse d'un tampon à vous dans la mémoire du DS.
- **Repères** : 0x43 + salle = nom de la salle, 0x143 + PNJ = nom du personnage, 0x65B + n = objectif, 0x735 + n = action (« Pick up », « Sit »...), 0x853 à 0x905 = appels des clients.
- **Traduire tout le jeu** : l'app exporte et réimporte les textes ; le mod `mod-langue` est un exemple complet.

```lua
-- le Hotel Lobby (texte 0x50) prend le nom du Penthouse (0x57)
nds.hook(0x020524a8, function(id, r1, r2, r3, original)
	if id == 0x50 then id = 0x57 end
	return original(id, r1, r2, r3)
end)
```

## Menus et messages

Un menu est une classe avec trois fonctions : `Start`, `Update`, `Stop`. `Game_ShowPopup` (`0x0205892c`) affiche un message : gestionnaire, numéro de texte, numéro de titre (-1 = aucun), boutons, étiquette, animation.

**Pour un mod**

- **Ouvrir un menu** : `Game_OpenMenuOnCurrentScreen` (`0x020481a0`) ou `Game_OpenMenuOnOtherScreen` (`0x0204813c`). Quelques numéros : 2 carte, 8 téléphone, 9 création du Sim, 12 console, 17 ticket à gratter, 18 musique, 32 construction, 37 boutique, 48 échanges.
- **Afficher un message** : `Game_ShowPopup` (`0x0205892c`) quand aucun autre n'est ouvert (`Game_HasPendingPopup` (`0x02048104`)). Elle a six arguments, trop pour `nds.call` : la recette dépose le message en attente dans la structure du jeu (texte +0xE38, titre +0xE3C), et le jeu l'affiche lui-même.

```lua
-- F8 : affiche le texte 0x991 du jeu (« Mission Goal completed! ») dans un message
local function lire(adresse)  -- pointeur global, nil si le jeu n'est pas prêt
	local p = nds.read32(adresse)
	if p >= 0x02000000 and p < 0x02400000 then return p end
end
local avant = false
nds.on_frame(function()
	local appui = nds.key_down(0x41)
	local nouveau = appui and not avant
	avant = appui
	local jeu, state = lire(0x02139a84), lire(0x0213df5c)
	if nouveau and jeu and state and nds.call(0x02064254, state) == 1 then
		nds.write32(jeu + 0xE3C, 0xFFFFFFFF)  -- titre : aucun
		nds.write8(jeu + 0xE40, 0)
		nds.write32(jeu + 0xE38, 0x991)  -- numéro du texte
	end
end)
```

## Acteurs

Tout ce qui bouge est un `CActor` : le joueur, les personnages, les objets. Champs utiles : +4 drapeaux (1 visible, 0x40000 sans gravité, 0x2000000 en pause), +0xA numéro, +0xC type (1 joueur, 2 personnage, 3 sortie, 0xB objet), +0x10 vitesse, +0x78 position X, Y, Z, +0x84 angles, +0x90 taille, +0x130 interaction, +0x210 transparence.

**Pour un mod**

- **Trouver un acteur** : `World_FindActor` (`0x02087150`) (type, numéro), `World_FindNearestActor` (`0x02086d00`).
- **Changer ce que fait un personnage ou un objet** : `CActorCharacter_InitBehaviour` (`0x0200ad3c`) et `CActorObject_InitBehaviour` (`0x02011dfc`) associent chaque numéro à ses contrôleurs et à son interaction.
- **Taille** : les trois valeurs à +0x90 valent 0x1000 en temps normal.

```lua
-- personnages géants (sauf le joueur)
nds.hook(0x0200b448, function(objet, npc, r2, r3, original)
	local acteur, r = original(objet, npc, r2, r3)
	for i = 0, 2 do nds.write32(acteur + 0x90 + i * 4, 0x1800) end
	return acteur, r
end)
```

## Contrôleurs

Un **contrôleur** est un comportement posé sur un acteur : marcher vers un point, jouer une animation, s'asseoir, attaquer. Il y en a 75 sortes ; `CControllerManager_CreateController` (`0x01ff9ad0`) les fabrique d'après leur numéro. `Actor_PushController` (`0x020117e8`) empile (le dernier posé passe en premier), `Actor_AddController` (`0x020117d8`) ajoute en parallèle, `Actor_SendMessage` (`0x020117f8`) leur parle.

**Pour un mod**

- **Lire une suite d'actions** : les scènes empilent leurs contrôleurs à l'envers ; lisez le code de bas en haut.
- **Savoir ce que fait le joueur** : `CControllerManager_GetTopType` (`0x020187e4`) rend le numéro du contrôleur actif. 7 = le joueur a la main.
- **Champs** : +4 acteur, +8 paramètres, +0x10 numéro, +0x12 bit 0 = à détruire, +0x13 terminé.
- Messages utiles au joueur : 0x0C duel social, 0x0D utiliser un objet, 0x11 pistolet à eau, 0x13 bloquer les commandes, 0x21 point de compétence, 0x4B ouvrir la carte.

## Joueur : santé mentale, compétences

Les données du joueur sont à State+0x18 (`Player_...`), la santé mentale à State+0x216c (`Sanity_...` : valeur +0, maximum +4), son acteur à World+0xF8. Les cinq compétences sont des octets de 0 à 10 à State+0x63 : créativité, affaires, physique, charisme, mécanique.

**Pour un mod**

- **Compétences** : `Player_AddSkillPoint` (`0x020834fc`), ou écrivez les octets.
- **Vitesse** : `Player_MoveCameraRelative` (`0x02032780`) reçoit « courir » en deuxième argument.
- **Position** : acteur + 0x78 (X, Y, Z en 0x1000 = 1 unité) ; `World_PlaceOnGround` (`0x020872cc`) repose l'acteur sur le sol.

```lua
-- santé mentale toujours pleine, compétences au maximum
nds.hook(0x020659f0, function(state, r1, r2, r3, original)
	local a, b = original(state, r1, r2, r3)
	nds.write32(state + 0x216c, nds.read32(state + 0x2170))
	for i = 0, 4 do nds.write8(state + 0x63 + i, 10) end
	return a, b
end)
```

## Personnages, humeurs et téléphone

57 fiches de 0x2C octets à State+0x21E4 : salle +4, état +0x10 (0 absent, 1 attend à l'accueil, 5 client, 0xA visiteur, 9 ennemi), numéro +0x18, humeur +0x1A, niveau d'amitié +0x1B, points d'amitié +0x1C (-100 à 100). `Npc_UpdateAll` (`0x02079e18`) les fait vivre. Les clients téléphonent grâce aux fonctions `GuestEvent_...`, une par texte et par humeur.

**Pour un mod**

- **Amitié** : `Npc_AddFriendship` (`0x020826e4`) (fiche, points). **Humeur** : `Npc_SetMood` (`0x02082764`) (fiche, 0 neutre, 1 colère, 2 romantique, 3 triste, 4 loufoque, 1).
- **Nom d'un personnage** : `Npc_GetName` (`0x020826c8`).
- **Faire appeler quelqu'un** : `Npc_SendPhoneCall` (`0x020787ac`) (texte 0x853 et suivants).
- **Duel social** : `SocialGame_ResolveChoice` (`0x020b0548`) calcule les points ; table des coups à `0x021259d4`.

```lua
-- F7 : tout le monde devient ami
local function lire(adresse)  -- pointeur global, nil si le jeu n'est pas prêt
	local p = nds.read32(adresse)
	if p >= 0x02000000 and p < 0x02400000 then return p end
end
local avant = false
nds.on_frame(function()
	local appui = nds.key_down(0x40)
	local nouveau = appui and not avant
	avant = appui
	local state = lire(0x0213df5c)
	if nouveau and state then
		for i = 0, 56 do nds.call(0x020826e4, state + 0x21E4 + i * 0x2C, 100) end
	end
end)
```

## Objets et meubles

Chaque objet a une fiche de 0x12 octets dans la table `0x0212252c` : `ObjectDef_GetObject` (`0x0208aebc`) la rend (nom +8 = numéro de texte, prix +0xE). Quand on le touche, sa classe `CInteractable...` donne la liste des actions, et `DoAction` les exécute. `Interactable_Create` (`0x0208c238`) choisit la classe d'après le numéro.

**Pour un mod**

- **Prix d'un objet** : u16 à +0xE de sa fiche. La boutique vend au double et rachète au prix simple.
- **Changer l'effet d'un objet** : accrochez `CInteractableXxx_DoAction` (par exemple `CInteractableMoneyMachine_DoAction` (`0x02094be4`)) ; l'action demandée est en argument, son texte est 0x735 + action.
- **Interdire ou permettre une action** : `..._IsActionEnabled`.

## Poches, argent et boutique

L'argent est à State+0x2F68 (0 à 999999), le total gagné à +0x2F6C, le total dépensé à +0x2F70. Les six poches : objets u16 à State+0x28, nombre à State+0x2164.

**Pour un mod**

- **Donner un objet** : `Pocket_AddItem` (`0x02083c90`) avec State+0x18 et le numéro ; vérifiez d'abord qu'il y a moins de six objets, la fonction ne le fait pas.
- **Retirer, chercher** : `Pocket_RemoveItemAt` (`0x02083c28`), `Pocket_FindItem` (`0x02083be4`) (6 = absent).
- **Contenu des boutiques** : `CBuyMenu_FillGeneralStore` (`0x0214a91c`) (douze objets tirés selon la date) et `CBuyMenu_FillFoodShop` (`0x0214ae5c`).
- **Objets à ramasser** (plaques, gourdes, barres, pièces de vaisseau) : octets à State+0x24 à +0x27.

```lua
-- argent au maximum, et F10 donne une potion de croissance (objet 0x51)
local function lire(adresse)  -- pointeur global, nil si le jeu n'est pas prêt
	local p = nds.read32(adresse)
	if p >= 0x02000000 and p < 0x02400000 then return p end
end
local avant = false
nds.on_frame(function()
	local state = lire(0x0213df5c)
	if not state then return end
	nds.write32(state + 0x2F68, 999999)
	local appui = nds.key_down(0x43)
	local nouveau = appui and not avant
	avant = appui
	if nouveau and nds.read8(state + 0x2164) < 6 then
		nds.call(0x02083c90, state + 0x18, 0x51)
	end
end)
```

## Hôtel : chambres, clients, factures

L'hôtel est à State+0x4200 (`Hotel_...`) : six chambres de 0x58 octets (jusqu'à 14 meubles), salles disponibles à +0x210, salles construites à +0x218, fins de travaux à +0x220. Les factures sont à State+0x41EC (`Bills_...`), la saleté dans `Ick_...` et `Dust_...`.

**Pour un mod**

- **Prix d'une nuit** : `Room_GetBasePrice` (`0x02077c54`) (400 à 1000) ; note complète : `Npc_GetRoomBill` (`0x0207fbbc`).
- **Clients** : `Npc_UpdateArrivals` (`0x0207ed14`), `Npc_CheckIn` (`0x0207f1ac`), `Npc_CheckOut` (`0x0207f4fc`).
- **Ouvrir une salle** : `Hotel_SetRoomUnlocked` (`0x02073570`) (peut être construite) ou `Hotel_SetRoomBuilt` (`0x02073490`) (construite). La seconde peut lancer la suite de l'histoire : sauvegardez avant.
- **Nettoyer** : `Dust_ClearAllRooms` (`0x0205f380`), `Ick_ClearAll` (`0x0207432c`).

```lua
-- chambres deux fois plus chères, factures à zéro
nds.hook(0x02077c54, function(salle, r1, r2, r3, original)
	local prix, r = original(salle, r1, r2, r3)
	return prix * 2, r
end)
nds.hook(0x020759c0, function() return 0, 0 end)
```

## Monde et salles

La structure `World` (`[0x0213e0a8]`) contient la salle courante : numéro +0xF4, joueur +0xF8, décor +0xFC. `World_LoadRoom` (`0x02087f28`) charge une salle, `World_UnloadRoom` (`0x02087df8`) la vide. 33 salles, de 0 à 0x20 : 5 Town Square, 9 Desert, 0xD Hotel Lobby, 0xE Jail, 0x14 Penthouse ; nom = texte 0x43 + numéro. Leur description est dans la table `0x02132dcc`.

**Pour un mod**

- **Savoir où est le joueur** : lisez `nds.read32(monde + 0xF4)`.
- **Agir à l'entrée d'une salle** : accrochez `World_LoadRoom` (`0x02087f28`) (deuxième argument = salle).
- **Aller ailleurs** : demandez le menu 2 (la carte) avec le numéro de la salle, et le menu 12 (la console), comme `Script_OpGoToRoom` (`0x02042330`). La recette le fait. Une salle pas encore ouverte peut dérouter l'histoire : essayez sur une copie de la sauvegarde.
- **Zones** : `World_AddZone` (`0x0209b298`), `World_CheckTriggerZones` (`0x02085ff0`) (0x12 sortie, 0x13 déclencheur).
- **Incendies** : `Fire_AddToRoom` (`0x02063d24`), `Fire_Reset` (`0x02064020`).

```lua
-- noter chaque salle visitée
nds.hook(0x02087f28, function(monde, salle, r2, r3, original)
	nds.log("salle", salle)
	return original(monde, salle, r2, r3)
end)

-- F6 : va au Hotel Lobby
local function lire(adresse)  -- pointeur global, nil si le jeu n'est pas prêt
	local p = nds.read32(adresse)
	if p >= 0x02000000 and p < 0x02400000 then return p end
end
local avant = false
nds.on_frame(function()
	local appui = nds.key_down(0x3F)
	local nouveau = appui and not avant
	avant = appui
	local jeu, state = lire(0x02139a84), lire(0x0213df5c)
	if nouveau and jeu and state and nds.call(0x02064254, state) == 1 then
		local haut, bas = jeu + 0xDF0, jeu + 0xE10  -- menu demandé pour chaque écran
		nds.write32(haut + 4, 4)
		nds.write32(haut + 8, 0xD)  -- salle
		nds.write32(haut + 12, 0)  -- entrée
		nds.write32(haut, 2)
		for i = 4, 12, 4 do nds.write32(bas + i, 0) end
		nds.write32(bas, 12)
	end
end)
```

## Collisions et déplacements

`World_MoveActor` (`0x020876cc`) déplace un acteur contre le décor et les autres acteurs, avec la gravité. Les acteurs ont des formes (`CShape...` : sphère, cylindre, cube) ; `GroundMover_...` garde les pieds au sol (pente +0xC, hauteur de marche +0x10).

**Pour un mod**

- **Traverser les murs** : `World_MoveActor` (`0x020876cc`) laisse déjà passer le fantôme (personnage 0x37).
- **Voler** : mettez le drapeau 0x40000 (sans gravité) à +4 de l'acteur.
- **Toucher les objets de plus loin** : `World_ListTargetsByAngle` (`0x02086128`) reçoit la distance en troisième argument.
- **Tester un trajet libre** : `World_SweepBetween` (`0x020871cc`) rend 0x2000 si rien ne gêne.

## Objectifs et missions

L'histoire suit cinq missions et leurs objectifs, à State+0x2F80 : premier octet = mission, puis un octet par objectif (bit 1 débloqué, bit 2 terminé). `Goal_Unlock` (`0x020777f8`), `Goal_Complete` (`0x0207764c`), `Goal_IsCompleted` (`0x02077a00`). Les **drapeaux** de l'histoire sont des bits : `State_GetFlag` (`0x020646f8`) et `State_SetFlag` (`0x02064720`) (0 à 0x57). Les demandes des clients (10 au plus) passent par `Npc_AddQuest` (`0x02079d00`) et `Npc_Complete...Quest`.

**Pour un mod**

- **Terminer un objectif** : `Goal_Complete` (`0x0207764c`), avec State+0x2F80 et son numéro. C'est définitif dans la sauvegarde : gardez une copie.
- **Récompenses** : elles sont dans les fonctions `Npc_Complete...Quest` (150 pour un sauvetage, 300 pour les aliens).
- **Événements au hasard** : `Npc_StartGoonRaid` (`0x02078c70`) lance une attaque de bande.
- **Observer l'histoire** : accrochez `State_SetFlag` (`0x02064720`) et notez le numéro.

## Scripts des salles

Chaque salle a un fichier de scripts : groupes d'acteurs, scripts, trajets de caméra. `ScriptSet_RunScript` (`0x02052a10`) lance un script ; un `CScriptController` exécute ses commandes. Les 82 commandes sont dans la table `0x0211dfdc` et s'appellent `Script_Op...` : la première valeur est le contexte, la seconde l'adresse des paramètres.

**Pour un mod**

- **Commandes utiles** : `Script_OpGoToRoom` (`0x02042330`) (0x0F), `Script_OpAddMoney` (`0x02041734`) (0x20), `Script_OpPlayMusic` (`0x02042780`) (0x05).
- **Suivre un script** : accrochez une ou plusieurs commandes et notez leurs paramètres (des u16).
- **À l'arrivée dans une salle** : `RoomScripts_RunStartScripts` (`0x02052f44`) et `RoomScripts_SpawnStartGroups` (`0x020530b0`).

```lua
-- voir les scripts qui donnent ou prennent de l'argent
nds.hook(0x02041734, function(contexte, params, r2, r3, original)
	local montant = nds.read16(params)
	nds.log("script : argent", montant)
	return original(contexte, params, r2, r3)
end)
```

## Conversations

`Npc_StartConversation` (`0x02082a04`) ouvre la conversation attribuée à un personnage ; le menu `CTextConversationMenu` affiche les lignes une par une (`CTextConversationMenu_ShowNextLine` (`0x021497f0`)). La table `0x0211ec98` donne, pour chaque conversation, sa liste de lignes : u16 texte, u8 personnage qui parle.

**Pour un mod**

- **Changer qui dit quoi** : modifiez les textes (voir [Textes](../../../../docs/fonctions/text.md)).
- **Donner une conversation à un personnage** : `Npc_SetConversation` (`0x02082ba8`) ; 0xD8 = aucune.
- **Passer plus vite** : `CTextConversationMenu_Update` (`0x02149cf0`) attend le stylet entre deux lignes.

## Mini-jeux

Un préfixe par jeu : `CMooGooMonkey_` (cartes des singes), `CPirateCards_` (cartes de pirates), `Arcade..._` (bornes), `CArtGallery_` (peinture), `CMusicGame_` (musique), `CWatergunMGMenu_`, `CVacuumMGMenu_`, `MD_Controller_` et `Treasure_` (détecteur de métaux), `CScratchPlayMenu_` (tickets).

**Pour un mod**

- **Bornes d'arcade** : table `0x0211dcec`, 12 octets par jeu (entrée, image, sortie). 0 Space Armada, 1 Baseball, 2 X Raider, 3 Bustin' Out, 4 Copter, 5 Sisyphus, 6 Pie Factory, 7 Billiards, 8 Deluxe Pool.
- **Meilleurs scores** : State+0x4684 (Space Armada), +0x468c (X Raider), +0x4690 (Bustin' Out), +0x4694 (Copter)...
- **Trésors du désert** : `Treasure_Scatter` (`0x020a4198`) enterre 148 objets, `Treasure_DigUp` (`0x020a3d50`) les donne.
- **Eau du pistolet** : State+0x18, plein à 0x64000.

```lua
-- pistolet à eau toujours plein
nds.hook(0x020659f0, function(state, r1, r2, r3, original)
	nds.write32(state + 0x18, 0x64000)
	return original(state, r1, r2, r3)
end)
```

## Manette de jeu (écran du bas)

L'écran du bas pendant le jeu est `GPMenu` : un cœur (`GPMenu_CCore_...`) et cinq onglets, 0 interactions, 1 poches, 2 objectifs, 3 relations, 4 options. `GPMenu_CCore_SwitchTab` (`0x02067a48`) change d'onglet.

**Pour un mod**

- **Changer un onglet** : ses fonctions sont `Open`, `Update`, `Close`, par exemple `GPMenu_CTabPockets_Update` (`0x0206d8d0`).
- **Cible courante** : l'onglet 0 fait tourner les objets proches (`GPMenu_CTabInteract_UpdateCarousel` (`0x02069668`)) ; `GPMenu_CTabInteract_HandleActionResult` (`0x0206b12c`) traite l'action choisie.
- **Cacher la console** : préférez `nds.on_present`, qui dessine par-dessus, plutôt que d'empêcher le menu de vivre.

## Création du Sim

`CCreateASim_Start` (`0x0214af74`) ouvre l'écran, avec une page par sujet (nom, cheveux, visage, vêtements, confirmation). L'apparence tient dans 0x24 octets : à acteur + 0x220 pendant le jeu, et à State+0x47B4 dans la sauvegarde. `State_SetPlayerLook` (`0x02065500`) la range.

**Pour un mod**

- **Peau, cheveux, vêtements** : `CCreateASim_SetSkinTone` (`0x02149f68`), `CCreateASim_SetHairStyle` (`0x02149ee0`), `CCreateASim_SetTopTexture` (`0x02149df0`)...
- **Vêtements disponibles** : table `gWardrobe (0x0214fc9c)` (six catégories par sexe). Elle est dans l'overlay `ov003` : elle n'est en mémoire que pendant cet écran.
- **Tenues spéciales** : `CCreateASim_SetSpecialOutfit` (`0x02149f84`) ; deux tenues se débloquent avec les bits 0x20000 et 0x40000 du premier mot de State.

## Heure et météo

Le jeu suit l'horloge de la console : date à State+0x47F8, heure à +0x4808, secondes à +0x4814. Au chargement, `State_CatchUpClock` (`0x02064114`) rattrape le temps passé (saleté, factures, clients). La pluie dépend de la date et de l'heure (`State_IsRainForecast` (`0x020645f8`)).

**Pour un mod**

- **Pluie** : faites répondre `State_IsRaining` (`0x02064574`) comme vous voulez.
- **Ambiance** (brouillard, ciel) : `Weather_Set` (`0x0208aa40`), de 0 à 11.
- **Moment de la journée** : `Time_GetDayPeriod` (`0x0204d13c`) rend 0 matin, 1 jour, 2 soir, 3 nuit.
- Ne reculez pas l'horloge : le jeu le remarque, et lance une invasion d'aliens.

```lua
-- il pleut tout le temps (0 = jamais)
nds.hook(0x02064574, function() return 1, 0 end)
```

## Sans fil local

`WH_...` est la couche simple au-dessus du sans-fil de Nintendo (`WM_...`) ; `WirelessSession_Update` (`0x020c3fac`) échange un paquet par image entre les consoles, pour les cartes de pirates, Moogoo Monkey et les échanges. Une somme de contrôle repère les parties qui divergent.

**Pour un mod**

- **À deux, les deux jeux doivent être identiques.** Un mod qui change les règles, le hasard ou l'argent doit être installé des deux côtés, ou rester inactif en partie sans fil.
- **Suis-je l'hôte ?** `WH_IsHost` (`0x020cbaec`) ; mon numéro : `WH_GetCurrentAid` (`0x020c43cc`). État de la liaison : `WH_GetSystemState` (`0x020c6d2c`) (1 repos, 4 connecté, 5 partage de données).

## Bibliothèque C, C++ et démarrage

Fonctions du compilateur CodeWarrior : bibliothèque C (`memset`, `sprintf`...), calcul sur les réels, exceptions C++, et préparation des objets globaux (`__sinit_...`). S'y ajoutent des destructeurs et relais écrits par le compilateur.

**Pour un mod**

- Rien à accrocher ici, sauf pour observer. `sprintf` sert à lire les textes que le jeu fabrique.
- Quelques fonctions gardent un nom commençant par `_Z` : c'est leur vrai nom, tel que le compilateur C++ l'écrit.

## Bibliothèque Nintendo

Le SDK de Nintendo : fils et interruptions (`OS_...`), graphisme (`GX_...`), cartouche (`CARD_...`), sans fil (`WM_...`), horloge (`RTC_...`), et NitroSystem (`NNS_...`). Ces noms sont publics et les mêmes dans beaucoup de jeux DS.

**Pour un mod**

- Le runtime natif remplace déjà une partie de ces fonctions : une accroche sur l'une d'elles peut ne jamais être appelée. Accrochez plutôt la fonction du jeu qui s'en sert.
- N'appelez pas une fonction qui attend (`OS_WaitIrq`, `OS_Sleep`...) depuis `nds.on_frame` : le jeu se bloquerait.
