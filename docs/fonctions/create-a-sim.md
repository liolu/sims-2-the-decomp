# Création du Sim

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

`CCreateASim_Start` (`0x0214b454`) ouvre l'écran, avec une page par sujet (nom, cheveux, visage, vêtements, confirmation). L'apparence tient dans 0x24 octets : à acteur + 0x220 pendant le jeu, et à State+0x47AC dans la sauvegarde. `State_SetPlayerLook` (`0x020654dc`) la range.

### Pour un mod

- **Peau, cheveux, vêtements** : `CCreateASim_SetSkinTone` (`0x0214a448`), `CCreateASim_SetHairStyle` (`0x0214a3c0`), `CCreateASim_SetTopTexture` (`0x0214a2d0`)...
- **Vêtements disponibles** : table `gWardrobe (0x0215017c)` (six catégories par sexe). Elle est dans l'overlay `ov003` : elle n'est en mémoire que pendant cet écran.
- **Tenues spéciales** : `CCreateASim_SetSpecialOutfit` (`0x0214a464`) ; deux tenues se débloquent avec les bits 0x20000 et 0x40000 du premier mot de State.

## Toutes les fonctions

145 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [ov003](#ov003).

### main

Module principal, toujours chargé, 58 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CActorHero_LoadPartPalette(Func0200dc20Obj *o, s32 sel, u16 id)` | `0x0200dc20` | Charge la palette d'une partie du Sim joueur ; arg de 0 à 8 choisit cheveux, visage, peau ou l'une des couleurs du haut et du bas. | sûr |
| `s32 CActorHero_GetPartVariant(u8 *arg0, s32 arg1)` | `0x0200df7c` | Renvoie la variante affichée d'une partie du corps (nœud visible en +0x23C moins nœud de base) : 0 cheveux, 1 haut, 2 bas, 3 tête. | sûr |
| `void CActorHero_InitDefaultLook(s32 arg0, Obj *o)` | `0x0200dfd0` | Remplit la structure d'apparence arg1 (0x24 octets) avec les textures, couleurs et nœuds par défaut du héros arg0, femme (0x39) ou homme (0x3A). | sûr |
| `u8 CActorHero_GetPartBaseNode(s32 arg0)` | `0x0200e168` | Renvoie le premier nœud du modèle pour une partie, lu dans gHeroPartBaseNodes (0x0212fbb8) : 1 cheveux, 0xE torse, 0xA jambes, 9 tête. | sûr |
| `void CActorHero_LoadHairTexture(u8 *arg0)` | `0x0200e1e8` | Charge la texture correspondant à la coiffure choisie du Sim joueur et la pose sur son modèle. | sûr |
| `u16 CActorHero_GetBottomTexture(void *arg0)` | `0x0200e2c0` | Renvoie le fichier de texture du bas des vêtements du Sim joueur (+0x224). | sûr |
| `void CActorHero_SetBottomTexture(void *arg0, u16 arg1, s32 arg2)` | `0x0200e2cc` | Change la texture du bas des vêtements (+0x224, texture 2 du modèle) ; arg2 force le rechargement même sans changement. | sûr |
| `u16 CActorHero_GetTopTexture(void *arg0)` | `0x0200e330` | Renvoie le fichier de texture du haut des vêtements du Sim joueur (+0x222). | sûr |
| `void CActorHero_SetTopTexture(void *arg0, u16 arg1, s32 arg2)` | `0x0200e33c` | Change la texture du haut des vêtements (+0x222, texture 3 du modèle) ; arg2 force le rechargement même sans changement. | sûr |
| `u16 CActorHero_GetFaceTexture(void *arg0)` | `0x0200e3a0` | Renvoie le fichier de texture du visage du Sim joueur (+0x220). | sûr |
| `void CActorHero_SetFaceTexture(void *arg0, u16 arg1, s32 arg2)` | `0x0200e3ac` | Change la texture du visage du Sim joueur (+0x220) ; arg2 force le rechargement même sans changement. | sûr |
| `u16 CActorHero_GetHairAccessoryColor(void *arg0)` | `0x0200e410` | Renvoie la couleur secondaire de la page Cheveux (+0x230), probablement celle de l'accessoire. | probable |
| `u16 CActorHero_GetBottomColorC(void *arg0)` | `0x0200e41c` | Renvoie la troisième couleur du bas des vêtements du Sim joueur (+0x22E). | sûr |
| `u16 CActorHero_GetTopColorB(void *arg0)` | `0x0200e428` | Renvoie la deuxième couleur du haut des vêtements du Sim joueur (+0x22C). | sûr |
| `u16 CActorHero_GetBottomColorB(void *arg0)` | `0x0200e434` | Renvoie la deuxième couleur du bas des vêtements du Sim joueur (+0x22A). | sûr |
| `void CActorHero_SetHairAccessoryColor(void *arg0, u16 arg1, s32 arg2)` | `0x0200e440` | Change la couleur secondaire de la page Cheveux (+0x230) et recharge la palette 8 ; arg2 force la mise à jour. | probable |
| `void CActorHero_SetBottomColorC(void *arg0, u16 arg1, s32 arg2)` | `0x0200e518` | Change la troisième couleur du bas des vêtements (+0x22E) et recharge la palette 7 ; arg2 force la mise à jour. | sûr |
| `void CActorHero_SetTopColorB(void *arg0, u16 arg1, s32 arg2)` | `0x0200e5f0` | Change la deuxième couleur du haut des vêtements (+0x22C) et recharge la palette 6 ; arg2 force la mise à jour. | sûr |
| `void CActorHero_SetBottomColorB(void *arg0, u16 arg1, s32 arg2)` | `0x0200e6c8` | Change la deuxième couleur du bas des vêtements (+0x22A) et recharge la palette 5 ; arg2 force la mise à jour. | sûr |
| `u16 CActorHero_GetBottomColorA(void *arg0)` | `0x0200e7a0` | Renvoie la première couleur du bas des vêtements du Sim joueur (+0x228). | sûr |
| `void CActorHero_SetBottomColorA(Obj *o, u32 v, s32 force)` | `0x0200e7ac` | Change la première couleur du bas des vêtements (+0x228) et recharge la palette 4 ; arg2 force la mise à jour. | sûr |
| `u16 CActorHero_GetTopColorA(void *arg0)` | `0x0200e86c` | Renvoie la première couleur du haut des vêtements du Sim joueur (+0x226). | sûr |
| `void CActorHero_SetTopColorA(void *arg0, u16 arg1, s32 arg2)` | `0x0200e878` | Change la première couleur du haut des vêtements (+0x226) et recharge la palette 3 ; arg2 force la mise à jour. | sûr |
| `u16 CActorHero_GetTemporaryTan(void *arg0)` | `0x0200e938` | Renvoie le bronzage temporaire du Sim joueur (+0x234) ; 0xFFFF signifie aucun. | sûr |
| `u16 CActorHero_GetSkinTone(void *arg0)` | `0x0200e944` | Renvoie le teint de peau choisi pour le Sim joueur (+0x232). | sûr |
| `void CActorHero_SetTemporaryTan(void *arg0, u16 arg1, s32 arg2)` | `0x0200e950` | Applique un bronzage temporaire (+0x234, 0xFFFF = aucun) qui remplace le teint normal, avec les palettes des fichiers 0x796 à 0x798. | sûr |
| `void CActorHero_SetSkinTone(void *arg0, u16 arg1, s32 arg2)` | `0x0200e9d0` | Change le teint de peau du Sim joueur (+0x232) et recharge sa palette depuis le fichier 0x796 ; arg2 force la mise à jour. | sûr |
| `u16 CActorHero_GetHairColor(void *arg0)` | `0x0200ea1c` | Renvoie la couleur de cheveux du Sim joueur (+0x236). | sûr |
| `void CActorHero_SetHairColor(void *arg0, u16 arg1, s32 arg2)` | `0x0200ea28` | Change la couleur de cheveux du Sim joueur (+0x236) et recharge sa palette depuis le fichier 0x607 ; arg2 force la mise à jour. | sûr |
| `void CActorHero_ApplyLook(void *arg0, void *arg1)` | `0x0200ea74` | Copie une structure d'apparence de 0x24 octets dans le Sim joueur (+0x220) puis rafraîchit modèle, textures et palettes. | sûr |
| `void CActorHero_RefreshLook(Obj *o)` | `0x0200eb18` | Recharge toute l'apparence du Sim joueur : nœuds visibles, textures du visage, du haut et du bas, teint et toutes les couleurs. | sûr |
| `u8 CActorHero_GetSpecialOutfit(void *arg0)` | `0x0200f1c4` | Renvoie la tenue spéciale portée par le Sim joueur (+0x240) : 0 aucune, 1 ou 2. | sûr |
| `void CActorHero_WearSpecialOutfitMale(Obj *o, s32 mode)` | `0x0200f1cc` | Habille le Sim homme (id différent de 0x39) avec la tenue spéciale 1 ou 2 : nœuds, textures et palettes dédiés. | sûr |
| `void CActorHero_WearSpecialOutfitFemale(Obj *o, s32 mode)` | `0x0200f6b4` | Habille le Sim femme (id 0x39) avec la tenue spéciale 1 ou 2 : nœuds, textures et palettes dédiés. | sûr |
| `void CActorHero_SetSpecialOutfit(void *arg0, s32 arg1)` | `0x0200fab0` | Fait porter une tenue spéciale au Sim joueur en choisissant la version femme (id 0x39) ou homme. | sûr |
| `void CActorHero_SetPartNode(s32 arg0, s32 arg1, s8 arg2)` | `0x0200fae4` | Affiche le nœud arg2 du modèle pour la partie arg1 (cheveux, haut, bas, tête) et cache l'ancien, mémorisé en +0x23C. | sûr |
| `M2C_UNK **CDresserController_Dtor(M2C_UNK **arg0)` | `0x0202c6fc` | Destructeur complet du contrôleur de l'armoire : détruit ses paramètres (+0x18) et la base CController, sans libérer la mémoire. | sûr, original |
| `u8 **CDresserController_DeletingDtor(u8 **arg0)` | `0x0202c72c` | Destructeur du contrôleur de l'armoire avec suppression : détruit ses paramètres et la base CController, puis libère la mémoire. | sûr, original |
| `s32 CDresserController_GetParams(s32 arg0)` | `0x0202c764` | Renvoie l'adresse des paramètres du contrôleur de l'armoire, rangés en +0x18. | sûr, original |
| `s32 CDresserController_StartUse(u8 *arg0, u8 *obj)` | `0x0202c76c` | Empile la séquence de l'armoire arg0 pour le Sim arg1 : approche, ouverture 0x87, geste 0x52, message 0x32 (menu de tenue), fermeture 0x88. | sûr |
| `s32 CDresserController_OnMessage(void *arg0, s32 arg1, M2C_UNK arg2)` | `0x0202c9e8` | 10 : utilise l'armoire ; 0x20 : joue l'animation arg2 ; 0x32 : pour les armoires 0x96 à 0x9F, ouvre Create-a-Sim (menus 9 et 10, page 7). | sûr, original |
| `void CDresserController_Update(void)` | `0x0202caf4` | Mise à jour vide : le contrôleur de l'armoire n'agit que sur réception de messages ou à l'activation. | sûr, original |
| `void CDresserController_SetParams(s32 arg0)` | `0x0202caf8` | Copie dans le contrôleur de l'armoire (+0x18) les paramètres communs : animation, donnée, rappel de fin et type. | sûr, original |
| `void *CDresserController_Ctor(void *arg0, void *arg1)` | `0x0202cb08` | Constructeur du contrôleur de l'armoire : type 25 (0x19), puis copie des paramètres reçus par SetParams. | sûr |
| `s32 CDresserControllerParams_Ctor(s32 arg0)` | `0x0202cb68` | Prépare les paramètres du contrôleur de l'armoire : type 25 (0x19), aucun champ propre. | sûr |
| `void Clothing_LoadFromSave(M2C_UNK arg0)` | `0x0205eb50` | Relit depuis la sauvegarde 7 octets de garde-robe (State+0xC) : les choix des 6 types de tenue et le type porté (+6). | sûr |
| `void Clothing_WriteToSave(M2C_UNK arg0)` | `0x0205eb60` | Écrit dans la sauvegarde 7 octets de garde-robe (State+0xC) : les choix des 6 types de tenue et le type porté (+6). | sûr |
| `void Clothing_SetCurrentType(void *arg0, u8 arg1, u8 arg2)` | `0x0205eb70` | Note le type de tenue porté arg1 en +6 (l'ancien va en +7) et, pour le type 2, la tenue spéciale arg2 en +8 ; ne change pas l'apparence. | sûr |
| `void Clothing_ChangeTo(u8 *arg0, s32 arg1)` | `0x0205ebb0` | Change la tenue du joueur pour le type arg1 (0 à 5) : applique le choix enregistré, garde ou remet la tenue spéciale (type 2 seulement) et copie le look dans State+0x47AC. | sûr |
| `void *Clothing_Ctor(void *arg0)` | `0x0205ede8` | Met à zéro la garde-robe (State+0xC) : 6 choix, type porté 0, type précédent 6 (aucun). | sûr |
| `void State_SetPlayerLook(u8 *arg0, u8 *arg1)` | `0x020654dc` | Copie l'apparence du Sim joueur arg1 (0x26 octets) dans State+0x47AC et met le bit 1 de State+0 (Sim créé). | sûr |
| `M2C_UNK **CInteractablePainting_Dtor(M2C_UNK **arg0)` | `0x02093c3c` | Destructeur complet de l'interaction pour un tableau (CInteractablePainting) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractablePainting_DeletingDtor(M2C_UNK **arg0)` | `0x02093c60` | Destructeur de l'interaction pour un tableau (CInteractablePainting) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractablePainting_KeepAsFavorite(Obj *o)` | `0x02093c8c` | Garde ce tableau comme favori : remplace l'ancien objet 0x16 (poche ou pièce), copie l'image dans gPaintings (0x0213e710)[5], vide le chevalet et met l'objet 0x16 en poche. Renvoie 4, ou 0 si poches pleines. | sûr |
| `s32 CInteractablePainting_OnStylusTap(M2C_UNK arg0)` | `0x02093ecc` | Garde le tableau comme favori ; si un favori existe déjà, attend que la confirmation Game +0xC vaille 1, probablement la réponse « oui » du message. | probable, original |
| `s32 CInteractablePainting_DoAction(void *arg0, s32 arg1)` | `0x02093f2c` | Tableau : toile vierge = peindre ; sinon 0x26 le jette (message 8) et 0x27 le garde comme favori, après confirmation (message 0x989) si un favori existe déjà. | sûr, original |
| `M2C_UNK *CInteractablePainting_GetDefinition(void *arg0)` | `0x020940dc` | Renvoie la définition du tableau dans gPaintingDefinitions (0x02124790) : toile vierge, ou qualité lue dans les bits 3 et plus du drapeau +0x300 du tableau. | sûr, original |
| `void CInteractablePainting_Ctor(u8 *arg0, s32 arg1, s32 arg2)` | `0x0209410c` | Crée l'interaction du tableau arg2 (données gPaintings (0x0213e710), 0x302 octets chacun) : jeter et garder s'il est peint, sinon peindre (0x25). | sûr, original |

### ov003

Création du Sim, 87 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CCreateASim_Main_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur simple de CCreateASim_Main, menu vide de l'autre écran pendant la création de Sim ; remet la table virtuelle de CMenu. | sûr, original |
| `u8 *CCreateASim_Main_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur avec suppression de CCreateASim_Main : remet la table virtuelle de CMenu puis libère la mémoire. | sûr, original |
| `void CCreateASim_UpdateIdleAnim(u8 *arg0)` | `0x02149b8c` | Joue de temps en temps sur le Sim affiché une animation tirée de dix possibles (gCreateASimIdleAnims (0x02150978)), après au moins 350 images, puis revient à l'animation 0. | sûr |
| `void CCreateASim_UpdateCameraZoom(Self *o)` | `0x02149cb8` | Déplace la caméra en 20 images entre le plan éloigné (+0x5C) et le plan visage (+0x68) selon +0x78 : 1 rapproche, 2 éloigne ; +0x82 = zoom actif. | sûr |
| `void CCreateASim_SaveLook(u8 *arg0)` | `0x02149fa8` | Construit la structure d'apparence de 0x24 octets du Sim affiché, tenue choisie comprise, puis l'enregistre dans la sauvegarde (State+0x47AC). | sûr |
| `M2C_UNK CCreateASim_SetHairAccessoryColor(u8 *arg0, M2C_UNK arg1)` | `0x0214a244` | Change la couleur secondaire des cheveux (arg1, 0xFFFF = aucune) du Sim affiché, celui du sexe choisi en +0x76. | sûr |
| `M2C_UNK CCreateASim_SetBottomColorC(u8 *arg0, M2C_UNK arg1)` | `0x0214a260` | Change la troisième couleur du bas des vêtements du Sim affiché ; arg1 = couleur, 0xFFFF = aucune. | sûr |
| `M2C_UNK CCreateASim_SetTopColorB(u8 *arg0, M2C_UNK arg1)` | `0x0214a27c` | Change la deuxième couleur du haut des vêtements du Sim affiché ; arg1 = couleur, 0xFFFF = aucune. | sûr |
| `M2C_UNK CCreateASim_SetBottomColorB(u8 *arg0, M2C_UNK arg1)` | `0x0214a298` | Change la deuxième couleur du bas des vêtements du Sim affiché ; arg1 = couleur, 0xFFFF = aucune. | sûr |
| `M2C_UNK CCreateASim_SetTopColorA(u8 *arg0, M2C_UNK arg1)` | `0x0214a2b4` | Change la première couleur du haut des vêtements du Sim affiché ; arg1 = numéro de couleur. | sûr |
| `M2C_UNK CCreateASim_SetTopTexture(u8 *arg0, M2C_UNK arg1)` | `0x0214a2d0` | Change la texture du haut des vêtements du Sim affiché ; arg1 = numéro de fichier de la texture. | sûr |
| `void CCreateASim_SetTopVariant(void *arg0, s32 arg1)` | `0x0214a2ec` | Affiche la variante arg1 du modèle de haut (partie 1) du Sim affiché, en l'ajoutant au nœud de base de cette partie. | sûr |
| `M2C_UNK CCreateASim_SetBottomColorA(u8 *arg0, M2C_UNK arg1)` | `0x0214a32c` | Change la première couleur du bas des vêtements du Sim affiché ; arg1 = numéro de couleur. | sûr |
| `M2C_UNK CCreateASim_SetBottomTexture(u8 *arg0, M2C_UNK arg1)` | `0x0214a348` | Change la texture du bas des vêtements du Sim affiché ; arg1 = numéro de fichier de la texture. | sûr |
| `void CCreateASim_SetBottomVariant(void *arg0, s32 arg1)` | `0x0214a364` | Affiche la variante arg1 du modèle de bas (partie 2) du Sim affiché, en l'ajoutant au nœud de base de cette partie. | sûr |
| `M2C_UNK CCreateASim_SetFaceTexture(u8 *arg0, M2C_UNK arg1)` | `0x0214a3a4` | Change la texture du visage du Sim affiché ; arg1 = numéro de fichier lu dans la table des neuf visages. | sûr |
| `void CCreateASim_SetHairStyle(void *arg0, s32 arg1)` | `0x0214a3c0` | Affiche la coiffure arg1 (partie 0 du modèle) du Sim affiché, puis charge la texture de cheveux correspondante. | sûr |
| `M2C_UNK CCreateASim_SetHairColor(u8 *arg0, M2C_UNK arg1)` | `0x0214a410` | Change la couleur de cheveux du Sim affiché ; arg1 = couleur de 0 à 7 dans la page des cheveux. | sûr |
| `M2C_UNK CCreateASim_SetTemporaryTan(u8 *arg0, M2C_UNK arg1)` | `0x0214a42c` | Applique au Sim affiché le bronzage temporaire arg1 (4 à 11 dans la page de bronzage), ou le retire avec 0xFFFF. | sûr |
| `M2C_UNK CCreateASim_SetSkinTone(u8 *arg0, M2C_UNK arg1)` | `0x0214a448` | Change le teint de peau du Sim affiché ; arg1 = teint de 0 à 3 proposé sur la première page. | sûr |
| `s32 CCreateASim_SetSpecialOutfit(void *arg0, s32 arg1)` | `0x0214a464` | Fait porter au Sim affiché la tenue spéciale arg1 (1 ou 2), ou la retire avec 0. | sûr |
| `void CCreateASim_SetGender(void *arg0, u16 arg1)` | `0x0214a47c` | Choisit le sexe arg1 (0 femme, 1 homme) en +0x76 : cache l'ancien Sim, montre l'autre et remet l'animation d'attente à zéro. | sûr |
| `s32 CCreateASim_HitTest(void *arg0, s32 arg1, u8 *arg2, s32 arg3, u16 arg4, u8 arg5)` | `0x0214a50c` | Cherche laquelle des arg1 zones (coins x, y en octets dans arg2, taille arg3 x arg4) est touchée ; renvoie son indice ou -1, arg5 = jouer le son 0x161. | sûr |
| `void CCreateASim_OpenPage(void *arg0)` | `0x0214a5cc` | Remplace la page +0x58 selon +0x74 : 0 nom, 1 et 6 cheveux, 2 visage, 3 et 7 vêtements, 4 confirmation, 5 bronzage ; prépare aussi le zoom. | sûr |
| `M2C_UNK **CCreateASimMenu_DeletingDtor(M2C_UNK **arg0)` | `0x0214a794` | Destructeur avec suppression de la classe de base des pages de création de Sim : détruit le groupe de sprites +8 et libère la mémoire. | sûr, original |
| `void CCreateASim_LoadPageBackgrounds(u8 *arg0)` | `0x0214a7c4` | Charge les fonds de la page courante +0x74 (par exemple 0x428 et 0x427 pour le nom), le fond commun 0x41A la première fois et prépare la couche de texte. | sûr |
| `void CCreateASim_CreateModels(Self *self)` | `0x0214ab4c` | Crée le décor 3D (fichier 0x987) et les deux Sims, femme 0x39 et homme 0x3A, puis applique l'apparence sauvegardée ou celle par défaut et montre le bon. | sûr |
| `void CCreateASim_Stop(void *arg0)` | `0x0214afd4` | Ferme la création de Sim : enregistre l'apparence, détruit le décor, les deux Sims et les sprites, remet la caméra en état 3 et coupe la musique. | sûr, original |
| `void CCreateASim_Update(Self *self)` | `0x0214b100` | Gère les cinq onglets de création, le zoom, la page active et l'animation d'attente ; L et R font tourner le Sim affiché. | sûr, original |
| `void CCreateASimMenu_Close(s32 arg0)` | `0x0214b440` | Cache tous les sprites du groupe +8 de la page avant son remplacement par une autre. | sûr, original |
| `void CCreateASim_Start(Self *self)` | `0x0214b454` | Lance la création de Sim : musique 3, scène 3D et caméra fixe sur un écran, flèches de rotation, puis première page sur l'autre écran. | sûr, original |
| `u8 *CCreateASim_DeletingDtor(u8 *arg0)` | `0x0214b7c8` | Destructeur avec suppression du menu CCreateASim : détruit la page active +0x58 puis libère la mémoire du menu. | sûr, original |
| `u8 *CCreateASim_Dtor(u8 *arg0)` | `0x0214b824` | Destructeur du menu CCreateASim : détruit la page active +0x58 et remet la table virtuelle de CMenu. | sûr, original |
| `u8 *CCreateASim_Ctor(u8 *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x0214b878` | Constructeur de la création de Sim (menu 10) : arg1 = page de départ (0 nom, 5 bronzage, 6 miroir, 7 garde-robe), sexe repris de la sauvegarde, positions de caméra. | sûr, original |
| `void CCreateASim_Main_Stop(void)` | `0x0214b9d0` | Fonction vide : la fermeture du menu CCreateASim_Main ne demande aucun travail particulier. | sûr, original |
| `void CCreateASim_Main_Update(void)` | `0x0214b9d4` | Fonction vide : le menu CCreateASim_Main ne fait rien à chaque image, tout se passe dans CCreateASim. | sûr, original |
| `void CCreateASim_Main_Start(void)` | `0x0214b9d8` | Fonction vide : l'ouverture du menu CCreateASim_Main ne charge rien, tout se passe dans CCreateASim. | sûr, original |
| `u8 *CCreateASimMenu_Dtor(u8 *arg0)` | `0x0214b9dc` | Destructeur de la classe de base des pages de création de Sim : détruit le groupe de sprites placé en +8. | sûr, original |
| `s32 CCreateASim_Confirm_CheckButtons(u8 *arg0)` | `0x0214ba04` | Teste les boutons accepter et annuler de la dernière page ; note le choix en +0x11 (1 accepter, 2 annuler) et affiche le bouton enfoncé. | probable |
| `void CCreateASim_Confirm_Update(u8 *arg0)` | `0x0214bb34` | Dernière page : choix d'une des quatre aspirations (textes 0x7CA et 0x7CE), enregistrée en State+0x68, puis départ vers le jeu ou retour au titre. | sûr, original |
| `u8 *CCreateASim_Confirm_DeletingDtor(u8 *arg0)` | `0x0214be1c` | Destructeur avec suppression de la page de confirmation : détruit son groupe de sprites et libère la mémoire. | sûr, original |
| `u8 *CCreateASim_Confirm_Dtor(u8 *arg0)` | `0x0214be58` | Destructeur de la page de confirmation de la création de Sim : détruit son groupe de sprites en +8. | sûr, original |
| `void *CCreateASim_Confirm_Ctor(void *arg0, s32 arg1)` | `0x0214be8c` | Constructeur de la page de confirmation : charge huit sprites, aspiration 0 choisie et délai de fermeture de 30 images en +0x12. | sûr, original |
| `void CCreateASim_Face_LoadPalettes(u8 *arg0)` | `0x0214bf24` | Charge les trois palettes des icônes de visages selon le sexe et le teint de peau du Sim affiché. | sûr |
| `s32 CCreateASim_Face_UpdateSelection(u8 *arg0, s32 arg1)` | `0x0214c0d0` | Choisit un des neuf visages touché, ou retrouve l'actuel si arg1 est non nul ; déplace le cadre et applique la texture ; renvoie 1 si changé. | sûr |
| `void CCreateASim_Face_Update(void *arg0)` | `0x0214c264` | Page du visage : affiche le titre (texte 0x7E2) et gère le choix d'un des neuf visages. | sûr, original |
| `u8 *CCreateASim_Face_DeletingDtor(u8 *arg0)` | `0x0214c2bc` | Destructeur avec suppression de la page du visage : détruit son groupe de sprites et libère la mémoire. | sûr, original |
| `u8 *CCreateASim_Face_Dtor(u8 *arg0)` | `0x0214c2f8` | Destructeur de la page du visage de la création de Sim : détruit son groupe de sprites en +8. | sûr, original |
| `void *CCreateASim_Face_Ctor(void *arg0, void *arg1)` | `0x0214c32c` | Constructeur de la page du visage : charge dix sprites selon le sexe, leurs palettes de peau et place le cadre sur le visage actuel. | sûr, original |
| `s32 CCreateASim_Hair_CheckButtons(void *arg0)` | `0x0214c3ac` | Teste les boutons accepter et annuler de la page cheveux ouverte par le miroir ; choix noté en +0x48 (1 accepter, 2 annuler), renvoie l'indice ou -1. | sûr |
| `void CCreateASim_Hair_DrawStyles(u8 *arg0)` | `0x0214c4b8` | Met à jour les icônes des quatre coiffures visibles selon la page +0x38, avec leur accessoire et sa palette, d'après gHairStyles (0x0214f9f8). | sûr |
| `void CCreateASim_Hair_CreateIcons(u8 *arg0)` | `0x0214c6f8` | Crée les huit sprites d'icônes (coiffure et accessoire pour quatre cases), les place en grille 2x2 et affiche la première page. | sûr |
| `s32 CCreateASim_Hair_UpdateArrows(u8 *arg0)` | `0x0214c868` | Gère les deux flèches de défilement des coiffures (page +0x38 de 0 à 7), redessine les icônes et déplace ou cache le cadre ; renvoie 1 si défilé. | sûr |
| `s32 CCreateASim_Hair_UpdateSelection(Obj *arg0, s32 arg1, s32 arg2)` | `0x0214ca6c` | Applique au Sim la coiffure et la couleur d'accessoire de la case touchée ; si arg1 est non nul, place seulement le cadre sur la case arg2. | sûr |
| `void CCreateASim_Hair_Update(u8 *arg0)` | `0x0214cd2c` | Page des cheveux : huit couleurs, coiffures et défilement ; ouverte par le miroir (page 6), annuler remet la coiffure et la couleur d'origine. | sûr, original |
| `void CCreateASim_Hair_Close(u8 *arg0)` | `0x0214cffc` | Cache les huit icônes de coiffures (+0x10) et le groupe de sprites de la page des cheveux. | sûr, original |
| `u8 *CCreateASim_Hair_DeletingDtor(u8 *arg0)` | `0x0214d034` | Destructeur avec suppression de la page des cheveux : détruit les huit icônes, le groupe de sprites et libère la mémoire. | sûr, original |
| `u8 *CCreateASim_Hair_Dtor(u8 *arg0)` | `0x0214d0a8` | Destructeur de la page des cheveux : détruit les huit icônes de coiffures en +0x10 et le groupe de sprites. | sûr, original |
| `Obj *CCreateASim_Hair_Ctor(Obj *arg0, Info *arg1)` | `0x0214d114` | Constructeur de la page des cheveux : reprend le choix précédent, mémorise coiffure et couleur pour l'annulation (+0x44, +0x46) et crée les icônes. | sûr, original |
| `s32 CCreateASim_Name_UpdateGender(void *arg0)` | `0x0214d4e4` | Gère les deux boutons de sexe de la première page ; change le Sim affiché, replace le cadre du teint et renvoie 1 en cas de changement. | sûr |
| `s32 CCreateASim_Name_UpdateSkinTone(u8 *arg0, s32 arg1)` | `0x0214d5e4` | Choisit un des quatre teints de peau touché et déplace le cadre ; si arg1 est non nul, place seulement le cadre sur le teint actuel. | sûr |
| `void CCreateASim_Name_Update(u8 *arg0)` | `0x0214d750` | Première page : prépare le clavier tactile (7 caractères) avec le nom sauvegardé, puis gère teint, sexe et changement de clavier (0xC37 à 0xC39). | sûr, original |
| `void *CCreateASim_Name_DeletingDtor(u8 *arg0)` | `0x0214d8d0` | Destructeur avec suppression de la page du nom : copie le nom saisi en State+0x53 s'il n'est pas vide, puis libère clavier, sprites et mémoire. | sûr, original |
| `u8 *CCreateASim_Name_Dtor(u8 *p)` | `0x0214d958` | Destructeur de la page du nom : copie les 8 octets saisis en State+0x53 si le nom n'est pas vide, puis détruit clavier et sprites. | sûr, original |
| `void *CCreateASim_Name_Ctor(void *arg0, s32 arg1)` | `0x0214d9d8` | Constructeur de la page du nom, du sexe et du teint : prépare le clavier tactile en +0x14 et six sprites. | sûr, original |
| `s32 CCreateASim_Tan_CheckButtons(u8 *arg0)` | `0x0214dad0` | Teste les boutons accepter et annuler de la page de bronzage ; choix noté en +0x12 (1 accepter, 2 annuler), renvoie l'indice ou -1. | sûr |
| `void CCreateASim_Tan_Update(Obj *o)` | `0x0214dbd8` | Page de bronzage (texte 0xA48) : huit couleurs temporaires 4 à 11 ; accepter note la date réelle en State+0x47C4, annuler remet le teint d'origine. | sûr, original |
| `u8 *CCreateASim_Tan_DeletingDtor(u8 *arg0)` | `0x0214dedc` | Destructeur avec suppression de la page de bronzage : détruit son groupe de sprites et libère la mémoire. | sûr, original |
| `u8 *CCreateASim_Tan_Dtor(u8 *arg0)` | `0x0214df18` | Destructeur de la page de bronzage de la création de Sim : détruit son groupe de sprites en +8. | sûr, original |
| `u8 *CCreateASim_Tan_Ctor(u8 *arg0, u8 *arg1)` | `0x0214df4c` | Constructeur de la page de bronzage : mémorise le teint actuel en +0x10, charge cinq sprites et fixe le délai de fermeture à 30 images. | sûr, original |
| `s32 CCreateASim_Threads_CheckButtons(u8 *arg0)` | `0x0214dff4` | Teste les boutons accepter et annuler de la page vêtements ouverte par la garde-robe ; choix noté en +0x1F (1 accepter, 2 annuler). | sûr |
| `void CCreateASim_Threads_ApplyOutfit(void *arg0, s32 arg1)` | `0x0214e100` | Applique une tenue complète arg1 (deux pièces de 6 octets) ; deux entrées réservées par sexe déclenchent la tenue spéciale 1 ou 2. | sûr |
| `void CCreateASim_Threads_ApplyBottom(u8 *arg0, A *arg1)` | `0x0214e1c4` | Applique au Sim la pièce de bas arg1 de 6 octets : variante du modèle, texture et trois couleurs (0x3F = aucune), en ne changeant que ce qui diffère. | sûr |
| `void CCreateASim_Threads_ApplyTop(u8 *arg0, u8 *arg1)` | `0x0214e34c` | Retire la tenue spéciale puis applique au Sim la pièce de haut arg1 de 6 octets : variante du modèle, texture et deux couleurs. | sûr |
| `void CCreateASim_Threads_ApplyPiece(void *arg0, u8 *arg1)` | `0x0214e4ec` | Applique une pièce de vêtement de 6 octets selon les deux bits hauts de +2 : 0 = haut, 1 = bas. | sûr |
| `void CCreateASim_Threads_DrawIcons(u8 *arg0)` | `0x0214e538` | Met à jour les six icônes de vêtements visibles (deux rangées de trois) selon la catégorie +0x14, le défilement +0x16 et le sexe. | sûr |
| `s32 CCreateASim_Threads_UpdateArrows(u8 *arg0)` | `0x0214e648` | Gère les flèches de défilement des vêtements (+0x16), mémorise la position par sexe et catégorie, redessine icônes et cadre ; renvoie 1 si défilé. | sûr |
| `s32 CCreateASim_Threads_UpdateCursor(u8 *arg0, s32 arg1)` | `0x0214e824` | Trouve la case touchée, ou celle du choix actuel si arg1 vaut 1, et y place le cadre ; refuse les cases verrouillées (bit 0x40000 de State) ; -1 si aucune. | sûr |
| `void CCreateASim_Threads_ApplyItem(Obj *o, s32 n)` | `0x0214ea68` | Applique l'article arg1 de la catégorie courante : haut ou bas (0, 1), avec réapplication de l'autre pièce, ou tenue complète (2 à 5). | sûr |
| `s32 CCreateASim_Threads_UpdateSelection(u8 *arg0)` | `0x0214eb1c` | Applique le vêtement de la case touchée et mémorise le choix par sexe et catégorie dans le menu ; renvoie 1 si un article a été choisi. | sûr |
| `s32 CCreateASim_Threads_UpdateCategory(u8 *arg0)` | `0x0214ebdc` | Gère les six boutons de catégorie de vêtements (0 haut, 1 bas, 2 à 5 tenues) : recharge défilement, icônes et cadre, puis applique le choix mémorisé. | sûr |
| `void CCreateASim_Threads_Update(u8 *r5)` | `0x0214ee54` | Page des vêtements (texte 0x7E3) : catégories, articles et défilement ; ouverte par la garde-robe (page 7), accepter ou annuler renvoie au jeu. | sûr, original |
| `void CCreateASim_Threads_DecodePiece(s32 idx, u8 *src, u8 *dst)` | `0x0214f040` | Décode la pièce de 6 octets src vers la structure d'apparence dst : nœud, texture et couleurs du haut ou du bas ; arg0 = sexe. | sûr |
| `void CCreateASim_Threads_GetOutfitLook(s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x0214f214` | Écrit dans l'apparence arg3 la tenue numéro arg2 de la catégorie arg1 (0 haut, 1 bas, 2 à 5 complètes) pour le sexe arg0, d'après gWardrobe (0x0215017c). | sûr |
| `void *CCreateASim_Threads_DeletingDtor(void *arg0)` | `0x0214f39c` | Destructeur avec suppression de la page des vêtements : remet la dernière catégorie de 0 à 3 choisie, détruit les sprites et libère la mémoire. | sûr, original |
| `void *CCreateASim_Threads_Dtor(void *arg0)` | `0x0214f448` | Destructeur de la page des vêtements : réapplique la dernière catégorie de 0 à 3 choisie si besoin et détruit les sprites. | sûr, original |
| `u8 *CCreateASim_Threads_Ctor(u8 *arg0, u8 *arg1)` | `0x0214f4ec` | Constructeur de la page des vêtements : charge les sprites du sexe choisi et ajoute les tenues débloquées par les bits 0x20000 et 0x40000 de State. | sûr, original |
