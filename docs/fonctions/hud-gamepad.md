# Manette de jeu (écran du bas)

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

L'écran du bas pendant le jeu est `GPMenu` : un cœur (`GPMenu_CCore_...`) et cinq onglets, 0 interactions, 1 poches, 2 objectifs, 3 relations, 4 options. `GPMenu_CCore_SwitchTab` (`0x02067a34`) change d'onglet.

### Pour un mod

- **Changer un onglet** : ses fonctions sont `Open`, `Update`, `Close`, par exemple `GPMenu_CTabPockets_Update` (`0x0206d8bc`).
- **Cible courante** : l'onglet 0 fait tourner les objets proches (`GPMenu_CTabInteract_UpdateCarousel` (`0x02069654`)) ; `GPMenu_CTabInteract_HandleActionResult` (`0x0206b118`) traite l'action choisie.
- **Cacher la console** : préférez `nds.on_present`, qui dessine par-dessus, plutôt que d'empêcher le menu de vivre.

## Toutes les fonctions

125 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 125 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `s32 GPMenu_IsToolOwned(u8 *arg0)` | `0x02066728` | Renvoie 1 si l'outil arg0 est possédé : teste le bit (numéro +4) + 1 dans les drapeaux de State. | sûr |
| `void GPMenu_CCore_UpdateNearbyAlert(void *arg0)` | `0x020667e4` | Hors de l'onglet Interagir, fait clignoter le repère +0x5C (animation 0x8BB, son 0x169) quand une cible se trouve à 10 unités ou moins du joueur. | sûr |
| `void GPMenu_CCore_Resume(void *arg0)` | `0x020668cc` | Quitte la pause : relit l'horloge, remontre les acteurs gelés, retire le contrôleur d'attente du joueur, restaure la lumière et efface le bit 8 de data_027e0004. | sûr |
| `void GPMenu_CCore_Pause(u8 *arg0)` | `0x02066a44` | Met en pause : gèle et cache les acteurs, joue l'animation 0xAC du joueur, coupe le brouillard, affiche la fenêtre « Game Paused » (textes 0x16, 0x17) et passe +0x68 à 3. | sûr |
| `void GPMenu_CCore_OnVBlank(u8 *arg0)` | `0x02066c30` | Pendant le VBlank, alterne entre les deux plans de fond +0xC0 pour montrer sans déchirure l'image tournante chargée (+0x108, +0x109). | sûr, original |
| `void GPMenu_CCore_UpdateSpinTouch(Obj *o)` | `0x02066cac` | Permet de faire tourner au stylet l'image par défaut (zone x 0x4D-0x6F, y 0x2D-0x7E) ; au lâcher, garde un élan limité à plus ou moins 1.0. | sûr |
| `void GPMenu_CCore_UpdateSpin(Obj *o)` | `0x0206719c` | Fait tourner l'image par défaut : angle +0xE8, vitesse +0xEC ramenée à 0x80, puis charge en asynchrone la vue 0x1A3A à 0x1A59 dans le fond caché. | sûr |
| `void GPMenu_CCore_UpdatePortrait(Obj *o)` | `0x02067378` | Anime l'image de la cible : sortie puis entrée par défilement de la couche 3 en 4 images, et chargement de la nouvelle image entre les deux. | sûr |
| `void GPMenu_CCore_SetPortrait(u8 *arg0, u16 arg1, u16 arg2)` | `0x02067698` | Demande l'affichage de l'image arg1 avec la palette arg2 (fichiers rom.bin) ; 0xFFFF montre l'image tournante par défaut. | sûr |
| `void GPMenu_CCore_RemoveTarget(void *arg0)` | `0x02067980` | Retire l'acteur arg1 de la liste des cibles de l'onglet Interagir (+0x34) ; à appeler quand il disparaît ou n'est plus utilisable. | sûr |
| `void GPMenu_CCore_RefreshPockets(void *arg0)` | `0x02067990` | Si l'onglet Poches est ouvert (+0x64 = 1), recharge ses objets et annule la sélection, par exemple après avoir mangé. | sûr |
| `void GPMenu_CCore_TriggerFirstAction(void *arg0)` | `0x020679c0` | Si l'onglet Interagir est ouvert et verrouillé sur une cible (+0x6C = 1), relance la première action de cette cible. | sûr |
| `void GPMenu_CCore_RefreshTarget(void *arg0, s32 arg1)` | `0x02067a04` | Si l'onglet Interagir est ouvert, redessine le nom, l'image et les actions de l'acteur arg1 quand il est la cible courante. | sûr |
| `void GPMenu_CCore_SwitchTab(void *arg0, s32 arg1)` | `0x02067a34` | Passe à l'onglet arg1 (0 Interagir, 1 Poches, 2 Objectifs, 3 Relations, 4 Options) : ferme l'ancien et demande l'ouverture (+0x68 = 2) ; refusé si verrouillé. | sûr |
| `void GPMenu_CCore_Stop(u8 *arg0)` | `0x02067bbc` | Ferme le menu 12 : ferme l'onglet courant, détruit les 5 onglets et leurs boutons, tous les acteurs de l'écran, et remet les couches à zéro. | sûr, original |
| `void GPMenu_CCore_Update(Self *o)` | `0x02067cd4` | Boucle du menu tactile : ouvre ou met à jour l'onglet courant, anime téléphone et Ratarang, START met en pause et le bouton A revient à l'onglet Interagir. | sûr, original |
| `s32 GPMenu_IsRatarangTargetNear(void)` | `0x020681d4` | Renvoie 1 si un personnage visé par le Ratarang est proche du joueur (acteur de type 2, filtre 9) ; sert à animer le bouton. | probable |
| `s32 GPMenu_IsSpriteVisible(void *arg0)` | `0x02068274` | Renvoie 1 si le bit 0 (visible) des drapeaux +4 du sprite arg0 est actif. | sûr |
| `int GPMenu_TestFlagBit(int *arr, int bit)` | `0x0206828c` | Renvoie 1 si le bit numéro arg1 est actif dans le tableau de mots de 32 bits arg0 ; sert ici aux drapeaux de State. | sûr |
| `void GPMenu_ClearSpriteFlags(void *arg0, s32 arg1)` | `0x020682b0` | Efface les bits arg1 dans les drapeaux +4 du sprite arg0 (1 = visible, 0x10 = animation). | sûr |
| `void GPMenu_SetSpriteFlags(void *arg0, s32 arg1)` | `0x020682c4` | Active les bits arg1 dans les drapeaux +4 du sprite arg0 (1 = visible, 0x10 = animation). | sûr |
| `u8 GPMenu_HasCellPhone(void *arg0)` | `0x020682d4` | Renvoie l'octet +5 du téléphone (State+0x3035) : non nul quand le joueur possède le téléphone, ce qui affiche son bouton. | sûr |
| `u8 GPMenu_GetPhoneByte0(u8 *arg0)` | `0x020682dc` | Renvoie le premier octet du téléphone (State+0x3030) ; non nul, il lance l'animation 0x7A3 du bouton, probablement un message non lu. | à vérifier |
| `u8 GPMenu_HasPendingCall(void *arg0)` | `0x020682e4` | Renvoie l'octet +0x18E du téléphone (State+0x31BE) : non nul quand un appel attend ; toucher le bouton ouvre alors la conversation. | sûr |
| `void GPMenu_CCore_Start(Obj *o)` | `0x020682ec` | Crée le menu 12 : les 5 onglets, leurs boutons, le téléphone, le bouton Ratarang et les repères, charge les fonds selon la langue et ouvre l'onglet 0. | sûr, original |
| `void GPMenu_CTab_OnClick(void *arg0)` | `0x02068f14` | Clic sur un onglet : joue le son 0x16A si le menu n'est pas verrouillé et passe à l'onglet dont le numéro est en +0xA. | sûr, original |
| `void GPMenu_CCellPhoneButton_OnTouchStart(u8 *arg0)` | `0x02068f4c` | Toucher du téléphone : si le joueur est libre, ouvre l'appel en attente ou le menu du téléphone (menu 8) sur l'écran tactile. | sûr, original |
| `void GPMenu_CRatarangButton_OnTouchStart(u8 *arg0)` | `0x0206906c` | Toucher du bouton Ratarang : si le joueur est libre, joue le son 0x16F et ouvre le mini-jeu des bandits (menu 0x2A). | sûr, original |
| `void GPMenu_CTabInteract_UpdateTargetIcon(Obj *self, Item *it)` | `0x020691e8` | Place l'icône de la cible arg1 dans le bandeau (y 0xA7), la crée si besoin, la fait monter ou descendre à l'apparition et la cache hors du bandeau. | sûr |
| `Fx32 GPMenu_CTabInteract_GetTargetSpacing(void *self, Item *it)` | `0x02069550` | Renvoie la largeur prise par une cible dans le bandeau (0x22 pixels), réduite pendant son apparition ou sa disparition en 6 images. | sûr |
| `void GPMenu_CTabInteract_UpdateCarousel(Obj *self)` | `0x02069654` | Met à jour toutes les icônes de cibles, les 5 cases défilantes du bandeau et le cadre de la cible courante (+0x300). | sûr |
| `void GPMenu_CTabInteract_LayoutTargets(Obj *self)` | `0x020697bc` | Recentre la cible courante de 3 pixels par image, calcule la position des autres et retient les voisines dans +0x308 et +0x30C. | sûr |
| `void GPMenu_CTabInteract_RebuildTargets(Obj *self)` | `0x02069a28` | Reconstruit la liste des cibles (max 9) dans l'ordre des angles autour du joueur ; la plus proche de sa direction devient la cible courante. | sûr |
| `void GPMenu_CTabInteract_UpdateTargets(Obj *self)` | `0x02069d28` | Cherche les objets proches (18 unités) quand le joueur bouge ou au besoin, retire les cibles trop éloignées et met à jour le bandeau. | sûr |
| `void GPMenu_CTabInteract_UpdateActionButtons(Self *self)` | `0x0206a0b4` | Fait glisser les boutons d'action en 6 images puis écrit leurs textes, fournis par GetActionText de l'objet (4 actions au plus). | sûr |
| `void GPMenu_CTabInteract_ResetActions(void *arg0)` | `0x0206a288` | Efface les textes et boutons d'action puis relit le nombre d'actions de la cible et si chacune est permise (+0x94 du bouton). | sûr |
| `void GPMenu_CTabInteract_DrawTargetName(void *arg0)` | `0x0206a448` | Écrit le titre de l'onglet : « Interact » (0x72B) seul, ou avec le nom de la cible lu dans sa définition (+8). | sûr |
| `void GPMenu_CTabInteract_UpdateKeys(Self *o)` | `0x0206a564` | Gère les touches : A bloque le joueur et ouvre les actions, haut et bas choisissent une action, gauche et droite la cible, A lance l'action. | sûr |
| `void GPMenu_CInteractSelector_OnClick(void *arg0)` | `0x0206ac5c` | Clic sur une action : refusé si désactivée ou si le joueur est occupé, joue le son 0x159, appelle DoAction de la cible et traite le résultat. | sûr, original |
| `void GPMenu_CInteractSelector_OnTouchEnd(void *arg0)` | `0x0206ad60` | Fin du toucher sur une action : remet le bouton dans son aspect normal (palette 1). | sûr, original |
| `s32 GPMenu_CTabInteract_FindNextTarget(s32 arg0, u32 *arg1)` | `0x0206addc` | Cherche la cible active la plus proche dans la liste, en alternant avant et après le nœud arg1 ; renvoie 0 s'il n'y en a plus. | sûr |
| `void GPMenu_CTabInteract_RemoveTarget(void *arg0, s32 arg1)` | `0x0206ae6c` | Fait disparaître la cible liée à l'acteur arg1 en 6 images ; si c'était la cible courante, en choisit une autre et rafraîchit l'affichage. | sûr |
| `void GPMenu_CTabInteract_TriggerFirstAction(void *arg0)` | `0x0206af80` | Simule un clic sur le premier bouton d'action : appelle DoAction(0) de la cible et traite le résultat, si le joueur est disponible. | sûr |
| `void GPMenu_CTabInteract_RefreshTarget(void *arg0, s32 arg1)` | `0x0206b04c` | Si l'acteur arg1 est la cible courante, recharge son image, son nom et ses actions ; reporté (+0x31D) si une fenêtre est ouverte. | sûr |
| `void GPMenu_CTabInteract_HandleActionResult(u8 *arg0, u32 arg1, s32 arg2)` | `0x0206b118` | Applique le retour de DoAction (arg1) : 1 désactive l'action arg2, 2 verrouille tout, 3 retire la cible, 4 libère, 5 garde cette seule cible, 6 verrouille. | sûr |
| `void GPMenu_CTabInteract_Update(void *arg0)` | `0x0206b368` | Met à jour l'onglet Interagir : rafraîchissement en attente, réponse d'une fenêtre, cibles proches, touches et boutons d'action. | sûr, original |
| `void GPMenu_CTabInteract_Close(void *arg0)` | `0x0206b534` | Ferme l'onglet Interagir : détruit sprites et cibles, cache la couche 3 et rend les commandes au joueur si elles étaient bloquées. | sûr, original |
| `void GPMenu_CTabInteract_Open(Obj *o)` | `0x0206b6b0` | Ouvre l'onglet Interagir : crée le bandeau de 5 cases, le cadre, 4 boutons d'action et la file de 9 numéros d'icônes, puis affiche la cible. | sûr, original |
| `void GPMenu_CTabInteract_OnHide(void)` | `0x0206bb80` | Fonction vide : l'onglet Interagir ne fait rien à la destruction du menu. | sûr, original |
| `void GPMenu_CTabInteract_OnShow(void)` | `0x0206bb84` | Fonction vide : l'onglet Interagir ne prépare rien à la création du menu. | sûr, original |
| `void GPMenu_CTargetSelector_OnTouchStart(void *arg0)` | `0x0206bc04` | Toucher d'une icône de cible : la choisit comme cible courante, rafraîchit l'affichage et tourne le joueur vers elle. | sûr, original |
| `void GPMenu_CInteractSelector_OnTouchStart(void *arg0)` | `0x0206be10` | Début du toucher sur une action permise : montre le bouton enfoncé (palette 2) et joue le son 0x161. | sûr, original |
| `void GPMenu_CInteractSelector_OnTouchMove(u8 *arg0)` | `0x0206be9c` | Pendant le glissement, enfonce ou relâche le bouton d'action selon que le stylet est dans sa zone. | sûr, original |
| `void GPMenu_CActionButton_OnClick(u8 *arg0)` | `0x0206c0d4` | Clic dans l'onglet Poches : bouton 0 utilise l'objet choisi ou l'outil sélectionné si le joueur est libre, bouton 1 se débarrasse de l'objet choisi. | sûr, original |
| `void GPMenu_CToolButton_OnTouchEnd(void *arg0)` | `0x0206c1f0` | Fin du glissement d'un outil : si l'outil est possédé, traite son dépôt sur le bouton d'utilisation. | sûr, original |
| `void GPMenu_CToolButton_OnTouchMove(u8 *arg0)` | `0x0206c234` | Déplace l'icône d'un outil possédé avec le stylet et met à jour le bouton d'utilisation. | sûr, original |
| `void GPMenu_CToolButton_OnTouchStart(void *arg0)` | `0x0206c2bc` | Toucher d'un outil : joue le son 0x16A, retient l'écart avec le stylet (+0x94, +0x98) et sélectionne l'outil. | sûr, original |
| `void GPMenu_CPocketButton_OnTouchEnd(void *arg0)` | `0x0206c324` | Fin du glissement d'un objet de poche visible : traite son dépôt sur un des deux boutons d'action. | sûr, original |
| `void GPMenu_CPocketButton_OnTouchMove(void *arg0)` | `0x0206c358` | Déplace l'icône d'un objet de poche avec le stylet et met à jour les deux boutons d'action. | sûr, original |
| `void GPMenu_CPocketButton_OnTouchStart(u8 *arg0)` | `0x0206c3c4` | Toucher d'un objet de poche : joue le son 0x16A, retient l'écart avec le stylet et sélectionne l'objet. | sûr, original |
| `void GPMenu_CTabPockets_LoadItems(O *o)` | `0x0206c444` | Recrée les 6 cases de l'onglet Poches depuis la liste State+0x28 (nombre en State+0x215C) : objet, définition et icône. | sûr |
| `void GPMenu_CTabPockets_Refresh(void *arg0)` | `0x0206c5bc` | Recharge les objets de poche, annule la sélection (+0x74 = -1), efface les textes et remet les deux boutons d'action au repos. | sûr |
| `void GPMenu_CTabPockets_DiscardItem(void *arg0)` | `0x0206c73c` | Retire de la poche l'objet choisi (+0x74) puis rafraîchit l'onglet ; refusé si l'objet +8 ou sa définition +0x10 est négatif. | sûr |
| `void GPMenu_CTabPockets_SelectCountable(u8 *arg0, s32 arg1)` | `0x0206c7a4` | Affiche le nom (texte 0x482 + arg1) et la description (0x34D + arg1) d'un objet compté : barres, plaques, calebasses, pièces de vaisseau. | sûr |
| `void GPMenu_CTabPockets_ReleaseTool(Obj *o)` | `0x0206ca24` | Outil lâché : si le bouton d'utilisation est à 16 pixels ou moins et le joueur libre, lance l'outil, puis remet l'icône à sa place. | sûr |
| `void GPMenu_CTabPockets_DragTool(Obj *o)` | `0x0206cbf4` | Pendant le glissement d'un outil, allume le bouton d'utilisation quand l'icône est à 16 pixels ou moins et l'outil utilisable. | sûr |
| `void GPMenu_CTabPockets_SelectTool(Obj *o, s32 idx)` | `0x0206cd70` | Sélectionne l'outil arg1 (0 à 2) : affiche son nom (texte 0x7B0 + arg1), sa description (0x7B4 + arg1) et le cadre de sélection. | sûr |
| `void GPMenu_CTabPockets_ReleaseItem(Obj *o)` | `0x0206d07c` | Objet de poche lâché : près du bouton 0 l'utilise (son 0x175), près du bouton 1 s'en débarrasse (son 0x164), sinon le remet à sa place. | sûr |
| `void GPMenu_CTabPockets_DragItem(Obj *o)` | `0x0206d438` | Pendant le glissement d'un objet de poche, allume le bouton d'utilisation ou celui de rejet s'il est à 16 pixels ou moins et permis. | sûr |
| `void GPMenu_CTabPockets_SelectItem(Obj *o, s32 idx)` | `0x0206d6e0` | Sélectionne la case arg1 de la poche : affiche le nom de l'objet, sa description (texte numéro d'objet + 0x336) et le cadre. | sûr |
| `void GPMenu_CTabPockets_Update(void *arg0)` | `0x0206d8bc` | Met à jour l'onglet Poches : montre la couche 3 et recharge les objets quand la poche a changé (drapeau State+0x2159). | sûr, original |
| `void GPMenu_CTabPockets_Close(void *arg0)` | `0x0206d914` | Ferme l'onglet Poches : détruit objets, icônes, compteurs, outils et boutons, puis cache la couche 3. | sûr, original |
| `void GPMenu_CTabPockets_Open(Obj *o)` | `0x0206da38` | Ouvre l'onglet Poches : crée 6 cases d'objets, 2 boutons d'action, 4 compteurs (State+0x24, police réduite dès 250) et 3 outils. | sûr, original |
| `s32 GPMenu_CActionButton_GetImageIndex(void *arg0)` | `0x0206e2c8` | Renvoie l'indice de l'image au repos du bouton dans la table gActionButtonImages (0x0211f8f0) : numéro du bouton (+0xA) x 2 + 2. | sûr |
| `u16 GPMenu_GetButtonIndex(void *arg0)` | `0x0206e2fc` | Renvoie le numéro du bouton (u16 en +0xA), donné à la création du sprite tactile. | sûr |
| `void GPMenu_SetSpriteVisible(void *arg0, s32 arg1)` | `0x0206e304` | Montre (arg1 différent de 0) ou cache le sprite arg0 par le bit 0 de ses drapeaux +4. | sûr |
| `void GPMenu_CTabPockets_OnHide(void)` | `0x0206e324` | Fonction vide : l'onglet Poches ne fait rien à la destruction du menu. | sûr, original |
| `void GPMenu_CTabPockets_OnShow(void *arg0)` | `0x0206e328` | Prépare à la création du menu le réglage de fond +0xD0 de l'onglet Poches, à partir des blocs vidéo réservés par le menu (+0xC0). | sûr, original |
| `void GPMenu_CCountableButton_OnTouchStart(void *arg0)` | `0x0206e420` | Toucher d'un objet compté : joue le son 0x16A et affiche son nom et sa description. | sûr, original |
| `void GPMenu_CArrowButton_OnTouchEnd(M2C_UNK arg0)` | `0x0206e4e4` | Fin du toucher d'une flèche de l'onglet Objectifs : remet son image normale (0). | sûr, original |
| `void GPMenu_CArrowButton_OnTouchMove(u8 *arg0)` | `0x0206e4f4` | Flèche de l'onglet Objectifs maintenue : répète le déplacement de la sélection toutes les 4 images environ tant que le stylet est dessus. | sûr, original |
| `void GPMenu_CArrowButton_OnTouchStart(void *arg0)` | `0x0206e584` | Toucher d'une flèche de l'onglet Objectifs : image enfoncée, déplace la sélection d'un cran et attend 10 images avant la répétition. | sûr, original |
| `void GPMenu_CTabGoals_ScrollToSelection(u8 *arg0)` | `0x0206e5b0` | Fait défiler la liste des objectifs (7 lignes visibles) pour montrer l'entrée choisie +0x514 et affiche ou cache les flèches. | sûr |
| `void GPMenu_CTabGoals_DrawSelection(u8 *o)` | `0x0206e6e4` | Surligne l'objectif choisi et montre son icône : celle de l'objectif d'histoire ou le portrait du personnage qui a donné la demande. | sûr |
| `void GPMenu_CTabGoals_DrawEntry(u8 *o, s32 idx)` | `0x0206e8d4` | Écrit l'entrée arg1 de la liste avec sa puce : texte d'objectif d'histoire (0x65B + numéro) ou demande avec personnage, lieu, date et objet. | sûr |
| `void GPMenu_CTabGoals_RebuildList(Obj *o)` | `0x0206eb9c` | Reconstruit la liste : objectifs d'histoire ouverts (34 au plus) puis 10 demandes de State+0x2BE8 (0x4C octets), calcule les lignes et redessine. | sûr |
| `void GPMenu_CTabGoals_CreateHotelScore(void *arg0)` | `0x0206f0f0` | Si le drapeau 0x11 est actif, crée les textes du score de l'hôtel : « Score: @1% » et un message selon que le score vaut 100 ou non. | sûr |
| `void GPMenu_CTabGoals_SelectAtY(s32 arg0, s32 arg1)` | `0x0206f200` | Choisit l'objectif placé à la hauteur arg1 en pixels dans la liste (16 pixels par ligne) et redessine la sélection. | sûr |
| `void GPMenu_CTabGoals_MoveSelection(void *arg0, s32 arg1)` | `0x0206f24c` | Déplace la sélection des objectifs d'un cran, arg1 = 0 vers le haut, sinon vers le bas, en restant dans la liste. | sûr |
| `void GPMenu_CTabGoals_Update(u8 *arg0)` | `0x0206f2bc` | Met à jour l'onglet Objectifs : reconstruit la liste si elle a changé (State+0x2EE4) et anime le défilement de 4 pixels par image. | sûr, original |
| `void GPMenu_CTabGoals_Close(void *arg0)` | `0x0206f3dc` | Ferme l'onglet Objectifs : détruit textes, icône, flèches et zone tactile, libère le fichier 0xE4D et remet les couches 1 et 3. | sûr, original |
| `void GPMenu_CTabGoals_Open(Obj *arg0)` | `0x0206f530` | Ouvre l'onglet Objectifs : titre 0x72D, score de l'hôtel, fonds 0xE4C et 0xE4D, icône, deux flèches et zone tactile de la liste. | sûr, original |
| `void GPMenu_CTabGoals_OnHide(void)` | `0x0206fa90` | Fonction vide : l'onglet Objectifs ne fait rien à la destruction du menu. | sûr, original |
| `void GPMenu_CTabGoals_OnShow(void)` | `0x0206fa94` | Fonction vide : l'onglet Objectifs ne prépare rien à la création du menu. | sûr, original |
| `void GPMenu_CListButton_OnTouchStart(void **arg0)` | `0x0206fae8` | Début du toucher dans la liste des objectifs : appelle le même traitement que le glissement, donc choisit la ligne touchée. | sûr, original |
| `void GPMenu_CListButton_OnTouchMove(void *arg0)` | `0x0206fb08` | Choisit l'objectif placé sous le stylet quand celui-ci est dans la zone de la liste. | sûr, original |
| `void GPMenu_CButtonArrow_OnTouchEnd(M2C_UNK arg0)` | `0x0206fbf8` | Fin du toucher d'une flèche de l'onglet Relations : remet son image normale (0). | sûr, original |
| `void GPMenu_CButtonArrow_OnTouchMove(u8 *arg0)` | `0x0206fc08` | Flèche de l'onglet Relations maintenue : change de personnage toutes les 4 images environ avec le son 0x161. | sûr, original |
| `void GPMenu_CButtonArrow_OnTouchStart(u8 *obj)` | `0x0206fcf4` | Toucher d'une flèche de l'onglet Relations : passe au personnage précédent ou suivant et attend 10 images avant la répétition. | sûr, original |
| `void GPMenu_CTabRelations_ShowNpc(void *arg0)` | `0x0206fd90` | Affiche le personnage choisi (+0x24) : image, humeur (texte 0xB8 + octet +0x1A), relation (0xC0 + humeur x 7 + octet +0x1B), nom, description et bouton secret. | sûr |
| `void GPMenu_CTabRelations_UpdatePortraits(Obj *o)` | `0x0206ffbc` | Fait tourner les 4 portraits visibles selon la sélection, charge l'icône du personnage qui entre et place le cadre de sélection. | sûr |
| `void GPMenu_CTabRelations_Update(void *arg0)` | `0x020700f8` | Met à jour l'onglet Relations : le bouton secret ouvre la fenêtre « Secret Info! » (texte 0x19E + personnage) et note le secret comme lu. | sûr, original |
| `void GPMenu_CTabRelations_Close(void *arg0)` | `0x020701f0` | Ferme l'onglet Relations : détruit portraits, flèches, cadre et bouton secret, arrête l'animation de palette et libère le fichier 0x1C1B. | sûr, original |
| `void GPMenu_CTabRelations_Open(Obj *o)` | `0x020702e8` | Ouvre l'onglet Relations : liste les personnages rencontrés (bit 0 de +0x14 dans State+0x21DC, 24 au plus) et crée portraits, flèches et bouton secret. | sûr, original |
| `void GPMenu_CTabRelations_OnHide(void)` | `0x020708e0` | Fonction vide : l'onglet Relations ne fait rien à la destruction du menu. | sûr, original |
| `void GPMenu_CTabRelations_OnShow(void)` | `0x020708e4` | Fonction vide : l'onglet Relations ne prépare rien à la création du menu. | sûr, original |
| `void GPMenu_CNPCButton_OnTouchStart(s32 arg0)` | `0x0207090c` | Toucher d'un portrait de l'onglet Relations : joue le son 0x159 et affiche la fiche de ce personnage. | sûr, original |
| `void GPMenu_CSoundSlider_OnTouchEnd(u8 *arg0)` | `0x02070a3c` | Curseur de volume lâché : arrondit la valeur à un cran entier et l'applique à la musique (curseur 0) ou aux effets (curseur 1). | sûr, original |
| `void GPMenu_CSoundSlider_OnTouchStart(void *arg0)` | `0x02070b54` | Toucher d'un curseur de volume : joue le son 0x159 et montre la poignée enfoncée (palette 2). | sûr, original |
| `void GPMenu_CSoundSlider_Update(u8 *arg0)` | `0x02070bac` | Met à jour le curseur de volume et donne sa position comme point cible (+0x58) au sprite de la poignée. | sûr, original |
| `void GPMenu_CSoundSlider_SetPressed(void *arg0, u8 arg1)` | `0x02070be8` | Change l'aspect de la poignée du curseur : arg1 = 1 enfoncée, 0 normale (palette arg1 + 1, table gSoundSliderImages (0x0211f97c)). | sûr |
| `void GPMenu_CTabOptions_Update(u8 *arg0)` | `0x02070c44` | Traite l'onglet Options : sauvegarder (menu 0x1A), quitter (confirmation 0x41 puis écran titre 0x18) et allumer ou éteindre le rétroéclairage. | sûr, original |
| `void GPMenu_CTabOptions_Close(void *arg0)` | `0x02070dcc` | Ferme l'onglet Options : détruit les deux curseurs de volume et les trois boutons. | sûr, original |
| `void GPMenu_CTabOptions_Open(Obj *o)` | `0x02070e58` | Ouvre l'onglet Options : textes, curseurs musique et effets (State+0x2F70, +0x2F74), boutons sauvegarder, quitter et rétroéclairage. | sûr, original |
| `void GPMenu_CTabOptions_OnHide(void)` | `0x020714a4` | Fonction vide : l'onglet Options ne fait rien à la destruction du menu. | sûr, original |
| `void GPMenu_CTabOptions_OnShow(void)` | `0x020714a8` | Fonction vide : l'onglet Options ne prépare rien à la création du menu. | sûr, original |
| `void CHudDisplay_ShowNotification(u8 *arg0, s32 arg1, s32 arg2)` | `0x02071e44` | Fait descendre un bandeau avec le texte arg1, où @1 est remplacé par le texte arg2, pendant 120 images ; ignoré si un bandeau est déjà visible. | sûr |
| `void CHudDisplay_HideNotification(void *arg0)` | `0x0207202c` | Efface tout de suite le bandeau de message de la couche 1 s'il est visible (+0x1C). | sûr |
| `void CHudDisplay_Update(Obj *p)` | `0x02072060` | Dessine la barre du bas de l'écran : heure, argent (State+0x2F60), libellé « Sanity: » (0x975) et jauge, puis referme le bandeau de message. | sûr, original |
| `void CHudDisplay_Init(u8 *arg0)` | `0x02072310` | Prépare l'affichage à l'entrée d'une salle : couche 2, image 0x101E, longueur maximale de la jauge, puis premier dessin. | sûr |
| `M2C_UNK **CHudDisplay_BaseDtor(M2C_UNK **arg0)` | `0x02072484` | Destructeur de l'affichage du jeu : efface les deux lignes du bas de la couche 2 (lignes de tuiles 0x16 et 0x17). | sûr, original |
| `void CHudDisplay_Ctor(void *arg0)` | `0x020724cc` | Construit l'affichage du jeu : image 0x101E, position de tuile 0x57, ligne 0x16, jauge de longueur 6. | sûr, original |
| `void CMoodMeter_Draw(Obj *p)` | `0x02072530` | Dessine la jauge tuile par tuile : bouts, partie pleine et partie vide selon la valeur +0x10 et la longueur +0x18, à la ligne +9. | sûr |
| `void CMoodMeter_Update(u8 *arg0)` | `0x02072c18` | Fait glisser la valeur affichée +0x10 vers la cible +0xC de 2 points par image et redessine la jauge si elle a changé. | sûr, original |
| `void CMoodMeter_SetRatio(Obj *o, Fx32 a, s32 flag)` | `0x02072d00` | Règle la jauge à la fraction arg1 (0 à 0x1000) de sa longueur maximale +0x14 ; arg2 = 0 l'applique sans animation. | sûr |
