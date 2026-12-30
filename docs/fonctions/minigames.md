# Mini-jeux

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Un préfixe par jeu : `CMooGooMonkey_` (cartes des singes), `CPirateCards_` (cartes de pirates), `Arcade..._` (bornes), `CArtGallery_` (peinture), `CMusicGame_` (musique), `CWatergunMGMenu_`, `CVacuumMGMenu_`, `MD_Controller_` et `Treasure_` (détecteur de métaux), `CScratchPlayMenu_` (tickets).

### Pour un mod

- **Bornes d'arcade** : table `0x0211e200`, 12 octets par jeu (entrée, image, sortie). 0 Space Armada, 1 Baseball, 2 X Raider, 3 Bustin' Out, 4 Copter, 5 Sisyphus, 6 Pie Factory, 7 Billiards, 8 Deluxe Pool.
- **Meilleurs scores** : State+0x467C (Space Armada), +0x4684 (X Raider), +0x4688 (Bustin' Out), +0x468C (Copter)...
- **Trésors du désert** : `Treasure_Scatter` (`0x020a4388`) enterre 148 objets, `Treasure_DigUp` (`0x020a3f40`) les donne.
- **Eau du pistolet** : State+0x18, plein à 0x64000.

```lua
-- pistolet à eau toujours plein
nds.hook(0x020659cc, function(state, r1, r2, r3, original)
	nds.write32(state + 0x18, 0x64000)
	return original(state, r1, r2, r3)
end)
```

## Toutes les fonctions

486 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [itcm](#itcm), [ov000](#ov000), [ov009](#ov009), [ov010](#ov010), [ov013](#ov013), [ov017](#ov017), [ov018](#ov018).

### main

Module principal, toujours chargé, 322 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CPirateCards_Update(void)` | `0x02001a8c` | Appelée à chaque image par le menu 16 : lance toute la logique du jeu de cartes des pirates sur l'instance unique gPirateCards (0x02139250). | sûr, original |
| `void CPirateCards_Start(void)` | `0x02001aa4` | Démarre le jeu de cartes des pirates : charge les décors des deux écrans, puis crée le paquet, les mains, les textes et les sprites. | sûr, original |
| `void CPirateCards_UpdateGame(Self *a)` | `0x02001acc` | Boucle de la partie : commandes sans fil, aide, état +0x2F0, glisser des cartes, fin de manche et victoire à 200 points ; gain = écart x 4, doublé si le message 0x866 est actif. | sûr |
| `void CPirateCards_UpdateHud(Obj *o)` | `0x02002464` | Réécrit à chaque image le nombre de cartes et le score de chaque joueur, les points du coffre (+0x2E4) et, toutes les 20 images, le niveau de liaison sans fil. | sûr |
| `void CPirateCards_DrawPlayerNames(u8 *arg0)` | `0x0200260c` | Affiche les deux noms : joueur et « Opponent » (texte 0x7E7) en local, ou noms reçus par la session sans fil ; copie dans +0x308 et +0x320. | sûr |
| `void CPirateCards_UpdateHelpMode(u8 *arg0)` | `0x0200270c` | Gère le bouton d'aide (x 0x9A-0xCA, y 3-0x1B) : l'appui suivant explique la zone de jeu, la pioche, la défausse ou la carte touchée (textes 0x69A-0x69C, 0x6A0 + numéro). | sûr |
| `void CPirateCards_ShowMessage(u8 *arg0, s32 arg1)` | `0x0200367c` | Ouvre le cadre de message sur la couche 3 avec le texte arg1 et bloque le jeu (+0x306, +0x2F7) ; ne fait rien si la partie est finie (+0x307). | sûr |
| `void CPirateCards_UpdateMessage(Obj *o)` | `0x020038d4` | Ferme le message au toucher ; en fin de partie, gère les boutons de confirmation puis quitte vers la carte (menu 2) ou l'écran titre (menu 0x18) et ferme la session. | sûr |
| `void CPirateCards_LoadBackgrounds(u8 *arg0)` | `0x02003b94` | Prépare les deux écrans : fichiers de fond 0x1946, 0x1948, 0x1949 en haut et 0x19D9 à 0x19DF en bas, défilement et ondulation de la mer. | sûr |
| `void CPirateCards_DiscardWireless(void)` | `0x020042ec` | Case 2 (sans fil) de la table gPirateDiscardFuncs (0x021176c8) pour la défausse de l'adversaire : fonction vide, les commandes viennent du réseau. | sûr |
| `void CPirateCards_DiscardHotSeat(void)` | `0x020042f0` | Défausse du second joueur sur la même console (+0x2F2 = 1) : traite le stylet sur la main +0x188 ; case 1 de gPirateDiscardFuncs (0x021176c8). | sûr |
| `void CPirateCards_DiscardAi(void)` | `0x0200430c` | Défausse de l'adversaire géré par la console (+0x2F2 = 0), case 0 de gPirateDiscardFuncs (0x021176c8) : appelle le choix automatique de la carte. | sûr |
| `void CPirateCards_PlayWireless(void)` | `0x02004324` | Case 2 (sans fil) de la table gPiratePlayFuncs (0x021176bc) pour la phase de jeu de l'adversaire : fonction vide. | sûr |
| `void CPirateCards_PlayHotSeat(void)` | `0x02004328` | Phase de jeu du second joueur sur la même console : traite le stylet sur la main +0x188 ; case 1 de gPiratePlayFuncs (0x021176bc). | sûr |
| `void CPirateCards_PlayAi(void)` | `0x02004344` | Phase de jeu de l'adversaire géré par la console, case 0 de gPiratePlayFuncs (0x021176bc) : lance le choix automatique des cartes à jouer. | sûr |
| `void CPirateCards_DrawWireless(void)` | `0x0200435c` | Case 2 (sans fil) de la table gPirateDrawFuncs (0x021176d4) pour la pioche : traite le toucher de la pioche ou de la défausse en mode réseau. | sûr |
| `void CPirateCards_DrawHotSeat(void)` | `0x02004374` | Pioche du second joueur sur la même console : traite le stylet et remplit la main +0x188 ; case 1 de gPirateDrawFuncs (0x021176d4). | sûr |
| `void CPirateCards_DrawAi(void)` | `0x02004390` | Pioche de l'adversaire géré par la console, case 0 de gPirateDrawFuncs (0x021176d4) : choisit entre la pioche et la défausse. | sûr |
| `void CPirateCards_CannonStageExplode(void)` | `0x020043a8` | Étape 1 du canon : quand l'explosion est finie, la détruit, retire (+0x2F5 + 1) x 5 points au score de l'autre joueur et revient à la phase de jeu. | sûr |
| `void CPirateCards_CannonStageFly(void)` | `0x0200443c` | Étape 0 du canon (table gPirateCannonStages (0x021176ac)) : fait avancer le boulet vers le score adverse. | sûr |
| `void CPirateCards_PlankStageSplash(void)` | `0x02004454` | Étape 4 de la planche : attend la fin de l'animation d'éclaboussure, détruit le sprite et remet l'état +0x2F0 à 1 (jouer). | sûr |
| `void CPirateCards_PlankStageFall(void)` | `0x020044bc` | Étape 3 de la planche (table gPiratePlankStages (0x021176e0)) : fait tomber le pirate jusqu'à l'eau. | sûr |
| `void CPirateCards_PlankStageWalk(void)` | `0x020044d4` | Étape 2 de la planche : après l'attente, quand le pirate atteint x = 0x8F, lui donne la vitesse de saut (2, -6) et la gravité 0.2. | sûr |
| `void CPirateCards_PlankStagePuff(void)` | `0x02004590` | Étape 1 de la planche (table gPiratePlankStages (0x021176e0)) : attend la fin du nuage qui change les cartes en pirate. | sûr |
| `void CPirateCards_PlankStageCards(void)` | `0x020045a8` | Étape 0 de la planche (table gPiratePlankStages (0x021176e0)) : fait monter puis glisser les cartes jouées vers la planche. | sûr |
| `void CPirateCards_StateDrawOne(void)` | `0x020045c0` | État 8 (+0x2F0, table gPirateStates (0x0211771c)) : anime une carte piochée jusqu'à la main. | sûr |
| `void CPirateCards_StateDeal(void)` | `0x020045d8` | État 7 (+0x2F0, table gPirateStates (0x0211771c)) : anime la distribution des cartes au début d'une manche. | sûr |
| `void CPirateCards_StateSwitchPlayers(void)` | `0x020045f0` | État 6 (+0x2F0, table gPirateStates (0x0211771c)) : passage du tour à l'autre joueur. | sûr |
| `void CPirateCards_StateTreasureCard(void)` | `0x02004608` | État 9, carte 0x12 : joue le son 0x10A, attend 10 images, ajoute 10 points au joueur actif et vide le coffre (+0x2E4 = 0). | sûr |
| `void CPirateCards_StateDrawTwo(void)` | `0x0200467c` | État 5 (+0x2F0, table gPirateStates (0x0211771c)), carte bouteille numéro 8 : pioche deux cartes bonus. | sûr |
| `void CPirateCards_StateFireCannon(void)` | `0x02004694` | État 4, carte canon 0x11 : déplace le boulet sur l'autre écran, décompte +0x2E8 et appelle l'étape +0x2EE de la table gPirateCannonStages (0x021176ac). | sûr |
| `void CPirateCards_StateWalkPlank(void)` | `0x0200474c` | État 3 (+0x2F0, table gPirateStates (0x0211771c)) : anime le pirate qui marche sur la planche. | sûr |
| `void CPirateCards_StateDiscard(void)` | `0x02004764` | État 2 : le joueur actif doit défausser une carte ; appelle la version locale, réseau ou adversaire (table gPirateDiscardFuncs (0x021176c8) indexée par +0x2F2). | sûr |
| `void CPirateCards_StatePlay(void)` | `0x02004824` | État 1 : le joueur actif joue ses cartes ; appelle la version locale, réseau ou adversaire (table gPiratePlayFuncs (0x021176bc) indexée par +0x2F2). | sûr |
| `void CPirateCards_StateDraw(void)` | `0x020048e4` | État 0 : le joueur actif pioche ; appelle la version locale, réseau ou adversaire (table gPirateDrawFuncs (0x021176d4) indexée par +0x2F2). | sûr |
| `void CPirateCards_ChooseAiDiscard(u8 *arg0)` | `0x0200498c` | Choisit la carte que l'adversaire défausse : une carte aussi présente dans la main du joueur, sinon une carte isolée, sinon au hasard, puis passe le tour. | sûr |
| `void CPirateCards_UpdateDiscard(Self *self, Ent *tbl)` | `0x02004c18` | Défausse au stylet dans la main arg1 : glisser une carte vers la défausse (x 0xD0-0xF8, y 5-0x35) termine le tour ; une main vide aussi. | sûr |
| `void CPirateCards_ChooseAiPlay(void *arg0)` | `0x020050d4` | Cherche une carte jouable dans la main de l'adversaire, sélectionne toutes celles du même pirate et les joue ; sinon passe à l'état 2 (défausser). | sûr |
| `void CPirateCards_UpdatePlay(Self *self, Item *tbl)` | `0x02005198` | Phase de jeu au stylet dans la main arg1 : sélection, déplacement groupé, dépôt dans la zone de jeu (x &lt;= 0x50, y &lt;= 0x36), échange ou défausse. | sûr |
| `void CPirateCards_UpdateWirelessDraw(u8 *arg0)` | `0x02005620` | Pioche en réseau : au toucher de la pioche (x 0x6C) ou de la défausse (x 0xD0), ajoute la carte et envoie la commande 1 avec l'origine (0 ou 1). | sûr |
| `void CPirateCards_ChooseAiDraw(void *arg0)` | `0x02005834` | L'adversaire prend la défausse si sa carte du dessus existe déjà dans sa main, sinon la pioche avec une part de hasard. | sûr |
| `void CPirateCards_UpdateDraw(u8 *arg0, u8 *arg1)` | `0x0200591c` | Pioche au stylet : un toucher sur la pioche ou la défausse met une carte dans la main arg1 et lance l'animation (état 8, 10 images). | sûr |
| `void CPirateCards_UpdatePlankFall(O *o)` | `0x02005b6c` | Quand le pirate atteint y = 0xBE, le remplace par une éclaboussure (son 0x125) et le fait tomber sur l'autre écran, puis passe à l'étape 4. | sûr |
| `void CPirateCards_UpdatePlankPuff(void *arg0)` | `0x02005e64` | À la fin du nuage, montre le pirate, joue sa voix selon son numéro +0x2EC (sons 0x119-0x11F, 0x22B, 0x123 pour les fantômes) et passe à l'étape 2. | sûr |
| `void CPirateCards_UpdatePlankCards(O *o)` | `0x02005fb4` | Fait tourner les cartes vers la droite en haut du trajet puis, à x = 0x7B, les remplace par un nuage et crée le sprite du pirate +0x2EC. | sûr |
| `void CPirateCards_PickCard(Self *self, u16 *px, u16 *py, u16 *qx, u16 *qy, Ent *tbl)` | `0x020062a8` | Lit la position du stylet dans arg1-arg4, cherche la carte de 0x28 x 0x30 pixels touchée dans arg5, la sélectionne et retient l'écart de saisie. | sûr |
| `void CPirateCards_RemovePirateCards(Self *o, u16 id)` | `0x02006444` | Retire du jeu toutes les cartes du pirate arg1 dans les mains, la pioche et la défausse ; ajoute 5 points au coffre (+0x2E4) par carte. | sûr |
| `void CPirateCards_UpdateCannonball(u8 *arg0)` | `0x0200676c` | Quand le boulet atteint le haut (y &lt;= 5), le place sur le score adverse et le remplace par une explosion avec le son 0x120. | sûr |
| `void CPirateCards_UpdateDrawTwo(Self *o)` | `0x020068f4` | Pioche deux cartes pour le joueur actif et anime leur trajet depuis la pioche pendant 10 images, puis revient à la phase de jeu. | sûr |
| `void CPirateCards_UpdateDeal(Self *o)` | `0x02006d70` | Anime la distribution : chaque carte vole de la pioche à sa place en 10 images (son 0x122) puis passe à l'état 0 (piocher). | sûr |
| `void CPirateCards_UpdateDrawOne(void *arg0)` | `0x020070b0` | Anime la carte piochée (dos depuis la pioche, face depuis la défausse) jusqu'à la case +0x2E0 en 10 images, puis passe à l'état 1. | sûr |
| `void CPirateCards_UpdateSwitchPlayers(void *arg0)` | `0x02007370` | Change le joueur actif (+0x2F1) et repart à l'état 0 ; en local, cache les mains et attend un toucher avant de montrer la bonne. | sûr |
| `void CPirateCards_StartCannon(O *o)` | `0x020074e4` | Crée le boulet sur l'autre écran et calcule sa vitesse vers le score du joueur visé, trajet en 12 images. | sûr |
| `void CPirateCards_UpdateWalkPlank(u8 *arg0)` | `0x020076a4` | Déplace les cartes +0x338 et le pirate +0x34C (vitesse, gravité), décompte +0x2E8 et appelle l'étape +0x2EE de la table gPiratePlankStages (0x021176e0). | sûr |
| `void CPirateCards_StartWalkPlank(O *o, s32 id, u32 n, u8 flag)` | `0x02007810` | Prépare la marche sur la planche : arg1 = carte, arg2 = nombre de cartes à montrer (max 5), arg3 = 1 pour une carte fantôme. | sûr |
| `s32 CPirateCards_SwapCards(Self *self, s32 x, s32 y, Item *tbl, s32 sel)` | `0x02007a50` | Échange dans la main arg3 la carte arg4 avec celle sous le point (arg1, arg2) ; envoie la commande 4 en réseau et renvoie 1 si échange. | sûr |
| `void CPirateCards_PlayCards(Self *o, Slot *tbl, u8 sel)` | `0x02007c64` | Joue la carte arg2 : 0-7 pirate (3 cartes ou plus, 10 points chacune), 8 bouteille, 9-0x10 fantôme (20 points si pirate déjà tombé), 0x11 canon, 0x12 trésor. | sûr |
| `void CPirateCards_DiscardCard(u8 *o, Slot *arr, s32 idx, s32 flag, u8 arg5)` | `0x020081f0` | Met la carte arg2 de la main arg1 sur la défausse, prévient le réseau (commande 3) et note le gagnant de la manche (+0x2EF) si la main est vide. | sûr |
| `void CPirateCards_SelectCard(void *o, s32 idx, s32 sel, Item *items)` | `0x02008458` | Sélectionne ou libère la carte arg1 de la main arg3 ; les cartes choisies montent de 8 pixels et celles d'un autre type sont libérées. | sûr |
| `u8 CPirateCards_FindPlayableCards(O *o, Item *items, s32 apply)` | `0x0200864c` | Renvoie 1 si la main arg1 contient un coup : carte spéciale, trois cartes identiques ou fantôme d'un pirate déjà tombé ; arg2 = 1 les sélectionne. | sûr |
| `void CPirateCards_UpdateStatusText(void *arg0)` | `0x02008804` | Affiche la consigne de l'état courant (table gPirateStatusTexts (0x021176f4), textes 0x689-0x691) ou « Other Player's Turn » (0x692). | sûr |
| `void CPirateCards_ResetHands(s32 arg0)` | `0x020088e8` | À chaque changement d'état, libère les 10 cartes des deux mains, les remet à leur place et met à jour la consigne. | sûr |
| `void CPirateCards_UpdateHandSprites(u8 *arg0)` | `0x020089a8` | Au changement de joueur, efface la main cachée et recrée la main à montrer, sur la même console ou en réseau. | sûr |
| `void CPirateCards_RefreshDiscardPile(void *arg0)` | `0x02008a58` | Recrée le sprite de la carte du dessus de la défausse (liste +0x58) en (0xD0, 5) et met l'état +0x2F0 à 1. | sûr |
| `void CPirateCards_SwitchHandSprites(void *arg0, Entry *a, Entry *b)` | `0x02008b64` | Détruit les sprites de la main arg1 et crée ceux des 10 cartes de la main arg2 à leur position. | sûr |
| `u8 CPirateCards_DrawCard(O *o, Src *src, Item *items, s32 mode, u8 flag)` | `0x02008ca0` | Prend une carte de la liste arg1 (arg4 = 1 début, 0 fin) pour la première case libre de arg2 ; arg3 = 1 face visible ; renvoie 0 si impossible. | sûr |
| `void CPirateCards_StartRound(O *o)` | `0x02008e9c` | Nouvelle manche : donne le coffre au gagnant, remet toutes les cartes dans la pioche, mélange, distribue et passe à l'état 7. | sûr |
| `void CPirateCards_ShuffleDeck(u8 *a)` | `0x02009240` | Mélange la pioche par 300 déplacements au hasard ; si le message 0x86A est actif, met 5 cartes du pirate 0 et 3 du pirate 1 en tête. | sûr |
| `void CPirateCards_BuildDeck(void *arg0)` | `0x02009474` | Crée le paquet de 56 cartes : 5 de chaque pirate 0-7, 4 bouteilles, 8 fantômes, 4 canons ; 2 cartes trésor en plus en réseau ou le 9 octobre. | sûr |
| `void CPirateCards_InitHands(u8 *arg0)` | `0x0200962c` | Fixe les positions des 10 cases de chaque main (+0xC0 et +0x188, 0x14 octets : carte, sprite, x, y, sélection) et les vide. | sûr |
| `void CPirateCards_InitGame(O *o)` | `0x02009874` | Prépare la partie : musique 0x28, paquet, mains, scores à 0, puis tous les sprites et textes (scores, noms, coffre, consigne, signal sans fil). | sûr |
| `void CPirateCards_DealHands(void *arg0)` | `0x0200a380` | Donne 8 cartes à chaque main ; la main de l'adversaire reste de dos et les cartes sont cachées pour l'animation. | sûr |
| `Self *CPirateCards_Ctor(Self *self, s32 arg1, s8 arg2, s32 arg3)` | `0x0200a724` | Construit le menu 16 : arg1 = 0 contre la console, 1 sans fil (arg2 = rôle, 1 hôte ou 2 client), 2 à deux sur la même console. | sûr, original |
| `s32 CArcadeController_GetParams(s32 arg0)` | `0x0202938c` | Renvoie l’adresse des paramètres (+0x18) du contrôleur des bornes d’arcade (type 0x31). | sûr, original |
| `void CArcadeController_OnActivate(u8 *arg0)` | `0x02029394` | Charge la palette de la borne et dessine une première image de démonstration du jeu +0x28 par la table gArcadeModes (0x0211e200). | sûr, original |
| `s32 CArcadeController_OnMessage(Self *o, s32 msg, Actor *who)` | `0x0202941c` | Message 0xA : le joueur vient jouer ; 0x33 : retire 1 simflouz, rapproche la caméra et lance le jeu ; 0x34 : quitte et rétablit la caméra. | sûr, original |
| `void CArcadeController_Update(u8 *arg0)` | `0x02029974` | Suit la position du son d’ambiance et appelle la mise à jour du jeu ; à l’arrêt, seuls les jeux 3, 5 et 6 continuent leur démonstration. | sûr, original |
| `void CArcadeController_SetParams(s32 arg0, s32 arg1)` | `0x02029a68` | Règle le contrôleur des bornes d’arcade (type 0x31) : copie le numéro du jeu de la borne (+0x10), indice dans la table gArcadeModes (0x0211e200) (12 octets par jeu). | sûr, original |
| `void *CArcadeController_Ctor(void *arg0, void *arg1)` | `0x02029a94` | Constructeur du contrôleur des bornes d’arcade (type 0x31) : jeu 0xA par défaut ; les jeux 2, 4 et 5 lancent un son d’ambiance (0x29, 0x22, 0x2E) gardé en +0x9C. | sûr, original |
| `void *CArcadeController_DeletingDtor(void *arg0)` | `0x02029bcc` | Destructeur avec suppression : ferme la démonstration des jeux 3, 5 et 6, arrête le son d’ambiance (+0x9C) et libère le contrôleur. | sûr, original |
| `void *CArcadeController_Dtor(void *arg0)` | `0x02029c64` | Destructeur : ferme la démonstration des jeux 3, 5 et 6, arrête le son d’ambiance (+0x9C), puis détruit le contrôleur de base. | sûr, original |
| `void *CArcadeControllerParams_Ctor(void *arg0)` | `0x02029cf4` | Constructeur des paramètres de CArcadeController : type 0x31 et numéro de jeu 0xA (+0x10), à remplacer par l’appelant. | sûr |
| `s32 CArtGalleryPaintingController_GetParams(s32 arg0)` | `0x02029d20` | Renvoie l’adresse des paramètres (+0x18) du contrôleur d’un tableau à peindre (type 0xF). | sûr, original |
| `void CArtGalleryPaintingController_UploadTexture(Obj *o)` | `0x02029d28` | Convertit la grille 48 x 32 (1 octet par pixel) en texture 4 bits, l’envoie au modèle et change la palette (fichier 0x178C) si besoin. | sûr |
| `s32 CArtGalleryPaintingController_StartPainting(Obj *o, Ent *e)` | `0x02029e10` | Fait peindre l’acteur arg1 : pinceau (objet 0x103), animation 0x31, menu 0xB (CArtGallery) sur l’autre écran et caméra placée devant le tableau. | sûr |
| `s32 CArtGalleryPaintingController_OnMessage(Obj *o, s32 msg, s32 arg)` | `0x0202a438` | Message 8 : efface le tableau et sa sauvegarde (gPaintings (0x0213e710)) ; message 0xA : l’acteur arg2 commence à peindre. | sûr, original |
| `void CArtGalleryPaintingController_Update(Obj *o)` | `0x0202a4f8` | Rafraîchit le tableau pendant la peinture ; à la fin, sauvegarde pixels et palette, rétablit la caméra et le menu 0xC, et recrée l’interaction. | sûr, original |
| `void CArtGalleryPaintingController_SetParams(s32 arg0, s32 arg1)` | `0x0202a6e4` | Règle le contrôleur d’un tableau à peindre (type 0xF) : copie le numéro du tableau (+0x10), indice dans la table gPaintings (0x0213e710) (0x302 octets par tableau). | sûr, original |
| `void *CArtGalleryPaintingController_DeletingDtor(void *arg0)` | `0x0202a710` | Destructeur avec suppression : libère la grille (+0x30), le tampon de texture (+0x34), puis le contrôleur lui-même. | sûr, original |
| `void *CArtGalleryPaintingController_Dtor(void *arg0)` | `0x0202a758` | Destructeur : libère la grille de pixels (+0x30) et le tampon de texture (+0x34), puis détruit le contrôleur de base. | sûr, original |
| `u8 *CArtGalleryPaintingController_Ctor(u8 *arg0, u8 *arg1)` | `0x0202a798` | Constructeur du contrôleur d’un tableau à peindre (type 0xF) : alloue la grille 48 x 32 (+0x30) et recharge la peinture sauvegardée si le tableau a déjà été peint. | sûr, original |
| `void *CArtGalleryPaintingControllerParams_Ctor(void *arg0)` | `0x0202a99c` | Constructeur des paramètres de CArtGalleryPaintingController : type 0xF et tableau numéro 0 (+0x10). | sûr |
| `M2C_UNK **CLotteryTicketController_Dtor(M2C_UNK **arg0)` | `0x0202cee4` | Destructeur complet du contrôleur du ticket à gratter : détruit ses paramètres (+0x18) et la base CController, sans libérer la mémoire. | sûr, original |
| `u8 **CLotteryTicketController_DeletingDtor(u8 **arg0)` | `0x0202cf14` | Destructeur du contrôleur du ticket à gratter avec suppression : détruit ses paramètres et la base CController, puis libère la mémoire. | sûr, original |
| `s32 CLotteryTicketController_GetParams(s32 arg0)` | `0x0202cf4c` | Renvoie l'adresse des paramètres du contrôleur du ticket à gratter, rangés en +0x18. | sûr, original |
| `s32 CLotteryTicketController_OnMessage(Obj *o, s32 msg, s32 arg)` | `0x0202cf54` | 10 : prévient le Sim (0x54) ; 0x2F : retire 1 simflouz et ouvre le jeu à gratter (menu 17) ; 0x31 : résultat, gain de 1 à 20 si arg vaut 1. | sûr, original |
| `void CLotteryTicketController_Update(void)` | `0x0202d1f0` | Mise à jour vide : le contrôleur du ticket à gratter n'agit que sur réception de messages ou à l'activation. | sûr, original |
| `void CLotteryTicketController_SetParams(s32 arg0)` | `0x0202d1f4` | Copie dans le contrôleur du ticket à gratter (+0x18) les paramètres communs : animation, donnée, rappel de fin et type. | sûr, original |
| `void *CLotteryTicketController_Ctor(void *arg0, void *arg1)` | `0x0202d204` | Constructeur du contrôleur du ticket à gratter : type 68 (0x44), puis copie des paramètres reçus par SetParams. | sûr |
| `s32 CLotteryTicketControllerParams_Ctor(s32 arg0)` | `0x0202d264` | Prépare les paramètres du contrôleur du ticket à gratter : type 68 (0x44), aucun champ propre. | sûr |
| `M2C_UNK **CMusicKeyboardController_Dtor(M2C_UNK **arg0)` | `0x0202e0c0` | Destructeur complet du contrôleur du clavier musical : détruit ses paramètres (+0x18) et la base CController, sans libérer la mémoire. | sûr, original |
| `u8 **CMusicKeyboardController_DeletingDtor(u8 **arg0)` | `0x0202e0f0` | Destructeur du contrôleur du clavier musical avec suppression : détruit ses paramètres et la base CController, puis libère la mémoire. | sûr, original |
| `s32 CMusicKeyboardController_GetParams(s32 arg0)` | `0x0202e128` | Renvoie l'adresse des paramètres du contrôleur du clavier musical, rangés en +0x18. | sûr, original |
| `s32 CMusicKeyboardController_OnMessage(u8 *arg0, s32 arg1, u8 *arg2)` | `0x0202e130` | 10 et 11 : installe le Sim et ouvre le jeu musical (menu 18, mode 0 ou 1) ; 0x3D relance la musique et affiche une fois le texte 0x6E2 (drapeau 0x52). | sûr, original |
| `void CMusicKeyboardController_Update(void)` | `0x0202e2e0` | Mise à jour vide : le contrôleur du clavier musical n'agit que sur réception de messages ou à l'activation. | sûr, original |
| `void CMusicKeyboardController_SetParams(s32 arg0)` | `0x0202e2e4` | Copie dans le contrôleur du clavier musical (+0x18) les paramètres communs : animation, donnée, rappel de fin et type. | sûr, original |
| `void *CMusicKeyboardController_Ctor(void *arg0, void *arg1)` | `0x0202e2f4` | Constructeur du contrôleur du clavier musical : type 22 (0x16), puis copie des paramètres reçus par SetParams. | sûr |
| `s32 CMusicKeyboardControllerParams_Ctor(s32 arg0)` | `0x0202e354` | Prépare les paramètres du contrôleur du clavier musical : type 22 (0x16), aucun champ propre. | sûr |
| `M2C_UNK **CSlotMachineController_Dtor(M2C_UNK **arg0)` | `0x0202f644` | Destructeur complet du contrôleur de la machine à sous : détruit ses paramètres (+0x18) et la base CController, sans libérer la mémoire. | sûr, original |
| `u8 **CSlotMachineController_DeletingDtor(u8 **arg0)` | `0x0202f674` | Destructeur du contrôleur de la machine à sous avec suppression : détruit ses paramètres et la base CController, puis libère la mémoire. | sûr, original |
| `s32 CSlotMachineController_GetParams(s32 arg0)` | `0x0202f6ac` | Renvoie l'adresse des paramètres du contrôleur de la machine à sous, rangés en +0x18. | sûr, original |
| `s32 CSlotMachineController_OnMessage(u8 *arg0, s32 arg1, u8 *arg2)` | `0x0202f6b4` | 10 : le Sim joue ; 0x2F : retire 1 simflouz ; 0x30 : anime les rouleaux ; 0x31 : si le tirage vaut 0, gain de 1 à 20, doublé par l'événement 0x866. | sûr, original |
| `void CSlotMachineController_Update(void)` | `0x0202fc28` | Mise à jour vide : le contrôleur de la machine à sous n'agit que sur réception de messages ou à l'activation. | sûr, original |
| `void CSlotMachineController_SetParams(s32 arg0)` | `0x0202fc2c` | Copie dans le contrôleur de la machine à sous (+0x18) les paramètres communs : animation, donnée, rappel de fin et type. | sûr, original |
| `void *CSlotMachineController_Ctor(void *arg0, void *arg1)` | `0x0202fc3c` | Constructeur du contrôleur de la machine à sous : type 44 (0x2C), puis copie des paramètres reçus par SetParams. | sûr |
| `s32 CSlotMachineControllerParams_Ctor(s32 arg0)` | `0x0202fc9c` | Prépare les paramètres du contrôleur de la machine à sous : type 44 (0x2C), aucun champ propre. | sûr |
| `s32 CCrimeController_GetParams(s32 arg0)` | `0x02034f88` | Renvoie l'adresse des paramètres du contrôleur du mini-jeu anti-malfrats, rangés en +0x18. | sûr, original |
| `void CCrimeController_UpdateCaptureButton(u8 *arg0)` | `0x02034f90` | Allume le bouton de capture (menu +6) si un malfrat assommé (état 0x48) et dont l'état 0x49 est nul se trouve à moins de 10 unités. | sûr |
| `void CCrimeController_UpdateThrowButton(u8 *arg0)` | `0x02035138` | Allume le bouton du Rat-A-Rang (menu +5) si un malfrat effrayé (0x47) mais pas encore assommé (0x48) est à moins de 50 unités. | sûr |
| `void CCrimeController_UpdateScareButton(u8 *arg0)` | `0x02035314` | Allume le bouton pour effrayer (menu +4) si un malfrat pas encore effrayé (état 0x47 nul) et dont l'état 0x49 est nul est à moins de 30 unités. | sûr |
| `void CCrimeController_UpdateAim(Self *self)` | `0x020354c4` | Tourne le joueur selon le glissement du stylet et verrouille jusqu'à 4 malfrats effrayés dans l'axe, à moins de 50 unités, avec icône et délai de 60 images. | sûr |
| `void CCrimeController_ScareGoons(u8 *arg0)` | `0x02035938` | Fait crier le joueur (animation 0x9C, voix 0x13) et envoie le message 0x44 à tous les malfrats situés à moins de 30 unités. | sûr |
| `void CCrimeController_UpdateActive(Self *self)` | `0x02035a98` | Coeur du mini-jeu anti-malfrats : déplacement, visée et lancer du Rat-A-Rang (objet 0x10E) vers 4 cibles au plus, cri, capture à moins de 10 unités et boutons du menu. | sûr |
| `s32 CCrimeController_OnMessage(void *arg0, s32 arg1, u8 *arg2)` | `0x02036330` | Message 0x13 : copie l'octet *arg2 dans +0x2D, qui suspend le contrôle du joueur pendant le mini-jeu. | sûr, original |
| `void CCrimeController_Update(void *arg0)` | `0x02036350` | Fait tourner le mini-jeu si les commandes sont libres (+0x2D = 0), sinon annule la vitesse verticale du joueur. | sûr, original |
| `void CCrimeController_SetParams(s32 arg0, s32 arg1)` | `0x02036390` | Copie les paramètres communs et garde en +0x28 le menu CCrimeMGMenu qui échange les boutons avec le contrôleur. | sûr, original |
| `u8 **CCrimeController_DeletingDtor(u8 **arg0)` | `0x020363bc` | Destructeur du contrôleur du mini-jeu anti-malfrats avec suppression : détruit ses paramètres et la base CController, puis libère la mémoire. | sûr, original |
| `M2C_UNK **CCrimeController_Dtor(M2C_UNK **arg0)` | `0x020363f4` | Destructeur complet du contrôleur du mini-jeu anti-malfrats : détruit ses paramètres (+0x18) et la base CController, sans libérer la mémoire. | sûr, original |
| `u8 *CCrimeController_Ctor(u8 *obj, u8 *params)` | `0x02036424` | Constructeur du contrôleur 50 : commandes libres (+0x2D), aucune visée (+0x2E), déplacement relatif à la caméra (+0x2F), 4 cibles vides dès +0x34. | sûr |
| `void *CCrimeControllerParams_Ctor(void *arg0)` | `0x020364c0` | Prépare les paramètres du contrôleur 50 (mini-jeu anti-malfrats) ; le menu associé (+0x10) est mis à 0. | sûr |
| `s32 CWatergunController_GetParams(s32 arg0)` | `0x020379e0` | Renvoie l'adresse des paramètres du contrôleur du pistolet à eau, rangés en +0x18. | sûr, original |
| `void CWatergunController_UpdateShooting(Self *o)` | `0x020379e8` | Mode pistolet à eau : déplacement, visée de la cible, jet d'eau, puis baisse de l'eau State+0x18 (0x199 par image) et de la pression +0x1C (0x800). | sûr |
| `void CWatergunController_OnActivate(void *arg0)` | `0x02037e78` | À l'activation, met le joueur dans la pose d'attente avec pistolet à eau (animation 0x44 en boucle). | sûr, original |
| `s32 CWatergunController_ToggleLockOn(Obj *o, s32 arg1)` | `0x02037ea8` | Verrouille l'acteur visible le plus proche (30 unités) et passe la caméra en état 5, ou le libère et rend l'état +0x2C ; arg1 non nul force la libération. | sûr |
| `u32 CWatergunController_OnMessage(u8 *arg0, s32 arg1, u8 *arg2)` | `0x0203801c` | 0x13 : bloque les commandes ; 0x15 : verrouille ou libère une cible ; 0x16 : remplit le pistolet (animation 0x43) ; 7 et 1 : mode de déplacement ; 0x1C : menu associé. | sûr, original |
| `void CWatergunController_Update(void *arg0)` | `0x02038198` | Fait tourner le mode pistolet à eau si +0x30 vaut 0, sinon annule la vitesse verticale du joueur. | sûr, original |
| `void CWatergunController_SetParams(s32 arg0)` | `0x020381d8` | Copie dans le contrôleur du pistolet à eau (+0x18) les paramètres communs : animation, donnée, rappel de fin et type. | sûr, original |
| `void *CWatergunController_DeletingDtor(void *arg0)` | `0x020381e8` | Destructeur avec suppression : rend l'état de caméra, coupe le jet de particules, supprime le pistolet tenu (acteur +0x1C) et libère la mémoire. | sûr, original |
| `void *CWatergunController_Dtor(u8 *arg0)` | `0x020382bc` | Destructeur complet : rend l'état de caméra (+0x2C), coupe le jet de particules et supprime le pistolet tenu par le joueur. | sûr, original |
| `void *CWatergunController_Ctor(void *arg0, void *arg1)` | `0x02038388` | Constructeur du contrôleur 17 : met en main le pistolet à eau (objet 0xFA), mémorise l'état de caméra en +0x2C et y relie l'émetteur de particules 3. | sûr |
| `s32 CWatergunControllerParams_Ctor(s32 arg0)` | `0x02038484` | Prépare les paramètres du contrôleur 17 (pistolet à eau) : aucun champ propre, seulement le type 0x11. | sûr |
| `s32 CMetalDetectorController_GetParams(s32 arg0)` | `0x0203993c` | Renvoie l'adresse des paramètres du contrôleur du détecteur de métaux, rangés en +0x18. | sûr, original |
| `void CMetalDetectorController_OnActivate(void *arg0)` | `0x02039944` | À l'activation, joue l'animation 0x48 où le joueur sort le détecteur de métaux. | sûr, original |
| `s32 CMetalDetectorController_OnMessage(void *arg0, s32 arg1, u8 *arg2)` | `0x02039970` | 0x13 : bloque les commandes (+0x34) ; 1 : fixe le mode de déplacement (+0x35) ; 7 : inverse ce mode. | sûr, original |
| `void CMetalDetectorController_Update(void *arg0)` | `0x020399f8` | Déplace le joueur sans course et joue la marche 0x46 (à l'envers avec Bas) ou l'attente 0x47 du détecteur de métaux ; immobile si +0x34. | sûr, original |
| `void CMetalDetectorController_SetParams(s32 arg0)` | `0x02039ad8` | Copie dans le contrôleur du détecteur de métaux (+0x18) les paramètres communs : animation, donnée, rappel de fin et type. | sûr, original |
| `void *CMetalDetectorController_DeletingDtor(void *arg0)` | `0x02039ae8` | Destructeur avec suppression : fait ranger le détecteur au joueur (animation 0x4C), vide sa main, puis libère la mémoire. | sûr, original |
| `void *CMetalDetectorController_Dtor(void *arg0)` | `0x02039bc8` | Destructeur complet : fait ranger le détecteur au joueur (animation 0x4C) et vide sa main, sans libérer la mémoire du contrôleur. | sûr, original |
| `void *CMetalDetectorController_Ctor(void *arg0, void *arg1)` | `0x02039ca0` | Constructeur du contrôleur 18 : met en main le détecteur de métaux (objet 0xFE, acteur +0x1C) et mémorise l'état de caméra en +0x30. | sûr |
| `s32 CMetalDetectorControllerParams_Ctor(s32 arg0)` | `0x02039d84` | Prépare les paramètres du contrôleur 18 (détecteur de métaux), utilisé par l'outil CToolDetector : aucun champ propre. | sûr |
| `s32 CVacuumController_GetParams(s32 arg0)` | `0x02039da8` | Renvoie l'adresse des paramètres du contrôleur de l'aspirateur, rangés en +0x18. | sûr, original |
| `void CVacuumController_UpdateSuction(Self *self)` | `0x02039db0` | Déplace le joueur et aspire la poussière (objet 0x100) ou le fantôme (PNJ 0x37) à moins de 3 unités du tuyau ; aspirer le fantôme clôt l'événement 0x863. | sûr |
| `void CVacuumController_OnActivate(void)` | `0x0203a2b8` | Fonction vide : le contrôleur de l'aspirateur ne fait rien de particulier à son activation. | sûr, original |
| `s32 CVacuumController_OnMessage(void *arg0, s32 arg1, u8 *arg2)` | `0x0203a2bc` | 0x13 : bloque les commandes ; 1 et 7 : fixe ou inverse le mode de déplacement ; 0x1D : relie l'indicateur du menu (+0x30) ; 0x12 : range l'aspirateur. | sûr, original |
| `void CVacuumController_Update(void *arg0)` | `0x0203a3a4` | Fait tourner l'aspirateur si les commandes sont libres (+0x2C = 0), sinon annule la vitesse verticale du joueur. | sûr, original |
| `void CVacuumController_SetParams(s32 arg0)` | `0x0203a3e4` | Copie dans le contrôleur de l'aspirateur (+0x18) les paramètres communs : animation, donnée, rappel de fin et type. | sûr, original |
| `void *CVacuumController_DeletingDtor(u8 *arg0)` | `0x0203a3f4` | Destructeur avec suppression : fait ranger l'aspirateur au joueur (animation 0x4C, son 0x115), vide sa main, puis libère la mémoire. | sûr, original |
| `void *CVacuumController_Dtor(void *arg0)` | `0x0203a4e0` | Destructeur complet : fait ranger l'aspirateur au joueur (animation 0x4C, son 0x115) sans libérer la mémoire du contrôleur. | sûr, original |
| `void *CVacuumController_Ctor(void *arg0, void *arg1)` | `0x0203a5c4` | Constructeur du contrôleur 19 : met en main l'aspirateur (objet 0xFF, acteur +0x1C) et joue l'animation de sortie 0x4B. | sûr |
| `s32 CVacuumControllerParams_Ctor(s32 arg0)` | `0x0203a6b0` | Prépare les paramètres du contrôleur 19 (aspirateur), utilisé par l'outil CToolVacuum : aucun champ propre. | sûr |
| `void CArtGallery_CanvasCtor(void *arg0, s32 arg1)` | `0x02047ba8` | Prépare une grille de 32 x 48 octets à 1 et mémorise arg1 en +0x600, probablement une toile de la galerie d'art. | probable |
| `void GuestEvent_StackedDeckFlirty(void)` | `0x0205fd8c` | Appel d'un client amoureux (texte 0x8E7) : lance le jeu de cartes truqué du casino ; ne fait qu'appeler GuestEvent_StartStackedDeck. | sûr |
| `void GuestEvent_DoublePrizesFlirty(void)` | `0x0205fdbc` | Appel d'un client amoureux (texte 0x8E3) : double les gains du casino ; ne fait qu'appeler GuestEvent_StartDoublePrizes. | sûr |
| `void GuestEvent_DancePartyFlirty(void)` | `0x0205fdc8` | Appel d'un client amoureux (texte 0x8E2) : lance la fête du Sax Lounge ; ne fait qu'appeler GuestEvent_StartDanceParty. | sûr |
| `void GuestEvent_StackedDeckLoopy(void)` | `0x0205ff08` | Appel d'un client dérangé (texte 0x8C5) : lance le jeu de cartes truqué du casino ; ne fait qu'appeler GuestEvent_StartStackedDeck. | sûr |
| `void GuestEvent_DoublePrizesLoopy(void)` | `0x0205ff38` | Appel d'un client dérangé (texte 0x8C1) : double les gains du casino ; ne fait qu'appeler GuestEvent_StartDoublePrizes. | sûr |
| `void GuestEvent_DancePartyLoopy(void)` | `0x0205ff44` | Appel d'un client dérangé (texte 0x8C0) : lance la fête du Sax Lounge ; ne fait qu'appeler GuestEvent_StartDanceParty. | sûr |
| `void GuestEvent_StackedDeckAngry(void)` | `0x02060084` | Appel d'un client en colère (texte 0x8A7) : lance le jeu de cartes truqué du casino ; ne fait qu'appeler GuestEvent_StartStackedDeck. | sûr |
| `void GuestEvent_DoublePrizesAngry(void)` | `0x020600b4` | Appel d'un client en colère (texte 0x8A3) : double les gains du casino ; ne fait qu'appeler GuestEvent_StartDoublePrizes. | sûr |
| `void GuestEvent_DancePartyAngry(void)` | `0x020600c0` | Appel d'un client en colère (texte 0x8A2) : lance la fête du Sax Lounge ; ne fait qu'appeler GuestEvent_StartDanceParty. | sûr |
| `void GuestEvent_StackedDeckSad(void)` | `0x02060200` | Appel d'un client triste (texte 0x889) : lance le jeu de cartes truqué du casino ; ne fait qu'appeler GuestEvent_StartStackedDeck. | sûr |
| `void GuestEvent_DoublePrizesSad(void)` | `0x02060230` | Appel d'un client triste (texte 0x885) : double les gains du casino ; ne fait qu'appeler GuestEvent_StartDoublePrizes. | sûr |
| `void GuestEvent_DancePartySad(void)` | `0x0206023c` | Appel d'un client triste (texte 0x884) : lance la fête du Sax Lounge ; ne fait qu'appeler GuestEvent_StartDanceParty. | sûr |
| `void GuestEvent_StartStackedDeck(void)` | `0x02061288` | Événement « les cartes du casino sont truquées » : ajoute l'effet 0x86A pendant une heure dans la liste des missions, sans objectif affiché ; probablement favorable au joueur. | sûr |
| `void GuestEvent_StartDoublePrizes(void)` | `0x020615b0` | Événement « les gains du casino sont doublés » : ajoute l'effet 0x866 pendant une heure dans la liste des missions, sans objectif affiché. | sûr |
| `void GuestEvent_StartDanceParty(void)` | `0x02061680` | Événement « venez mixer de la musique » : ajoute l'effet 0x865 pendant une heure dans la salle 0x1A (Sax Lounge). | sûr |
| `void State_AdvanceRobotBossFight(Game *g)` | `0x02065560` | Compte une défaite du boss 0x28 (State+0x47A8) : les deux premières font apparaître les 4 robots 0x24 à 0x27, la troisième met le drapeau 0x2F et lance la vidéo puis le générique. | probable |
| `void CToolVacuum_Use(void)` | `0x02065e0c` | Utilise l'aspirateur : vérifie l'espace libre 5 unités devant le joueur, puis ouvre le menu 0x24 et le contrôleur 0x13 ; sinon son de refus 0x160. | sûr, original |
| `s32 CToolVacuum_CanUse(void)` | `0x02066258` | Renvoie toujours 1 : l'aspirateur peut être choisi dans toutes les salles. | sûr, original |
| `void CToolWatergun_Use(void)` | `0x02066260` | Utilise le pistolet à eau : bascule sur l'autre écran et lance le mode pistolet à eau du monde. | sûr, original |
| `s32 CToolWatergun_CanUse(void)` | `0x020662b8` | Renvoie toujours 1 : le pistolet à eau peut être choisi dans toutes les salles. | sûr, original |
| `void CToolDetector_Use(void)` | `0x020662c0` | Utilise le détecteur de métaux : vérifie l'espace libre devant le joueur, puis ouvre le menu 4 et le contrôleur 0x12 ; ne fait rien si la place manque. | sûr, original |
| `s32 CToolDetector_CanUse(void)` | `0x020666d8` | Renvoie 1 seulement dans le désert (salle 9) et s'il reste de l'énergie au détecteur (State+0x41DC positif). | sûr, original |
| `M2C_UNK **CInteractableAlienAutopsy_Dtor(M2C_UNK **arg0)` | `0x0208d848` | Destructeur complet de l'interaction pour la table d'autopsie (CInteractableAlienAutopsy) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableAlienAutopsy_DeletingDtor(M2C_UNK **arg0)` | `0x0208d86c` | Destructeur de l'interaction pour la table d'autopsie (CInteractableAlienAutopsy) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableAlienAutopsy_DoAction(u8 *arg0, s32 arg1)` | `0x0208d898` | Table d'autopsie : l'action 0x28 consomme un « Mummified alien » (0x131) des poches et lance l'animation puis le menu 21 CAlienAutopsy ; l'action 0x5D affiche les règles (texte 0xBC). | sûr, original |
| `void CInteractableAlienAutopsy_GetDefinition(u8 *arg0)` | `0x0208dcdc` | Compte les aliens momifiés (objet 0x131) dans les 6 poches, met ce nombre dans le paramètre @3 du nom, puis renvoie l'entrée ObjectDef. | sûr, original |
| `void *CInteractableAlienAutopsy_Ctor(void *arg0, void *arg1)` | `0x0208dd34` | Crée la table d'autopsie : action jouer (0x28) seulement si un alien momifié (0x131) est en poche, puis « How to Play » (0x5D). | sûr, original |
| `M2C_UNK **CInteractableFreezerMeat_Dtor(M2C_UNK **arg0)` | `0x0209232c` | Destructeur complet de l'interaction pour la viande du congélateur (CInteractableFreezerMeat) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableFreezerMeat_DeletingDtor(M2C_UNK **arg0)` | `0x02092350` | Destructeur de l'interaction pour la viande du congélateur (CInteractableFreezerMeat) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableFreezerMeat_DoAction(Handler *h, s32 idx)` | `0x0209237c` | Viande du congélateur : 0x1B « Punch » place le joueur devant et le met en position de frappe ; 0x0C arrête et remet les actions. | sûr, original |
| `void CInteractableFreezerMeat_Ctor(u8 *arg0, s32 arg1)` | `0x020926b4` | Crée la viande du congélateur (objet 0x23) avec l'action « Punch » (0x1B). | sûr, original |
| `M2C_UNK **CInteractableLottery_Dtor(M2C_UNK **arg0)` | `0x02093910` | Destructeur complet de l'interaction pour la machine de loterie (CInteractableLottery) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableLottery_DeletingDtor(M2C_UNK **arg0)` | `0x02093934` | Destructeur de l'interaction pour la machine de loterie (CInteractableLottery) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableLottery_DoAction(u8 *arg0, s32 arg1)` | `0x02093960` | Achète un ticket à 1, 5 ou 10 $ (0x54 à 0x56, prix gLotteryPrices (0x02124784)) puis ouvre le menu 0x11 CScratchPlayMenu avec la valeur 10, 50 ou 100 de gLotteryPrizes (0x02124778). | sûr, original |
| `void CInteractableLottery_Ctor(void *arg0, s32 arg1)` | `0x02093afc` | Crée la machine de loterie (objet 0xF5) avec les tickets à 1, 5 et 10 $ (actions 0x54 à 0x56). | sûr, original |
| `M2C_UNK **CInteractableMoogooMonkey_Dtor(M2C_UNK **arg0)` | `0x02094c38` | Destructeur complet de l'interaction pour les cartes Moogoo Monkey (CInteractableMoogooMonkey) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableMoogooMonkey_DeletingDtor(M2C_UNK **arg0)` | `0x02094c5c` | Destructeur de l'interaction pour les cartes Moogoo Monkey (CInteractableMoogooMonkey) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableMoogooMonkey_DoAction(void *arg0)` | `0x02094c88` | Tourne le joueur vers la table puis ouvre le menu 0x17 CMooGooIntro, l'introduction du jeu de cartes Moogoo Monkey. | sûr, original |
| `void CInteractableMoogooMonkey_Ctor(void *arg0, void *arg1)` | `0x02094ce0` | Crée les cartes Moogoo Monkey (objet 0x1E) avec l'action « Play Moogoo » (0x63). | sûr, original |
| `M2C_UNK **CInteractablePirateGame_Dtor(M2C_UNK **arg0)` | `0x0209666c` | Destructeur complet de l'interaction pour les cartes Keelhaulin' (CInteractablePirateGame) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractablePirateGame_DeletingDtor(M2C_UNK **arg0)` | `0x02096690` | Destructeur de l'interaction pour les cartes Keelhaulin' (CInteractablePirateGame) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractablePirateGame_DoAction(u8 *arg0, s32 arg1)` | `0x020966bc` | Cartes Keelhaulin' : 0x62 ouvre le menu 0x10 CPirateCards en mode 0, « Hotseat » (0x49) en mode 2, 0x5D affiche les règles (texte 0xBB). | sûr, original |
| `void CInteractablePirateGame_Ctor(u8 *arg0, u32 arg1)` | `0x02096820` | Crée les cartes Keelhaulin' (objet 0x1D) avec jouer (0x62), « Hotseat » à deux sur une console (0x49) et règles (0x5D). | sûr, original |
| `void *CInteractableSlotMachine_DeletingDtor(void *arg0)` | `0x0209939c` | Destructeur de l'interaction pour la machine à sous (CInteractableSlotMachine) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `void *CInteractableSlotMachine_Dtor(void *arg0)` | `0x020993ec` | Destructeur complet de l'interaction pour la machine à sous (CInteractableSlotMachine) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `s32 CInteractableSlotMachine_DoAction(void *arg0, s32 arg1)` | `0x02099434` | Machine à sous : 0x18 « Insert Coin » demande au moins 1 $ et une machine libre, joue le son 0xFC et envoie le message 0xA. | sûr, original |
| `void *CInteractableSlotMachine_Ctor(void *arg0, s32 arg1, s32 arg2)` | `0x02099524` | Crée la machine à sous (objet 0xB5) avec l'action « Insert Coin ($1) » (0x18). | sûr, original |
| `void ArcadeArmada_DrawSprite8(s32 x, s32 y, u8 *bits, s32 val)` | `0x0209ba2c` | Dessine un motif 1 bit de 8x5 (arg2, 5 octets) en (arg0, arg1) dans l'écran 128x128 à 2 bits de la borne « Space Armada », avec la couleur arg3. | sûr |
| `void ArcadeArmada_DrawSprite16(s32 arg0, s32 arg1, u16 *arg2, s32 arg3)` | `0x0209bac8` | Dessine un motif 1 bit de 16x8 (arg2, 8 valeurs u16) en (arg0, arg1) dans l'écran 128x128 à 2 bits de la borne, avec la couleur arg3. | sûr |
| `void ArcadeArmada_UpdateEnemyShots(void)` | `0x0209bb64` | Déplace les 16 tirs ennemis (+0x74, vitesses gArmadaEnemyShotSpeeds (0x02124800)) ; un contact avec le joueur (x +0xC0, y 0x70) met l'indicateur touché +0xC1 et joue le son 0x1F. | sûr |
| `void ArcadeArmada_UpdateInvaders(void)` | `0x0209bd04` | Déplace les 28 envahisseurs (4 rangées de 7) et la soucoupe bonus : ils accélèrent quand leur nombre (+0xC3) baisse, descendent de 12 pixels au bord et tirent au hasard ; y 0x60 atteint = partie perdue. | sûr |
| `void ArcadeArmada_UpdatePlayerShot(void)` | `0x0209c18c` | Borne Space Armada : monte le tir du joueur de 6 pixels par image et teste les 29 cibles ; ajoute les points (table data_02124808) ou un bonus au hasard pour la soucoupe. | sûr |
| `void ArcadeArmada_StartWave(void)` | `0x0209c3f4` | Borne Space Armada : place une vague de 28 envahisseurs (4 rangées de 7), remet le compteur d'ennemis +0xC3 et choisit au hasard l'animation de chaque type. | sûr |
| `void ArcadeArmada_Leave(void)` | `0x0209c518` | Quitte Space Armada (mode 0 de la table gArcadeModes (0x0211e200)) : libère l'état gArcadeArmada (0x0213e598) et l'image gArcadeArmadaImage (0x0213e59c). | sûr |
| `void ArcadeArmada_Update(void)` | `0x0209c564` | Une image de Space Armada : croix pour bouger, bouton B pour tirer, score plafonné à 100000, record gardé en State+0x467C, puis dessin et envoi dans la texture 1 de la borne. | sûr |
| `void ArcadeArmada_Enter(s32 arg0)` | `0x0209cae8` | Démarre Space Armada sur la borne arg0 : alloue l'état de 0xDC octets et l'image de 0x1000 octets (128x128, 2 bits), charge la palette et lance la première vague. | sûr |
| `void ArcadeCross_DrawSprite(s32 arg0, s32 arg1, u16 *arg2, s32 arg3)` | `0x0209e714` | Dessine un motif 1 bit de 16x8 (arg2) en (arg0, arg1) avec la couleur arg3 (0 à 3) dans l'image 128x128 de la borne de mode 9. | sûr |
| `void ArcadeCross_Leave(void)` | `0x0209e7b0` | Quitte le mode 9 des bornes d'arcade, qui n'affiche que deux croix : libère son état et son image. | sûr |
| `void ArcadeCross_Update(void)` | `0x0209e7fc` | Mode 9 des bornes d'arcade, sans jeu : efface l'écran, dessine le motif fixe de deux croix data_02124b14 et l'envoie dans la texture 1. | sûr |
| `void ArcadeCross_Enter(s32 arg0)` | `0x0209e870` | Démarre le mode 9 des bornes d'arcade, sans jeu, sur la borne arg0 ; la borne générique (objet 0xA4) tire son mode au hasard. | sûr |
| `void ArcadeBustinOut_DrawDigit(s32 x, s32 y, u8 *bits, s32 val)` | `0x0209e910` | Dessine un petit chiffre 1 bit de 8x5 (arg2) en (arg0, arg1) avec la couleur arg3 dans l'image de Bustin' Out. | sûr |
| `void ArcadeBustinOut_DrawSprite(s32 arg0, s32 arg1, u16 *arg2, s32 arg3)` | `0x0209e9ac` | Dessine un motif 1 bit de 16x8 (brique, raquette ou balle) en (arg0, arg1) avec la couleur arg3 dans l'image de Bustin' Out. | sûr |
| `void ArcadeBustinOut_UpdateBall(void)` | `0x0209ea48` | Bustin' Out : déplace la balle, la fait rebondir sur murs, raquette et 32 briques ; une brique vaut 1 point, une balle perdue est recollée à la raquette. | sûr |
| `void ArcadeBustinOut_UpdatePaddle(void)` | `0x0209ed6c` | Bustin' Out : gauche/droite accélèrent la raquette (vitesse 12 au plus), B lance la balle ; en démonstration (+0x98) la raquette va seule vers la position +0x8C. | sûr |
| `void ArcadeBustinOut_DrawBricks(void)` | `0x0209efcc` | Bustin' Out : dessine les briques restantes ; s'il n'en reste aucune, remet la balle, charge un nouveau mur et donne 25 points. | sûr |
| `void ArcadeBustinOut_LoadWall(void)` | `0x0209f0e8` | Bustin' Out : remplit la grille de 8x4 briques avec l'un des 6 murs de la table gBustinOutWalls (0x02124b90), tiré au hasard ; la valeur d'une case est sa couleur. | sûr |
| `void ArcadeBustinOut_Leave(void)` | `0x0209f1b8` | Quitte Bustin' Out (mode 3 des bornes d'arcade) : libère l'état gArcadeBustinOut (0x0213e6d0) et l'image gArcadeBustinOutImage (0x0213e6cc). | sûr |
| `void ArcadeBustinOut_Update(void)` | `0x0209f204` | Une image de Bustin' Out : raquette, balle, briques, score et record (State+0x4688, non modifié en démonstration), puis envoi dans la texture de la borne. | sûr |
| `void ArcadeBustinOut_Enter(s32 arg0, s8 arg1)` | `0x0209f3e4` | Démarre le casse-briques Bustin' Out sur la borne arg0 ; arg1 non nul = démonstration jouée par la machine. Lit le record en State+0x4688. | sûr |
| `void CCrimeMGMenu_Dtor(M2C_UNK **arg0)` | `0x0209f508` | Destructeur de l'écran tactile du mini-jeu de combat contre le crime ; ne remet que les tables virtuelles. | sûr, original |
| `M2C_UNK **CCrimeMGMenu_DeletingDtor(M2C_UNK **arg0)` | `0x0209f524` | Destructeur de l'écran tactile du mini-jeu de combat contre le crime, puis libération de sa mémoire. | sûr, original |
| `void CCrimeMGMenu_Stop(void)` | `0x0209f554` | Ferme l'écran du mini-jeu contre le crime : vide les plans, détruit les sprites et retire au héros son contrôleur de type 0x32. | sûr, original |
| `void CCrimeMGMenu_SetButtonAnim(u8 *arg0, s32 arg1, u32 arg2)` | `0x0209f5f0` | Lance une animation de bouton : arg1 = 0 effrayer (haut) ou 1 maîtriser (bas) ; arg2 = 0 éteint, 1 allumage, 2 allumé, 3 réussite, 4 échec. | sûr |
| `void CCrimeMGMenu_DrawArrestButton(void *arg0)` | `0x0209f700` | Affiche l'image suivante du bouton du bas, qui maîtrise le voyou, en alternant deux tampons du plan 1, puis enchaîne sur l'état éteint en fin d'animation. | sûr |
| `void CCrimeMGMenu_DrawScareButton(void *arg0)` | `0x0209f8a8` | Affiche l'image suivante du bouton du haut, qui effraie le voyou, en alternant deux tampons du plan 2, puis enchaîne sur l'état éteint en fin d'animation. | sûr |
| `void CCrimeMGMenu_Update(Obj *o)` | `0x0209fa4c` | Gère les boutons effrayer, « Ratarang » (glisser donne un angle de -90 à 90 en +0x5A) et maîtriser, l'aide (textes 0x683 à 0x685) et la sortie. | sûr, original |
| `void CCrimeMGMenu_Start(Obj *o)` | `0x020a06d0` | Ouvre l'écran du mini-jeu contre le crime : fond 0xF64, boutons, icônes d'aide et de sortie, puis donne au héros le contrôleur 0x32 qui lit l'état partagé en +0x58. | sûr, original |
| `void ArcadePool_Leave(void)` | `0x020a0d1c` | Quitte Deluxe Pool (mode 8 des bornes) : enregistre le record en State+0x469C, coupe le son, libère la mémoire et le fichier de tuiles 0x9B8. | sûr |
| `void ArcadePool_Update(void)` | `0x020a0dd8` | Une image de Deluxe Pool : commandes, état et score, dessin en 8 bits, puis conversion en 2 bits par pixel et envoi dans la texture 1 de la borne. | sûr |
| `void ArcadePool_Enter(u8 *arg0)` | `0x020a0e90` | Démarre Deluxe Pool sur la borne arg0 : alloue l'état et les images, charge les tuiles 0x9B8, lit le record State+0x469C et place le personnage en (48, 56). | sûr |
| `void ArcadePool_Draw(void)` | `0x020a0ffc` | Dessine Deluxe Pool : score et record à 5 chiffres, bord du bassin, fond animé et personnage selon son état (arrêt, gauche, droite) ; son 0x116 en mouvement. | sûr |
| `void ArcadePool_UpdateState(void)` | `0x020a1b3c` | Deluxe Pool : déduit l'état du personnage de sa vitesse (0 arrêt, 1 gauche, 2 droite ou vertical) et donne 1 point toutes les 32 images de déplacement. | sûr |
| `void ArcadePool_UpdateMovement(void)` | `0x020a1c24` | Deluxe Pool : la croix accélère le personnage dans les quatre directions (2 pixels par image au plus), avec ralentissement et limites du bassin. | sûr |
| `void ArcadeBaseball_DrawDigit(s32 x, s32 y, u8 *bits, s32 val)` | `0x020a1f30` | Dessine un petit chiffre 1 bit de 8x5 (arg2) en (arg0, arg1) avec la couleur arg3 dans l'image de la borne Baseball. | sûr |
| `void ArcadeBaseball_DrawSprite16(s32 x, s32 y, u16 *table, u32 value)` | `0x020a1fcc` | Dessine un motif 1 bit de 16x16 (arg2) en (arg0, arg1) avec la couleur arg3 dans l'image de la borne Baseball ; sert au joueur. | sûr |
| `void ArcadeBaseball_DrawSprite8(s32 arg0, s32 arg1, u16 *arg2, s32 arg3)` | `0x020a2068` | Dessine un motif 1 bit de 16 pixels sur 8 lignes (arg2) en (arg0, arg1) avec la couleur arg3 dans l'image de la borne Baseball. | sûr |
| `void ArcadeBaseball_DrawGauge(void)` | `0x020a2104` | Borne Baseball : dessine la jauge oscillante (0 à 32) pendant les deux premiers appuis ; sa couleur indique puissance ou angle. | sûr |
| `void ArcadeBaseball_UpdateGauge(void)` | `0x020a2280` | Borne Baseball : fait osciller la jauge +0x24 entre 0 et 32 ; le premier appui sur B fixe la puissance (+4), le second l'angle en degrés, de 0 à 90 (+8). | sûr |
| `void ArcadeBaseball_UpdateBall(void)` | `0x020a2428` | Borne Baseball : lance la balle selon puissance et angle, applique la gravité 0x199, fait défiler le terrain et l'arrête au sol ; B recommence ensuite. | sûr |
| `void ArcadeBaseball_DrawField(void)` | `0x020a27c0` | Borne Baseball : dessine le joueur (avant ou après le tir) et deux repères au sol qui reviennent tous les 64 pixels quand le terrain défile. | sûr |
| `void ArcadeBaseball_Leave(void)` | `0x020a29a0` | Quitte la borne Baseball (mode 1) : libère l'état gArcadeBaseball (0x0213e6e4) et l'image gArcadeBaseballImage (0x0213e6e8) ; aucun record n'est enregistré. | sûr |
| `void ArcadeBaseball_Update(void)` | `0x020a29ec` | Une image de la borne Baseball : jauge, balle, terrain et distance atteinte en pixels, puis envoi dans la texture 1 de la borne. | sûr |
| `void ArcadeBaseball_Enter(s32 arg0)` | `0x020a2b2c` | Démarre la borne Baseball sur arg0 : alloue l'état de 0x54 octets et l'image, balle en (10, 100), jauge à zéro qui monte. | sûr |
| `void ArcadePie_DrawDigit(s32 arg0, s32 arg1, u8 *arg2, s32 arg3)` | `0x020a2cb4` | Dessine un petit chiffre 1 bit de 8x5 (arg2) en (arg0, arg1) avec la couleur arg3 dans l'image de Pie Factory, en remplaçant les pixels. | sûr |
| `void ArcadePie_DrawSprite(s32 arg0, s32 arg1, u16 *arg2, s32 arg3)` | `0x020a2d70` | Dessine un motif 1 bit de 16x16 (arg2) en (arg0, arg1) avec la couleur arg3 dans l'image de Pie Factory, en remplaçant les pixels. | sûr |
| `void ArcadePie_UpdatePies(void)` | `0x020a2e2c` | Pie Factory : le boulanger lâche (niveau + 1) × 5 tartes ; une tarte attrapée vaut 25 + 2 × niveau, une manquée retire un plateau sur 3 ; niveau 20 au plus. | sûr |
| `void ArcadePie_UpdateCatcher(void)` | `0x020a33ec` | Pie Factory : gauche/droite déplacent les plateaux (vitesse 8 au plus) ; en démonstration (+0x98) ils suivent seuls la tarte la plus basse. | sûr |
| `void ArcadePie_Leave(void)` | `0x020a35d0` | Quitte Pie Factory (mode 6 des bornes d'arcade) : libère l'état gArcadePie (0x0213e6f0) et l'image gArcadePieImage (0x0213e6ec). | sûr |
| `void ArcadePie_Update(void)` | `0x020a361c` | Une image de Pie Factory : tartes, plateaux, mur de briques, boulanger, score et record (State+0x4694), puis envoi dans la texture de la borne. | sûr |
| `void ArcadePie_Enter(s32 arg0, u8 arg1)` | `0x020a39a4` | Démarre Pie Factory sur la borne arg0 ; arg1 non nul = démonstration jouée par la machine. Départ avec 3 plateaux, niveau 0 et record lu en State+0x4694. | sûr |
| `void Treasure_CollectCells(Unk020a3b4c *obj)` | `0x020a3b4c` | Dresse la liste (+0xA0C) des cases du terrain où l'on peut enterrer un objet, d'après la carte de zones 32x24 gTreasureZones (0x0212525c) ; nombre en +0x100C. | sûr |
| `void Treasure_PlaceItem(Map *o, s32 i, s32 id)` | `0x020a3bd4` | Enterre l'objet n° arg1 dans la case suivante de la liste ; arg2 = type, ou -1 pour un tirage selon les poids de la zone (table gTreasureItems (0x021251e4)). | sûr |
| `void Treasure_PlaceSarcophagus(Map *o)` | `0x020a3dc4` | Enterre le sarcophage de momie (type 8) dans la case fixe colonne 5, ligne 14 ; appelée quand le joueur utilise la pyramide. | sûr |
| `s32 Treasure_DigUp(Board *o, Pos p)` | `0x020a3f40` | Déterre l'objet sous la position arg1 : poche s'il reste de la place, ou compteur à collection (barres nucléaires, pièces de vaisseau), ajoute sa valeur aux gains et vide la case. | sûr |
| `s32 Treasure_GetTypeAt(Map *o, Vec2 pos)` | `0x020a4174` | Renvoie le type (0 à 8) de l'objet enterré sous la position arg1, ou -1 hors de la carte ; une case mesure 27,2 unités. | sûr |
| `Tile *Treasure_FindNear(Map *o, Vec2 pos)` | `0x020a4214` | Renvoie l'objet enterré dans la case du détecteur s'il est à moins de 110 unités (après mise à l'échelle) de la position arg1, sinon 0. | sûr |
| `void Treasure_Scatter(S *s)` | `0x020a4388` | Mélange les cases puis enterre 148 objets au hasard ; ajoute le sarcophage si le drapeau 0x21 est levé, et le coffre au trésor si la demande 0x859 est en cours. | sûr |
| `void Treasure_Clear(u8 *arg0)` | `0x020a4484` | Vide la carte des trésors : nombre d'objets à zéro et grille 32x24 (+0x70C) remplie de 0xFF, valeur d'une case vide. | sûr |
| `void CMusicGame_Stop(u8 *arg0)` | `0x020a4528` | Ferme le mixeur musical : arrête le fil audio, libère enregistrements et échantillons sauf s'ils partent vers l'écran de sauvegarde, puis rétablit volumes, voix et filtre. | sûr, original |
| `void CMusicGame_Update(u8 *arg0)` | `0x020a461c` | Boucle du mixeur musical : lit stylet et touches, met l'écran à jour et verse State+0x5B + 5 simoleons chaque fois que le compteur State+0x4804 change. | sûr, original |
| `void CMusicGame_Start(Obj *o)` | `0x020a4824` | Ouvre le mixeur musical : arg +8 = 0 chanson, 1 sonnerie, 2 retour de la sauvegarde ; les 8 morceaux dépendent des bits 9 à 16 de State. | sûr, original |
| `void CMusicGame_RestoreSession(void *arg0)` | `0x020a4c58` | Recopie dans le menu la session de 0x108 octets pointée par +0x8C0 (instruments, réglages, enregistrements, morceau), puis libère ce bloc. | sûr |
| `void CMusicGame_SaveSession(void *arg0)` | `0x020a507c` | Range dans un bloc de 0x108 octets (+0x8C0) les instruments, réglages et enregistrements, pour les confier à l'écran de sauvegarde (menu 19). | sûr |
| `void CMusicGame_EncodeAndDrawMemory(Obj *o)` | `0x020a54a8` | Compresse l'enregistrement dans le flux +0x93C et dessine la barre de mémoire de 0 à 108 ; limite 0x3E0 octets, ou 0x40 pour une sonnerie, au-delà arrêt de l'enregistrement. | sûr |
| `void CMusicGame_UpdateSprites(Creator *o)` | `0x020a59a8` | Met à jour les 42 sprites du mixeur : boutons enfoncés ou grisés, pistes actives, curseurs de filtre, touches du clavier et tempo à trois chiffres. | sûr |
| `void CMusicGame_UpdateSavePrompt(u8 *arg0)` | `0x020a5e40` | Gère la question « garder la chanson ? » : Oui ouvre l'écran de sauvegarde (menu 19), Non efface l'enregistrement, Écouter le rejoue. | sûr |
| `void CMusicGame_UpdateInterface(u8 *arg0)` | `0x020a639c` | Traite le stylet selon l'état +0xA55 : choix du morceau, aide, question finale, microphone et boutons lecture, enregistrement, quitter, genre et remise à zéro. | sûr |
| `void CMusicGame_SetState(u8 *arg0, s32 arg1, s32 arg2)` | `0x020aaab8` | Change l'état +0xA55 : 0 libre, 1 lecture, 2 enregistrement, 5 microphone, 7 choix du morceau, 8 aide, 9 texte d'aide (arg2 = sujet), 10 question de sauvegarde. | sûr |
| `M2C_UNK **CMusicGame_DeletingDtor(M2C_UNK **arg0)` | `0x020ab4e4` | Destructeur du menu du mixeur musical, puis libération de sa mémoire. | sûr, original |
| `void CMusicGame_Dtor(M2C_UNK **arg0)` | `0x020ab514` | Destructeur du menu du mixeur musical ; ne remet que les tables virtuelles. | sûr, original |
| `void *CMusicGame_Ctor(void *arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3)` | `0x020ab530` | Constructeur du mixeur musical (menu 18) : arg1 = mode, arg2 et arg3 = paramètres du menu ; met à zéro états, tampons et réglages. | sûr, original |
| `void ArcadeBilliards_DrawLine(s32 x0, s32 y0, s32 x1, s32 y1, u8 c)` | `0x020ad958` | Trace une ligne de (arg0, arg1) à (arg2, arg3) avec la couleur arg4 dans l'image 128x128 de la borne Billiards. | sûr |
| `void ArcadeBilliards_DrawDigit(s32 arg0, s32 arg1, u8 *arg2, s32 arg3)` | `0x020adb0c` | Dessine un petit chiffre 1 bit de 8x5 (arg2) en (arg0, arg1) avec la couleur arg3 dans l'image de la borne Billiards. | sûr |
| `void ArcadeBilliards_DrawSprite(s32 arg0, s32 arg1, u16 *arg2, s32 arg3)` | `0x020adbc8` | Dessine un motif 1 bit de 16x16 (boule, poche, queue ou jauge) en (arg0, arg1) avec la couleur arg3 dans l'image de la borne Billiards. | sûr |
| `void ArcadeBilliards_ResolveHit(Hit *h)` | `0x020adc84` | Applique une collision : 0 choc entre boules, 1 rebond sur un bord, 2 boule empochée (ajoute la prime en cours) ; le volume du son suit la force. | sûr |
| `s32 ArcadeBilliards_TestBalls(Ball *a, Ball *b, Hit *out)` | `0x020ae294` | Calcule quand les boules arg0 et arg1 se toucheront ; si c'est avant arg2->t, y range l'instant, les boules et la normale, et renvoie 1. | sûr |
| `s32 ArcadeBilliards_TestPocket(void *o, s32 i, Elem *out)` | `0x020ae688` | Teste si la boule arg0 tombe dans la poche arg1 (0 à 5, table gBilliardsPockets (0x02125bac), rayon 2,5) ; range alors un choc de type 2 et renvoie 1. | sûr |
| `s32 ArcadeBilliards_TestCushion(Ball *ball, u8 side, Hit *out)` | `0x020ae738` | Teste si la boule arg0 touche le bord arg1 (0 haut, 1 droite, 2 bas, 3 gauche) pendant l'image ; range alors un choc de type 1 et renvoie 1. | sûr |
| `void ArcadeBilliards_UpdateBalls(void)` | `0x020aeacc` | Simule et dessine les 7 boules, 20 chocs au plus par image, avec frottement 0xF33 ; remet le jeu quand tout est empoché, sinon baisse la prime de 20 (minimum 50). | sûr |
| `void ArcadeBilliards_UpdateCue(void)` | `0x020af100` | Gauche/droite déplacent la queue, B lance la jauge de force puis tire la boule blanche ; l'écart au centre de la boule donne la direction. | sûr |
| `void ArcadeBilliards_Leave(void)` | `0x020af5d4` | Quitte la borne Billiards (mode 7) : libère l'état gArcadeBilliards (0x0213e704) et l'image gArcadeBilliardsImage (0x0213e708). | sûr |
| `void ArcadeBilliards_Update(void)` | `0x020af620` | Une image de la borne Billiards : table, poches, queue, boules, score et record (State+0x4698), puis envoi dans la texture 1 de la borne. | sûr |
| `void ArcadeBilliards_Enter(u8 *owner)` | `0x020af850` | Démarre la borne Billiards sur arg0 : alloue état et image, place 7 boules selon la table gBilliardsBallStart (0x02125bb8) et fixe la prime de départ à 200. | sûr |
| `void ArcadeCopter_Leave(void)` | `0x020b3da0` | Quitte la borne Copter (mode 4) : enregistre le record en State+0x468C, libère état et images, puis le fichier de tuiles 0x1E25. | sûr |
| `void ArcadeCopter_Update(void)` | `0x020b3e30` | Une image de la borne Copter : commandes, partie, dessin en 8 bits, puis conversion en 2 bits par pixel et envoi dans la texture 1 de la borne. | sûr |
| `void ArcadeCopter_Enter(u8 *arg)` | `0x020b3ee8` | Démarre la borne Copter sur arg0 : alloue état et images, charge les tuiles 0x1E25, lit le record State+0x468C et part au niveau 1. | sûr |
| `void ArcadeCopter_Draw(void)` | `0x020b4078` | Dessine la borne Copter : score, record, résultat des 5 lâchers, niveau, hauteur, vitesse, hélicoptère, charrette, personnage qui tombe et nuage. | sûr |
| `void ArcadeCopter_UpdateDrop(void)` | `0x020b55b0` | Borne Copter : avance la charrette et le nuage, fait tomber le personnage ; dans le foin = niveau × hauteur points, à côté = raté ; 5 réussites font passer au niveau suivant (10 au plus). | sûr |
| `void ArcadeCopter_UpdateHelicopter(void)` | `0x020b5cf0` | Borne Copter : la croix accélère l'hélicoptère (2 pixels par image au plus) dans ses limites ; B lâche le personnage et retient la hauteur, qui sert aux points. | sûr |
| `s32 ArcadeCopter_IsInCloud(void)` | `0x020b60d8` | Renvoie 1 si le personnage qui tombe recouvre un pixel non vide du nuage passant ; sa chute peut alors être ralentie. | sûr |
| `void ArcadeCopter_DrawTileMasked(s32 tile, s32 x, s32 y)` | `0x020b6210` | Dessine la tuile 8x8 arg0 en (arg1, arg2) en coupant aux bords de l'image 128x128 ; les pixels 0 restent transparents. | sûr |
| `void ArcadeCopter_DrawTile(s32 tile, s32 x, s32 y)` | `0x020b62e8` | Dessine la tuile 8x8 arg0 en (arg1, arg2) en coupant aux bords de l'image 128x128, sans transparence. | sûr |
| `void ArcadeSisyphus_DrawDigit(s32 x, s32 y, u8 *bits, s32 val)` | `0x020b63b0` | Dessine un petit chiffre 1 bit de 8x5 (arg2) en (arg0, arg1) avec la couleur arg3 dans l'image de la borne Sisyphus. | sûr |
| `void ArcadeSisyphus_DrawSprite(s32 x, s32 y, u16 *table, u32 value)` | `0x020b644c` | Dessine un motif 1 bit de 16x16 (rocher, personnage ou pente) en (arg0, arg1) avec la couleur arg3 dans l'image de la borne Sisyphus. | sûr |
| `void ArcadeSisyphus_DrawFall(void)` | `0x020b64e8` | Borne Sisyphus, phase 2 : dessine le rocher qui redescend, le personnage renversé, la pente qui défile, le score et le record. | sûr |
| `void ArcadeSisyphus_DrawApproach(void)` | `0x020b6718` | Borne Sisyphus, phase 0 : dessine le rocher, le personnage et le sol qui devient une pente, avec le score et le record. | sûr |
| `void ArcadeSisyphus_DrawPush(void)` | `0x020b6948` | Borne Sisyphus, phase 1 : dessine le rocher poussé dans la pente, le personnage selon le temps depuis le dernier appui, la jauge d'élan, score et record. | sûr |
| `void ArcadeSisyphus_UpdatePush(void)` | `0x020b6c18` | Borne Sisyphus : chaque appui sur B ajoute 2 à l'élan (31 au plus), qui baisse de plus en plus vite ; l'élan s'ajoute au score et à zéro le rocher retombe. | sûr |
| `void ArcadeSisyphus_Leave(void)` | `0x020b6d9c` | Quitte la borne Sisyphus (mode 5) : libère l'état gArcadeSisyphus (0x0213f968) et l'image gArcadeSisyphusImage (0x0213f96c). | sûr |
| `void ArcadeSisyphus_Update(void)` | `0x020b6de8` | Une image de la borne Sisyphus : phases 0 approche, 1 poussée, 2 chute ; garde le record en State+0x4690 sauf en démonstration, puis envoie la texture. | sûr |
| `void ArcadeSisyphus_Enter(s32 arg0, s8 arg1)` | `0x020b7090` | Démarre la borne Sisyphus sur arg0 ; arg1 non nul = démonstration sans record. Élan de départ 16, record lu en State+0x4690. | sûr |
| `void ArcadeMaze_DrawDigit(s32 arg0, s32 arg1, u8 *arg2, s32 arg3)` | `0x020b71ec` | Dessine un petit chiffre 1 bit de 8x5 (arg2) en (arg0, arg1) avec la couleur arg3 dans l'image du jeu de labyrinthe X Raider. | sûr |
| `void ArcadeMaze_DrawSprite16(s32 arg0, s32 arg1, u16 *arg2, s32 arg3)` | `0x020b72a8` | Dessine un motif 1 bit de 16x16 (arg2, 16 lignes u16) en (arg0, arg1) dans l'écran 128x128 à 2 bits de la borne, avec la couleur arg3 (0 à 3). | sûr |
| `void ArcadeMaze_UpdateEnemies(void)` | `0x020b7364` | Déplace les 10 ennemis du jeu de labyrinthe vers le joueur, retire une vie au contact et donne 10 points par ennemi touché par un tir. | sûr |
| `void ArcadeMaze_SpawnRoomEnemies(void)` | `0x020b7890` | Vide les 10 ennemis puis en crée un par case de valeur 2 dans la pièce 8x8 courante de la carte gArcadeMazeMaps (0x0212673c). | sûr |
| `void ArcadeMaze_DrawRoom(void)` | `0x020b79c0` | Dessine les 64 cases de la pièce courante : murs, clé (case 3, si pas encore prise) et porte de sortie (case 4, si la clé est prise). | sûr |
| `void ArcadeMaze_DrawPlayerAndHud(void)` | `0x020b7af0` | Dessine le joueur animé, ses 4 tirs possibles, puis le score, le meilleur score et le nombre de vies avec les petits chiffres. | sûr |
| `void ArcadeMaze_UpdatePlayer(void)` | `0x020b7d0c` | Croix : déplace le joueur de 4 pixels et change de pièce au bord ; bouton B : tire. La clé vaut 150 points, la sortie 300 et le niveau suivant (4 niveaux). | sûr |
| `void ArcadeMaze_Leave(void)` | `0x020b84e4` | Quitte le jeu de labyrinthe de la borne d'arcade : libère son état (gArcadeMaze (0x0213f974)) et son image (gArcadeMazeImage (0x0213f970)). | sûr |
| `void ArcadeMaze_Update(void)` | `0x020b8530` | Calcule et dessine une image du jeu de labyrinthe (mode 2 de CArcadeController), ou l'écran de démonstration des points, puis l'envoie dans la texture 1 de la borne. | sûr |
| `void ArcadeMaze_Enter(s32 arg0, s8 arg1)` | `0x020b8838` | Démarre le jeu de labyrinthe sur la borne arg0 ; arg1 non nul = écran de démonstration. Départ avec 10 vies, meilleur score lu en State +0x4684. | sûr |

### itcm

ITCM (mémoire rapide), toujours chargé, 1 fonction.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void Bg_DetectorHBlank(void)` | `0x01ffe28c` | Interruption HBlank du détecteur de métaux : table affine par ligne, plus palette, transparence et décalage du sprite entre les lignes 0x23 et 0x7A. | sûr |

### ov000

Autopsie, 29 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CAlienAutopsy_FloodFillCut(void *o, Fill *f)` | `0x02149b40` | Remplissage récursif (100 niveaux maximum) depuis l'intérieur de l'organe : f->fail passe à 1 si la zone fuit, donc si la découpe n'est pas fermée. | sûr |
| `void CAlienAutopsy_RecolorCut(Obj *o, s32 i, s32 mode, R4 r)` | `0x02149e70` | Recolore les pixels déjà découpés (≥ 0xC0) de l'organe arg1 dans le rectangle donné ; mode 1 distingue tracé propre (0xC3) et débordement (0xC4). | sûr |
| `s32 CAlienAutopsy_ComputeOrganValue(Obj *o, s32 i)` | `0x0214a114` | Calcule l'argent gagné pour l'organe arg1 : base +0x1A de sa définition, bonus ou malus par pixel coupé, puis réduction selon la détérioration (0 à 0xA00) ; minimum 1. | sûr |
| `void CAlienAutopsy_SetButtonState(u8 *arg0, s32 arg1, s32 arg2)` | `0x0214a2a0` | Change l'état du bouton ou voyant arg1 (sprites 5 à 9 du groupe +0x24) : 0 éteint, 1 allumé, 2 clignotant ; mémorisé en +0xC9F3+arg1. | sûr |
| `void CAlienAutopsy_UploadCutTile(u8 *arg0, s32 arg1, s32 arg2)` | `0x0214a370` | Convertit une tuile 8x8 de la carte de découpe (+0x120, 256 octets par ligne) en 4 bits par pixel et l'écrit en mémoire vidéo ; arg1, arg2 = colonne, ligne. | sûr |
| `void CAlienAutopsy_BurnPoint(u8 *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x0214a400` | Applique le laser au point (arg1, arg2) avec la force arg3 : un pinceau 3x3 augmente la brûlure jusqu'à 0xC0, valeur d'un pixel découpé, dans les limites du corps. | sûr |
| `void CAlienAutopsy_BurnLine(Obj *o, s32 x0, s32 y0, s32 x1, s32 y1)` | `0x0214a4f0` | Trace le laser de (x0, y0) à (x1, y1) point par point ; toucher l'intérieur d'un organe augmente sa détérioration, jusqu'à 0xA00 où il est perdu. | sûr |
| `void CAlienAutopsy_LoadOrgans(Obj *o, s32 n)` | `0x0214a910` | Crée les trois organes de la couche arg1 d'après gAutopsyLayers (0x0214e984) : sprite, animation de palette de détérioration et masque de forme ; identifiant 5 = emplacement vide. | sûr |
| `void CAlienAutopsy_PickParasiteTarget(Obj *o, s32 idx)` | `0x0214aab8` | Choisit au hasard pour le parasite arg1 un organe encore sain et un point à l'intérieur ; cible 3 = aucun organe, le parasite s'enfuit. | sûr |
| `void CAlienAutopsy_UpdateParasite(Obj *o, s32 idx)` | `0x0214acdc` | Déplace le parasite arg1 vers son organe ; arrivé, il le ronge de 5 par image jusqu'à 0xA00. Sans cible, il sort de l'écran et est détruit. | sûr |
| `s32 CAlienAutopsy_SpawnParasite(u8 *arg0)` | `0x0214b72c` | Crée un parasite sur un bord de l'écran dans la première des 8 places libres (+0x58, 0x18 octets chacune) ; renvoie son indice ou 8 si tout est plein. | sûr |
| `void CAlienAutopsy_UpdateParasites(u8 *arg0)` | `0x0214b978` | Fait apparaître des parasites au hasard, de plus en plus souvent (+0xC9F0 descend de 5000 à 50), met à jour les 8 et éteint l'alerte si aucun ne mange. | sûr |
| `void CAlienAutopsy_UpdateOrganDecay(Obj *o)` | `0x0214ba40` | Détériore lentement les trois organes, de 1 toutes les 3 images, et adapte leur image et leur palette selon la valeur +0xC, de 0 à 0xA00. | sûr |
| `void CAlienAutopsy_UpdateTear(Obj *o)` | `0x0214bb4c` | Anime la membrane déchirée : écarte les couches 1 et 2 avec des fenêtres recalculées à chaque ligne, puis passe à l'état suivant quand l'ouverture atteint 192 pixels. | sûr |
| `void *CVBlankMembraneMask_DeletingDtor(void *arg0)` | `0x0214bf9c` | Destructeur avec suppression du masque de membrane : retire l'effet de ligne, désactive les deux fenêtres de l'écran secondaire et libère la mémoire. | sûr, original |
| `void CAlienAutopsy_UpdateTearInput(Obj *o)` | `0x0214c000` | Attend que le joueur tire le stylet sur la membrane d'au moins 16 pixels environ, calcule la direction de la déchirure, joue le son 0x2F et passe à l'état 6. | sûr |
| `void CAlienAutopsy_HBlankSetWindows(s32 arg0)` | `0x0214c378` | Fonction appelée à chaque ligne : écrit dans les registres de fenêtres horizontales de l'écran secondaire les bords de la ligne arg0, lus dans gHBlankEffect (0x0213e558). | sûr |
| `void CAlienAutopsy_UpdateLayerChange(Obj *o)` | `0x0214c398` | Passe à la couche suivante : rétrécit les organes perdus, fond la découpe, libère les trois organes puis charge ceux de la couche +0xC9F6 suivante. | sûr |
| `void CAlienAutopsy_UpdateTweezers(Obj *o)` | `0x0214c6cc` | Outil 2, la pince : attrape un parasite, le suit au stylet et l'élimine s'il est lâché dans la zone data_ov000_0214e99c ; ailleurs il s'échappe. | sûr |
| `void CAlienAutopsy_UpdateOrganGrab(Obj *o)` | `0x0214cc30` | Outil 1 : saisit un organe entièrement découpé et le dépose dans la glacière (zone data_ov000_0214e994), ce qui ajoute sa valeur au gain +0xC9EC. | sûr |
| `void CAlienAutopsy_UpdateLaser(Obj *o)` | `0x0214d3d0` | Outil 0, le laser : brûle sous le stylet, redessine la zone touchée et vérifie à tour de rôle si un organe est complètement détouré. | sûr |
| `void CAlienAutopsy_Stop(u8 *arg0)` | `0x0214dba0` | Ferme le mini-jeu d'autopsie : détruit organes, parasites, boutons, texte et masque de membrane, puis décharge les fichiers 0x221, 0x13A3 et 0x25. | sûr, original |
| `void CAlienAutopsy_Update(Obj *o)` | `0x0214dd74` | Boucle de l'autopsie selon l'état +0xC9F4 (0 laser, 1 prise d'organe, 2 pince, 3 à 6 transition) ; après la seconde couche, ajoute le gain à l'argent. | sûr, original |
| `void CAlienAutopsy_Start(u8 *arg0)` | `0x0214e274` | Lance l'autopsie : charge les fonds 0x220, 0x21F et 0x225 et les sprites ; à la 50e partie (compteur State+0x52), donne l'objet 0xA2 et affiche le texte 0xC21. | sûr, original |
| `void **CAlienAutopsy_DeletingDtor(void **arg0)` | `0x0214e804` | Destructeur avec suppression du menu d'autopsie CAlienAutopsy : remet la table virtuelle de CMenu puis libère la mémoire. | sûr, original |
| `void CAlienAutopsy_Dtor(M2C_UNK **arg0)` | `0x0214e834` | Destructeur simple du menu d'autopsie CAlienAutopsy : remet seulement la table virtuelle de CMenu, sans libérer la mémoire. | sûr, original |
| `void *CAlienAutopsy_Ctor(void *arg0)` | `0x0214e850` | Constructeur du mini-jeu d'autopsie (menu 0x15) : vide les 3 organes (+0x28), les 8 parasites (+0x58) et l'état +0xC9F4. | sûr, original |
| `void *CVBlankMembraneMask_Dtor(void *arg0)` | `0x0214e8e8` | Destructeur du masque de membrane : retire l'effet de ligne, vide gHBlankEffect (0x0213e558) et désactive les deux fenêtres de l'écran secondaire. | sûr, original |
| `void CVBlankMembraneMask_OnVBlank(u8 *arg0)` | `0x0214e944` | À chaque image, pointe gHBlankEffect (0x0213e558) vers celle des deux tables de 192 lignes désignée par +0x608, qui sera lue ligne par ligne. | sûr, original |

### ov009

Ov009, 32 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void MD_Controller_Stop(u8 *arg0)` | `0x02149b40` | Arrête le détecteur de métaux : coupe le son en boucle dont l'identifiant est en +0xE0 et remet ce champ à -1. | sûr, original |
| `void MD_Controller_UpdatePosition(Obj *o)` | `0x02149b70` | Convertit la position et l'angle du joueur en coordonnées de la carte de fouille (+0xAC, +0xB0, angle +0xBC), point visé 10 unités devant lui, puis déplace le sol affiché. | sûr |
| `void MD_Controller_Update(u8 *arg0)` | `0x02149d40` | Boucle du détecteur de métaux : boutons, cible proche, profondeur, énergie (+0xD0, sauvée en State+0x41DC) et états +0x9C (0 fermeture, 1 ouverture, 2 allumage, 3 marche, 4 extinction, 5 trouvaille). | sûr, original |
| `void MD_Controller_Start(Scene *o)` | `0x0214a104` | Ouvre le détecteur de métaux : lit l'énergie (State+0x41DC) et la carte enfouie (State+0x31C8), puis crée le curseur de profondeur et les boutons marche et récupération. | sûr, original |
| `void *MD_Controller_DeletingDtor(void *arg0)` | `0x0214a438` | Destructeur du détecteur avec suppression : arrête la perspective du sol, détruit la cible et les 4 paires d'icônes, puis libère la mémoire. | sûr, original |
| `u8 *MD_Controller_Dtor(u8 *arg0)` | `0x0214a4e4` | Destructeur complet du détecteur : arrête la perspective du sol, détruit la cible (+0x64) et les icônes (+0x68 et +0x78), sans libérer l'objet. | sûr, original |
| `void *MD_Controller_Ctor(void *arg0)` | `0x0214a588` | Constructeur du menu 4, le détecteur de métaux : fixe l'usure par image en marche (0x40, +0x30) et le coût d'une récupération (0x30000, +0x34). | sûr, original |
| `M2C_UNK **CButtonPower_Dtor(M2C_UNK **arg0)` | `0x0214a604` | Destructeur complet du bouton marche/arrêt du détecteur de métaux : appelle le destructeur de base IActorStylus, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CButtonPower_DeletingDtor(M2C_UNK **arg0)` | `0x0214a628` | Destructeur du bouton marche/arrêt du détecteur avec suppression : destructeur de base IActorStylus puis libération de la mémoire. | sûr, original |
| `M2C_UNK **CButtonRetrieve_Dtor(M2C_UNK **arg0)` | `0x0214a654` | Destructeur complet du bouton de récupération du détecteur de métaux : appelle le destructeur de base IActorStylus, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CButtonRetrieve_DeletingDtor(M2C_UNK **arg0)` | `0x0214a678` | Destructeur du bouton de récupération du détecteur avec suppression : destructeur de base IActorStylus puis libération de la mémoire. | sûr, original |
| `void CButtonPower_OnClick(void *arg0)` | `0x0214a6a4` | Appui sur marche/arrêt : passe de l'état 3 (marche) à 4 (extinction), sinon à 2 (allumage), ou à 0 (fermeture) si l'énergie est nulle ; joue le son 0x26F. | sûr, original |
| `u8 *CSliderDepth_Dtor(u8 *arg0)` | `0x0214a704` | Destructeur complet du curseur de profondeur : arrête le son en boucle gardé en +0xAC puis appelle le destructeur de IActorStylusSlider. | sûr, original |
| `void CSliderDepth_Update(u8 *arg0)` | `0x0214a748` | Met à jour le curseur de profondeur une image sur deux seulement, grâce à l'octet +0xA9 qui alterne entre 0 et 1. | sûr, original |
| `void CSliderDepth_OnTouchStart(u8 *arg0)` | `0x0214a77c` | Début du glissement du curseur de profondeur : joue le son 0x154 et garde son identifiant en +0xAC. | sûr, original |
| `void CSliderDepth_OnTouchEnd(u8 *arg0)` | `0x0214a798` | Fin du glissement du curseur de profondeur : arrête le son dont l'identifiant est en +0xAC. | sûr, original |
| `u8 *CSliderDepth_DeletingDtor(u8 *arg0)` | `0x0214a7c8` | Destructeur du curseur de profondeur avec suppression : arrête son son, appelle le destructeur de base puis libère la mémoire. | sûr, original |
| `void MetalDetector_SetNeedleTarget(Obj *o, Fx32 t, s32 flag)` | `0x0214a814` | Calcule l'angle visé par l'aiguille d'énergie (de pi à 2 pi, +0x24) : arg1 = énergie restante, arg2 = 0 pour placer l'aiguille tout de suite. | sûr |
| `void MetalDetector_SyncSliderShadow(u8 *arg0)` | `0x0214a89c` | Recopie la position du curseur de profondeur (icône +0x30) sur sa seconde icône (+0x40), qui le suit à l'écran. | sûr |
| `void MetalDetector_UpdateGround(void)` | `0x0214a8d0` | Recalcule la perspective du sol affiché par le détecteur (appelle Bg_UpdatePerspective sur gPerspectiveBg (0x0213a278)). | sûr |
| `void MetalDetector_HideTarget(u8 *arg0)` | `0x0214a8e4` | Cache l'objet enfoui détecté (+0x28) et éteint l'animation du bouton de récupération, sauf si une trouvaille est affichée (+0x12 = 1). | sûr |
| `void MetalDetector_ShowTarget(Obj *o, Item *item)` | `0x0214a958` | Affiche l'objet enfoui proche : arg1 = entrée de la carte (x, y, type) ; le place selon l'angle du joueur, fait clignoter le bouton de récupération et joue le son 0x14F. | sûr |
| `void MetalDetector_SetDepthGap(void *arg0, s32 arg1)` | `0x0214ad64` | Fixe en +0x18 l'écart entre la profondeur réglée et celle de l'objet (0 à 0x80) ; plus il est grand, plus l'image est brouillée. | sûr |
| `void MetalDetector_ShowFindResult(u8 *arg0, s32 arg1, s32 arg2)` | `0x0214ad6c` | Affiche le résultat de la fouille : arg1 = type d'objet (noms aux textes 0x48C + 2 x type), arg2 = 0 pour le message indiquant que les poches sont pleines (0x489/0x48A). | sûr |
| `void MetalDetector_UpdateNeedle(u8 *arg0)` | `0x0214af70` | Fait tourner l'aiguille d'énergie vers son angle visé, de 0x80 au plus par image, sur ses deux icônes (+0x2C et +0x3C). | sûr |
| `void MetalDetector_UpdateDistortion(Obj *o)` | `0x0214b100` | Prépare pour 88 lignes d'écran le décalage et le mélange de couleurs ondulants de l'image du détecteur ; amplitude et vitesse suivent l'écart de profondeur +0x18. | sûr |
| `void MetalDetector_SetDisplayState(void *arg0, s32 arg1)` | `0x0214b494` | Prépare l'affichage pour l'état arg1 (0 à 5) : durée en images dans +0x10, animation du bouton marche, et effacement des textes de trouvaille à l'état 3. | sûr |
| `s32 MetalDetector_UpdateDisplayState(u8 *arg0, s32 sel)` | `0x0214b600` | Anime la transition de l'état arg1 (bascule du sol, fondu de l'écran, textes clignotants) et renvoie 1 quand le compteur +0x10 atteint 0. | sûr |
| `void MetalDetector_SetGroundPosition(s32 *out, V3 v)` | `0x0214b85c` | Met la position du joueur (arg1 = x, y, angle) à l'échelle x8, la garde au début de la structure et l'applique à la perspective du sol. | sûr |
| `void MetalDetector_StopDisplay(void)` | `0x0214b90c` | Arrête la perspective du sol du détecteur, éteint les fenêtres d'affichage 0xA000 et remet à zéro le mélange de l'écran secondaire. | sûr |
| `void MetalDetector_AddSprite(u8 *arg0, u8 *arg1)` | `0x0214b964` | Range l'icône arg1 dans la prochaine case (+0x2C, compteur +0x5C) et crée sa copie avec la même image au même endroit (+0x3C). | sûr |
| `void MetalDetector_InitDisplay(Obj *o)` | `0x0214badc` | Charge les décors du détecteur (fichiers 0x9DB, 0x13A5 à 0x13A7), règle fenêtres et mélange, crée l'aiguille d'énergie et lance la perspective du sol. | sûr |

### ov010

Ov010, 65 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CMooGooMonkey_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur complet du jeu de cartes Moogoo Monkey : remet seulement les tables virtuelles, sans libérer la mémoire. | sûr, original |
| `u8 *CMooGooMonkey_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur de Moogoo Monkey avec suppression : remet la table virtuelle de base puis libère la mémoire de l'objet. | sûr, original |
| `void CMooGooMonkey_OnMonkeyCardTouched(u8 *arg0)` | `0x02149b8c` | Toucher de la carte posée sous un singe (acteurs 0x25 à 0x2A) à l'étape 5 : le choisit comme cible d'une carte spéciale, ou joue le son de refus 0x171. | sûr |
| `void CMooGooMonkey_OnHandCardTouched(u8 *arg0)` | `0x02149d18` | Toucher d'une carte de la main (acteurs 0x2B à 0x2F) à l'étape 3 : retient sa case en +0x159 du joueur et passe à l'étape 4, jouer la carte. | sûr |
| `void CMooGooMonkey_OnMonkeyTouched(u8 *arg0)` | `0x02149e7c` | Toucher d'un singe (acteurs 7 à 12) à l'étape 1 : y prépare une mise si le singe est en jeu avec une place libre, sinon joue le son de refus 0x171. | sûr |
| `void CMooGooMonkey_DrawPlayerCountMenu(u8 *arg0)` | `0x0214a024` | Affiche le cadre du choix du nombre de joueurs (texte 0x6DD) avec 1, 2 et 3 ; le choix courant (+0x1E7) est dessiné d'une autre couleur. | sûr |
| `void *CMooGooMonkey_CreateTurnFruit(void *arg0, u8 arg1)` | `0x0214a1bc` | Crée l'icône de fruit du joueur arg1 (0 noix de coco, 1 pastèque, 2 ananas) dans le cadre annonçant son tour ; renvoie l'acteur. | sûr |
| `void CMooGooMonkey_DrawTurnMessage(u8 *arg0)` | `0x0214a300` | Affiche le cadre annonçant le tour du joueur courant +0x1E6 (texte 0x6CC avec son nom) et crée son icône de fruit en +0x1B8. | sûr |
| `void CMooGooMonkey_DrawRoundMessage(u8 *arg0)` | `0x0214a4b0` | Avance le numéro de manche +0x1E9 et l'affiche dans un cadre : texte 0x6CA, ou 0x6CB pour la troisième et dernière manche. | sûr |
| `void CMooGooMonkey_DrawFirstBetMessage(u8 *arg0)` | `0x0214a600` | Affiche le nom du joueur courant et l'invitation à parier sur le singe survivant (0x6B4), avec la consigne de mise 0x6CF en haut. | sûr |
| `void CMooGooMonkey_DrawTutorialPage(u8 *arg0, s32 arg1)` | `0x0214a938` | Affiche dans un cadre la page d'aide arg1 du niveau courant : premier texte et nombre de textes lus dans gMooGooHelpPages (0x02152d10) (12 octets par niveau). | sûr |
| `void CMooGooMonkey_DrawResults(Obj *o)` | `0x0214aae0` | Affiche le classement final : pour chaque joueur, trié par rang (+0x15C), son nom, son score et son fruit (textes 0x6D9 à 0x6DB). | sûr |
| `void CMooGooMonkey_ComputeResults(Obj *o)` | `0x0214ae2c` | Classe les 3 joueurs selon leurs fruits (rang en +0x15C) et calcule le gain +0x1F2 : prime du rang, ou de partie nulle, plus score x multiplicateur du niveau. | sûr |
| `void CMooGooMonkey_RandomizeTopCards(u8 *arg0)` | `0x0214b090` | Effet du Rainbow Gibbon : remplace au hasard la carte du dessus sous chacun des 6 singes et lance l'effet visuel ; joue le son 0x262. | sûr |
| `void CMooGooMonkey_PlayCard(u8 *arg0, s32 arg1)` | `0x0214b108` | Joue la carte arg1 : 0 à 0x2F = singe x 8 + valeur, 0x30/0x31 Bonko, 0x32/0x33 King Gorilla, 0x34/0x35 Rainbow Gibbon ; l'empile et lance l'animation. | sûr |
| `void CMooGooMonkey_PlaceBet(u8 *arg0, s32 arg1)` | `0x0214b244` | Pose un fruit du joueur courant sur le singe arg1 (4 places) : montre son icône, augmente mises et score, rafraîchit les 3 scores et joue le son 0x261. | sûr |
| `void CMooGooMonkey_SetCardSprite(void *unused, u8 *obj, s32 code)` | `0x0214b3a4` | Donne à l'icône de carte arg1 l'image et la palette de la carte arg2 (couleur = arg2 / 8, valeur = reste) ; 0xFF cache la carte. | sûr |
| `void *CMooGooMonkey_CreateHandCard(s32 arg0, s32 arg1)` | `0x0214b508` | Crée la carte de la case arg1 (0 à 4) de la main d'un joueur, faite de deux icônes, avec sa zone tactile et sa fonction de toucher. | sûr |
| `void *CMooGooMonkey_CreateMonkeyCard(s32 arg0, s32 arg1)` | `0x0214b754` | Crée l'emplacement de carte sous le singe arg1 (0 à 5), fait de deux icônes, avec sa zone tactile et sa fonction de toucher. | sûr |
| `void *CMooGooMonkey_CreateBetFruit(void *arg0, s32 arg1, u8 arg2)` | `0x0214b9a0` | Crée l'icône cachée de la mise arg2 (0 à 3) du singe arg1 ; positions lues dans gMooGooBetPositions (0x02152ca8). | sûr |
| `void *CMooGooMonkey_CreateMonkey(void *arg0, s32 arg1)` | `0x0214baf0` | Crée l'icône du singe arg1 (0 à 5, palette arg1 + 1) en haut du plateau, avec sa zone tactile et sa fonction de toucher. | sûr |
| `void CMooGooMonkey_UpdateTurnMarker(u8 *arg0)` | `0x0214bc84` | Déplace le fruit indiquant le joueur courant quand le tour change : nouvelle image et hauteur 0x84 + 13 x joueur, devant son score. | sûr |
| `u8 *CMooGooMonkey_CreateTurnMarker(s32 arg0, u8 arg1)` | `0x0214bd4c` | Crée le fruit animé placé devant le score du joueur courant (arg1 = joueur) et lui donne sa fonction de mise à jour. | sûr |
| `void *CMooGooMonkey_CreateEliminationEffect(s32 arg0, s32 arg1)` | `0x0214beb4` | Crée deux icônes animées (palette 0xC) sur le singe éliminé arg1 et sur sa carte ; renvoie la première, qui garde l'autre en +0x74. | sûr |
| `void CMooGooMonkey_UpdateShuffleEffect(void *arg0)` | `0x0214c0c0` | Attend 40 images, puis montre la nouvelle carte du singe (+0x9C) tirée par le Rainbow Gibbon et supprime l'effet. | sûr |
| `void *CMooGooMonkey_CreateShuffleEffect(void *arg0, s32 arg1)` | `0x0214c11c` | Crée sur la carte du singe arg1 l'effet visuel du Rainbow Gibbon (image gMooGooRainbowImage (0x02152c0c), palette 0xB), d'une durée de 40 images. | sûr |
| `void CMooGooMonkey_AttachCardToMover(u8 *arg0, s32 arg1, s32 arg2)` | `0x0214c250` | Accroche au porteur (+0x1B4) la carte jouée : arg1 = joueur, arg2 = case de la main ; la met à la hauteur des cartes des singes et l'affiche. | sûr |
| `void CMooGooMonkey_MoveCardMover(u8 *arg0, u8 *arg1, s32 arg2)` | `0x0214c35c` | Déplace le porteur arg1 de 4 pixels par image vers son abscisse visée +0x88 ; si arg2 est non nul, la carte jouée le suit. | sûr |
| `void CMooGooMonkey_UpdateCardMover(u8 *s)` | `0x0214c4a4` | Machine à états (+0x80, 1 à 11) de l'icône qui porte la carte jouée jusqu'au singe : prise, trajet, pose, effets de Bonko et de King Gorilla. | sûr |
| `u8 *CMooGooMonkey_CreateCardMover(u8 *arg0)` | `0x0214d044` | Crée l'icône animée qui prend les cartes jouées et les porte sous les singes (acteur 1, palette 0xD), gardée en +0x1B4. | sûr |
| `void CMooGooMonkey_UpdateDeck(u8 *arg0)` | `0x0214d18c` | Anime la pioche : état 1, distribue 5 cartes à chacun des 3 joueurs ; état 2, donne une carte au joueur +0x9C pour remplacer celle qu'il a jouée. | sûr |
| `void *CMooGooMonkey_CreateDeck(void *arg0)` | `0x0214d854` | Crée la pioche en haut à gauche (15, 30), faite de deux icônes, avec sa fonction de distribution ; gardée en +0x1B0. | sûr |
| `u8 CMooGooMonkey_FindLowestMonkey(u8 *arg0)` | `0x0214da54` | Quand tous les singes restants ont une carte, range en +0x10 celui dont la carte est la plus basse et renvoie 1 ; égalité ou carte manquante renvoie 0. | sûr |
| `void CMooGooMonkey_UpdateHumanTurn(u8 *o)` | `0x0214dbcc` | Déroule le tour d'un joueur humain selon l'étape +0xC : 1 miser, 3 choisir une carte, 5 viser un singe, 7 piocher, 8 joueur suivant ; gère aussi l'annulation. | sûr |
| `s32 CMooGooMonkey_FindGorillaTarget(u8 *arg0)` | `0x0214e6ec` | Ordinateur : cherche le singe où jouer King Gorilla, soit carte basse sous sa mise, soit carte haute sans mise à lui ; range la cible et renvoie 1. | sûr |
| `s32 CMooGooMonkey_FindBonkoTarget(u8 *arg0)` | `0x0214e7c4` | Ordinateur : cherche pour Bonko un singe sans mise à lui, sans carte ou avec une carte d'au moins 4 ; range la cible et renvoie 1. | sûr |
| `s32 CMooGooMonkey_IsCardUseful(u8 *arg0, s32 arg1)` | `0x0214e8a0` | Ordinateur : renvoie 1 si la carte arg1 l'aide, haute (4 ou plus) sur un singe où il a misé, ou basse sur un autre singe. | sûr |
| `void CMooGooMonkey_ChooseUsefulCard(Obj *o, s32 *out, s32 *idx)` | `0x0214e994` | Ordinateur : choix de secours parmi ses 5 cartes ; écrit la carte dans arg1 et sa case dans arg2, au pire la première carte disponible. | sûr |
| `s32 CMooGooMonkey_ChooseProtectiveCard(u8 *arg0, s32 *arg1, s32 *arg2)` | `0x0214eb8c` | Ordinateur : cherche une carte plus haute pour sauver son singe le plus menacé où il a au moins 2 fruits ; écrit carte et case, renvoie 1 si trouvée. | sûr |
| `s32 CMooGooMonkey_FindAttackCard(Game *g, s32 player, s32 *out)` | `0x0214ecfc` | Ordinateur : cherche la carte la plus nuisible au singe arg1 (basse de sa couleur, Bonko ou King Gorilla) ; case dans arg2, renvoie 0x36 si aucune. | sûr |
| `s32 CMooGooMonkey_ChooseAttackCard(u8 *arg0, s32 *arg1, s32 arg2)` | `0x0214ee58` | Ordinateur : si un autre joueur mène, choisit une carte contre le singe où ce meneur a le plus misé ; écrit carte et case, renvoie 1 si trouvée. | sûr |
| `s32 CMooGooMonkey_ChooseBetMonkey(u8 *arg0, s32 *arg1)` | `0x0214ef60` | Ordinateur : choisit le singe où miser, celui dont il tient le plus de cartes de valeur 4 ou plus ; écrit son numéro dans arg1, renvoie 1 si trouvé. | sûr |
| `void CMooGooMonkey_UpdateCpuTurn(u8 *arg0)` | `0x0214f084` | Déroule le tour d'un joueur ordinateur selon l'étape +0xC, avec des pauses de 30 images : mise, choix et jeu de la carte, pioche, joueur suivant. | sûr |
| `void CMooGooMonkey_DispatchTouch(void *arg0)` | `0x0214f618` | Au début d'un toucher (stylet local ou paquet sans fil du joueur courant), appelle la fonction +0x7C de l'icône de type 0x12 dont la zone contient le point. | sûr |
| `void CMooGooMonkey_ReplaceMonkeyCards(u8 *arg0, s32 arg1)` | `0x0214fac4` | Après l'élimination du singe arg1, remplace dans les mains des 3 joueurs ses cartes (arg1 x 8 à +7) par des cartes de la pioche, ou 0xFF si elle est vide. | sûr |
| `void CMooGooMonkey_BuildDeck(u8 *arg0)` | `0x0214fc34` | Fabrique la pioche (+0x1C4, taille +0x1E5) : 48 cartes, 8 par singe, plus 0, 2, 4 ou 6 cartes spéciales selon le niveau. | sûr |
| `void CMooGooMonkey_ClearTable(Obj *o)` | `0x0214fd38` | Vide les cartes posées sous les 6 singes, retire les mises des singes éliminés et recalcule le score des 3 joueurs. | sûr |
| `void CMooGooMonkey_SetupBoard(u8 *arg0)` | `0x0214fdec` | Prépare la partie : textes des scores, 5 cartes par joueur, pioche, premier joueur tiré au hasard (+0x1E6) et marqueur de tour. | sûr |
| `void CMooGooMonkey_Stop(u8 *arg0)` | `0x0214ff7c` | Ferme Moogoo Monkey : ajoute le gain +0x1F2 à l'argent (State+0x2F60, 999 999 au plus) si l'écran principal est le menu 2, libère la pioche et rend les commandes. | sûr, original |
| `void CMooGooMonkey_Update(Obj *o)` | `0x02150110` | Boucle de Moogoo Monkey : bouton quitter et confirmation, échange sans fil, puis machine à états +0x1C (0 à 23) du choix des joueurs au classement final. | sûr, original |
| `void CMooGooMonkey_UpdateLinkIcon(void *arg0, s32 arg1)` | `0x02151e28` | Toutes les 20 images (tout de suite si arg1 est non nul), relit la qualité de la liaison sans fil et change l'image de l'icône +0x24. | sûr |
| `void CMooGooMonkey_Start(u8 *arg0)` | `0x02151eb4` | Ouvre Moogoo Monkey : musique 0x29, niveau forcé à 4 (6 cartes spéciales), décors 0x305 et 0x306, plateau, bouton quitter et adversaires ordinateur au nom tiré au hasard. | sûr, original |
| `void *CMooGooMonkey_Ctor(void *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x021525f8` | Constructeur du menu Moogoo Monkey : arg1 = 1 active le mode sans fil avec arg2, arg3 = nombre de joueurs reliés (+0x20F). | sûr, original |
| `M2C_UNK **CMooGooActor_Dtor(M2C_UNK **arg0)` | `0x02152660` | Destructeur complet d'une icône de Moogoo Monkey (carte, singe ou fruit) : appelle le destructeur de base CActorSprite. | sûr, original |
| `M2C_UNK **CMooGooActor_DeletingDtor(M2C_UNK **arg0)` | `0x02152684` | Destructeur d'une icône de Moogoo Monkey avec suppression : destructeur de base CActorSprite puis libération de la mémoire. | sûr, original |
| `u8 *CExitButton_Dtor(u8 *obj)` | `0x021526b0` | Destructeur complet du bouton quitter de Moogoo Monkey : appelle le destructeur de base IActorStylus, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CExitButton_DeletingDtor(M2C_UNK **arg0)` | `0x021526e0` | Destructeur du bouton quitter de Moogoo Monkey avec suppression : destructeur de base IActorStylus puis libération de la mémoire. | sûr, original |
| `void CMooGooActor_Update(u8 *arg0)` | `0x02152718` | Mise à jour d'une icône de Moogoo Monkey : appelle la fonction propre à l'icône si +0x78 est rempli, puis CActorSprite_Update. | sûr, original |
| `void CExitButton_SetPressed(void *arg0, s32 arg1)` | `0x02152740` | Change l'aspect du bouton quitter : arg1 = 0 relâché ou 1 enfoncé, choisit l'image dans la table +0x90 et la palette +0x94. | sûr, original |
| `void CMooGooIntro_Dtor(M2C_UNK **arg0)` | `0x02152784` | Destructeur complet de l'écran des règles de Moogoo Monkey : remet seulement les tables virtuelles, sans libérer la mémoire. | sûr, original |
| `u8 *CMooGooIntro_DeletingDtor(u8 *obj)` | `0x021527a0` | Destructeur de l'écran des règles de Moogoo Monkey avec suppression : remet la table de base puis libère la mémoire. | sûr, original |
| `void CMooGooIntro_Stop(u8 *arg0)` | `0x021527d0` | Ferme l'écran des règles de Moogoo Monkey : détruit le bouton gardé en +0x24 et remet ce champ à zéro. | sûr, original |
| `void CMooGooIntro_Update(u8 *arg0)` | `0x02152808` | Si l'écran principal est le menu 2 et que le bouton +0x24 est touché, lance la partie de Moogoo Monkey (menu 0x16). | sûr, original |
| `void CMooGooIntro_Start(u8 *arg0)` | `0x02152884` | Affiche les règles de Moogoo Monkey (décor 0x1040, texte 0x6B3) et crée le bouton de départ seulement si l'écran principal est le menu 2. | sûr, original |
| `void *CMooGooIntro_Ctor(void *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x02152ac4` | Constructeur de l'écran des règles de Moogoo Monkey (menu 23) : arg1 à arg3 sont passés à CMenu, bouton +0x24 à zéro. | sûr, original |

### ov013

Ov013, 16 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `M2C_UNK **CActorScratch_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur complet d'une case à gratter : appelle le destructeur de base IActorStylus, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CActorScratch_DeletingDtor(M2C_UNK **arg0)` | `0x02149b64` | Destructeur d'une case à gratter avec suppression : destructeur de base IActorStylus puis libération de la mémoire. | sûr, original |
| `void CScratchPlayMenu_Dtor(M2C_UNK **arg0)` | `0x02149b90` | Destructeur complet du jeu à gratter : remet seulement les tables virtuelles, sans libérer la mémoire. | sûr, original |
| `u8 *CScratchPlayMenu_DeletingDtor(u8 *obj)` | `0x02149bac` | Destructeur du jeu à gratter avec suppression : remet la table virtuelle de base puis libère la mémoire. | sûr, original |
| `void CActorScratch_Update(FuncOv013_02149bdcObj *o)` | `0x02149bdc` | Mise à jour d'une case à gratter : à l'état 2, efface le reste en diagonale pendant 32 images puis déclare la case révélée au menu (+0x4AC). | sûr, original |
| `void CActorScratch_ErasePixels(FuncOv01302149D70Obj *o, s32 x, s32 y)` | `0x02149d70` | Efface un carré de 3 x 3 pixels autour du point écran arg1, arg2 ; sous 0x155 pixels restants sur 1024, la case passe à l'état 2 et se découvre seule. | sûr |
| `void CActorScratch_EraseStroke(Obj *o)` | `0x02149f1c` | Gratte tous les points du trait entre la position précédente du stylet (+0x90) et l'actuelle (+0x80), par pas d'un pixel. | sûr |
| `void CActorScratch_OnTouchMove(void *arg0)` | `0x0214a088` | Déplacement du stylet : gratte le trait si le point est dans la case et si elle est commencée (état 1), puis retient la position. | sûr, original |
| `void CActorScratch_OnTouchStart(void *arg0)` | `0x0214a100` | Début du grattage : refusé si une autre case est en cours (+0xDC et +0xDE du menu) ou si celle-ci est finie ; sinon passe à l'état 1 et gratte. | sûr, original |
| `void CScratchPlayMenu_CreateBoxes(Obj *o)` | `0x0214a1a4` | Crée les 8 cases du ticket : l'image cachée selon le symbole tiré, puis la couche à gratter de 32 x 32 pixels par-dessus. | sûr |
| `void CScratchPlayMenu_PlaceSymbol(s32 arg0, s32 arg1, s32 arg2)` | `0x0214a454` | Place 3 fois le symbole arg1 dans des cases libres au hasard ; si arg2 est non nul, remplit les cases restantes d'autres symboles. | sûr |
| `void CScratchPlayMenu_ShuffleSymbols(s32 arg0)` | `0x0214a530` | Vide les 8 cases, tire deux symboles différents (+0xC8 et +0xCC) et place chacun 3 fois : chaque ticket contient donc deux triplets gagnants. | sûr |
| `s32 CScratchPlayMenu_CheckResult(u8 *arg0)` | `0x0214a5ec` | Compte les symboles révélés : 3 identiques affiche le gain (texte 0x13D, renvoie 2) ; 5 cases sans triplet affiche la défaite (0x13E, renvoie 3). | sûr |
| `void CScratchPlayMenu_Stop(u8 *arg0)` | `0x0214a758` | Ferme le jeu à gratter : rend les commandes au joueur, libère le tampon +0xD4, vide les décors et détruit les acteurs de l'écran. | sûr, original |
| `void CScratchPlayMenu_Update(u8 *a)` | `0x0214a7e4` | Boucle du ticket : teste le résultat, montre la règle (0x13F) la première fois, ajoute le gain +0x10 à l'argent à la fermeture du message, puis revient au menu 0xC. | sûr, original |
| `void CScratchPlayMenu_Start(u8 *arg0)` | `0x0214a9f0` | Ouvre un ticket à gratter de type +8 (noms aux textes 0x13A à 0x13C) : charge son décor, mélange les symboles, crée les cases et le bouton de sortie. | sûr, original |

### ov017

Ov017, 12 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CVacuumMGMenu_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur complet du jeu de l'aspirateur : remet seulement les tables virtuelles, sans libérer la mémoire. | sûr, original |
| `u8 *CVacuumMGMenu_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur du jeu de l'aspirateur avec suppression : remet la table virtuelle de base puis libère la mémoire. | sûr, original |
| `void CVacuumMGMenu_Stop(u8 *arg0)` | `0x02149b8c` | Range l'aspirateur : arrête micro et sons, ajoute les gains +0x150 à l'argent et au compteur State+0x7C, puis prévient le joueur par le message 0x12. | sûr, original |
| `void CVacuumMGMenu_CollectObject(u8 *arg0)` | `0x02149d10` | Récupère l'objet aspiré : affiche son nom pendant 60 images, puis selon +0x168 ajoute son prix (1), salit l'écran (2) ou donne l'objet de poche 0x52 (3). | sûr |
| `void CVacuumMGMenu_UpdateCollect(u8 *arg0)` | `0x02149f7c` | Fait tomber dans le conduit l'objet choisi, joue les 19 images de l'animation de décor, puis appelle la récupération et remontre l'objet en bas à droite. | sûr |
| `void CVacuumMGMenu_UpdateObjects(Obj *o, u16 x, u16 y)` | `0x0214a354` | Fait tourner en spirale vers le centre (128, 83) les 10 objets aspirés, supprime ceux qui l'atteignent, et saisit au stylet (arg1, arg2) celui qui est touché. | sûr |
| `void CVacuumMGMenu_AddDust(u8 *arg0)` | `0x0214a7f0` | Salit l'écran : affiche le voile de poussière (fichier 0x2132) et l'icône +0x14C, ou épaissit le voile de 4 niveaux s'il est déjà là. | sûr |
| `void CVacuumMGMenu_ReleaseObject(Obj *o, u16 i)` | `0x0214a934` | Relâche l'objet arg1 tenu au stylet : recalcule rayon et angle depuis sa position et lui donne de nouvelles vitesses au hasard pour repartir en spirale. | sûr |
| `void CVacuumMGMenu_Update(Obj *o)` | `0x0214aca0` | Boucle de l'aspirateur : sortie, apparition de 5 objets au plus si +0x25 est actif, objets glissés dans le conduit et récompense (table data_ov017_0214c4ec), souffle et affichage des gains. | sûr, original |
| `void CVacuumMGMenu_UpdateMicBlow(u8 *p)` | `0x0214b36c` | Mesure le bruit du micro sur 8000 échantillons ; à partir de 0x44AA20, un souffle efface le voile de poussière par une animation de 5 décors (0x2133 à 0x2137). | sûr |
| `void CVacuumMGMenu_SpawnObject(Obj *o)` | `0x0214b7dc` | Crée un objet dans une case libre sur 10 : poussière 0x186 à 0x188 à 90 %, sinon objet au hasard ; les demandes 0x86C (souris) et 0x864 (objet perdu) changent ces chances. | sûr |
| `void CVacuumMGMenu_Start(u8 *arg0)` | `0x0214bea8` | Ouvre le jeu de l'aspirateur : décors 0x2106 et 0x211D, son 0x114, enregistrement continu du micro, icônes et textes de gain, 10 cases d'objets vides. | sûr, original |

### ov018

Ov018, 9 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CWatergunMGMenu_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur complet du menu du pistolet à eau : remet seulement les tables virtuelles, sans libérer la mémoire. | sûr, original |
| `u8 *CWatergunMGMenu_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur du menu du pistolet à eau avec suppression : remet la table virtuelle de base puis libère la mémoire. | sûr, original |
| `s32 Watergun_IsTargetable(void *arg0)` | `0x02149b8c` | Renvoie 1 si l'acteur arg0 peut être visé au pistolet à eau : interaction en +0x130, personnage (type 2) ou feu (objet 0x104). | sûr |
| `void CWatergunMGMenu_Stop(void)` | `0x02149bc8` | Range le pistolet à eau : oublie les touches, prévient le joueur par le message 0x11, vide les décors, détruit les icônes et coupe le mélange. | sûr, original |
| `void CWatergunMGMenu_ShowHelp(u8 *arg0, s32 arg1)` | `0x02149c7c` | Affiche une bulle d'aide contenant le texte arg1 (0x67D à 0x682) ; ne redessine rien si une bulle est déjà ouverte (+0x79). | sûr |
| `void CWatergunMGMenu_UpdateButtons(void *arg0)` | `0x02149e2c` | Tient enfoncé le bouton de tir pendant le jet (+0x35) et relâche les autres boutons à la fin de leur compteur de 5 images (+0x89 à +0x8C). | sûr |
| `void CWatergunMGMenu_PressButton(void *arg0, u32 arg1)` | `0x02149f9c` | Montre enfoncé le bouton arg1 pendant 5 images : 0 sortie, 1 tir, 2 remplissage, 3 cible, 4 aide (qui suit l'état +0x78). | sûr |
| `void CWatergunMGMenu_Update(Obj *o)` | `0x0214a0ac` | Boucle du pistolet à eau : pompe la pression (State+0x1C, 125 au plus), remplit l'eau (State+0x18, 100) près d'un point d'eau, tire avec A ou le bouton et affiche la cible. | sûr, original |
| `void CWatergunMGMenu_Start(u8 *arg0)` | `0x0214aec0` | Ouvre le menu du pistolet à eau : décors 0xAC5 à 0xAC7, jauges d'eau et de pression, 5 boutons à deux icônes, et message 0x1C au joueur pour partager +0x24. | sûr, original |
