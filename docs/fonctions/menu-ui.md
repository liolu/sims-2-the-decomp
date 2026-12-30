# Menus et messages

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Un menu est une classe avec trois fonctions : `Start`, `Update`, `Stop`. `Game_ShowPopup` (`0x0205871c`) affiche un message : gestionnaire, numéro de texte, numéro de titre (-1 = aucun), boutons, étiquette, animation.

### Pour un mod

- **Ouvrir un menu** : `Game_OpenMenuOnCurrentScreen` (`0x0204818c`) ou `Game_OpenMenuOnOtherScreen` (`0x02048128`). Quelques numéros : 2 carte, 8 téléphone, 9 création du Sim, 12 console, 17 ticket à gratter, 18 musique, 32 construction, 37 boutique, 48 échanges.
- **Afficher un message** : `Game_ShowPopup` (`0x0205871c`) quand aucun autre n'est ouvert (`Game_HasPendingPopup` (`0x020480f0`)). Elle a six arguments, trop pour `nds.call` : la recette dépose le message en attente dans la structure du jeu (texte +0xE38, titre +0xE3C), et le jeu l'affiche lui-même.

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
	local jeu, state = lire(0x02139fa4), lire(0x0213e434)
	if nouveau and jeu and state and nds.call(0x02064198, state) == 1 then
		nds.write32(jeu + 0xE3C, 0xFFFFFFFF)  -- titre : aucun
		nds.write8(jeu + 0xE40, 0)
		nds.write32(jeu + 0xE38, 0x991)  -- numéro du texte
	end
end)
```

## Toutes les fonctions

290 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [ov001](#ov001), [ov002](#ov002), [ov005](#ov005), [ov007](#ov007), [ov011](#ov011), [ov014](#ov014), [ov016](#ov016).

### main

Module principal, toujours chargé, 211 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CPirateCards_Stop(void *arg0)` | `0x020019c0` | Ferme le menu CPirateCards : détruit ses sous-menus et ses listes si +0x2F3 vaut 1, supprime les acteurs des deux écrans et arrête le son. | sûr, original |
| `void CMenu_Dtor(M2C_UNK **arg0)` | `0x0200a948` | Destructeur complet de la classe de base CMenu ; remet seulement la table virtuelle, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CMenu_DeletingDtor(M2C_UNK **arg0)` | `0x0200a958` | Destructeur de CMenu avec suppression : remet la table virtuelle puis libère la mémoire de l'objet. | sûr, original |
| `M2C_UNK **CActorStylusPushbutton_Dtor(M2C_UNK **arg0)` | `0x0201796c` | Destructeur complet du bouton tactile CActorStylusPushbutton, qui nettoie sa base IActorStylus. | sûr, original |
| `M2C_UNK **CActorStylusPushbutton_DeletingDtor(M2C_UNK **arg0)` | `0x02017990` | Destructeur du bouton tactile CActorStylusPushbutton, avec suppression de sa mémoire. | sûr, original |
| `void CActorStylusPushbutton_SetPressed(void *arg0, s32 arg1)` | `0x020179bc` | Change l'état enfoncé du bouton (+0x9D) et affiche la ressource correspondante parmi les deux en +0x90. | sûr, original |
| `void CActorStylusPushbutton_OnTouchEnd(void *arg0)` | `0x02017a04` | Au relâchement du stylet, remet le bouton actif (+0x9C) en position non enfoncée. | sûr, original |
| `void CActorStylusPushbutton_OnTouchMove(VA *arg0)` | `0x02017a40` | Pendant le glissement, enfonce ou relève le bouton selon que le stylet est dans sa zone. | sûr, original |
| `void CActorStylusPushbutton_OnTouchStart(void *arg0)` | `0x02017aac` | Au début du toucher, enfonce le bouton s'il est actif (+0x9C). | sûr, original |
| `void IActorStylusSlider_Drag(Slider *o)` | `0x02017ae8` | Déplace le curseur selon le stylet dans les limites de sa piste et recalcule son rapport (+0x90) de 0 à 0x1000. | sûr |
| `void IActorStylusSlider_SetRatio(void *arg0, s32 arg1)` | `0x02017d98` | Place le curseur sur sa piste d'après un rapport de 0 à 0x1000 (+0x90). | sûr |
| `void IActorStylusSlider_SetTrack(void *arg0, u8 arg1, Func02017E68Vec a0, Func02017E68Vec b0)` | `0x02017e68` | Définit la piste du curseur : bornes X (+0x94, +0x98), bornes Y (+0x9C, +0xA0) et drapeau vertical (+0xA8 bit 0). | sûr |
| `void IActorStylusSlider_Update(u8 *arg0)` | `0x02017f6c` | Mise à jour d'un curseur : suit le stylet, mémorise le décalage de prise (+0xA4) et déplace le bouton pendant qu'il est tenu. | sûr, original |
| `M2C_UNK **IActorStylusSlider_BaseDtor(M2C_UNK **arg0)` | `0x0201814c` | Destructeur de base d'IActorStylusSlider : remet la table virtuelle et appelle celui d'IActorStylus. | sûr, original |
| `M2C_UNK **IActorStylusSlider_DeletingDtor(M2C_UNK **arg0)` | `0x02018170` | Destructeur du curseur IActorStylusSlider, avec suppression de sa mémoire. | sûr, original |
| `M2C_UNK **IActorStylusSlider_Dtor(M2C_UNK **arg0)` | `0x0201819c` | Destructeur complet du curseur IActorStylusSlider, sans libération de sa mémoire. | sûr, original |
| `M2C_UNK **IActorStylusSlider_Ctor(M2C_UNK **arg0)` | `0x020181c0` | Constructeur du curseur tactile IActorStylusSlider : construit la base IActorStylus et installe la table virtuelle. | sûr, original |
| `M2C_UNK **CCoreStateController_Dtor(M2C_UNK **arg0)` | `0x02026a4c` | Destructeur du contrôleur qui règle l’état du menu principal GPMenu::CCore (type 0x26) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CCoreStateController_DeletingDtor(u8 **arg0)` | `0x02026a7c` | Destructeur avec suppression du contrôleur qui règle l’état du menu principal GPMenu::CCore (type 0x26) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CCoreStateController_GetParams(s32 arg0)` | `0x02026ab4` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui règle l’état du menu principal GPMenu::CCore (type 0x26). | sûr, original |
| `void CCoreStateController_Update(u8 *arg0)` | `0x02026abc` | Si l’acteur est le joueur et que le menu 0xC est ouvert, écrit +0x28 dans l’état du menu (+0x6C) et rafraîchit les actions affichées. | sûr, original |
| `void CCoreStateController_SetParams(s32 arg0, s32 arg1)` | `0x02026b3c` | Règle le contrôleur qui règle l’état du menu principal GPMenu::CCore (type 0x26) : copie la valeur d’état (+0x10, -1 = ne rien changer), le rafraîchissement (+0x14) et l’acteur concerné (+0x18). | sûr, original |
| `void *CCoreStateController_Ctor(void *arg0, void *arg1)` | `0x02026b78` | Constructeur du contrôleur qui règle l’état du menu principal GPMenu::CCore (type 0x26) : état 0 et pas de rafraîchissement par défaut. | sûr, original |
| `void *CCoreStateControllerParams_Ctor(void *arg0)` | `0x02026be8` | Constructeur des paramètres de CCoreStateController : état 0 (+0x10), pas de rafraîchissement (+0x14), aucun acteur (+0x18). | sûr |
| `M2C_UNK **CMenuSwitchController_Dtor(M2C_UNK **arg0)` | `0x02027314` | Destructeur du contrôleur qui ouvre un ou deux menus (type 0x37) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CMenuSwitchController_DeletingDtor(u8 **arg0)` | `0x02027344` | Destructeur avec suppression du contrôleur qui ouvre un ou deux menus (type 0x37) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CMenuSwitchController_GetParams(s32 arg0)` | `0x0202737c` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui ouvre un ou deux menus (type 0x37). | sûr, original |
| `void CMenuSwitchController_Update(u8 *arg0)` | `0x02027384` | Demande l’ouverture d’un ou deux menus par Game_OpenMenu, chacun ignoré si son id vaut 0x32, puis se termine. | sûr, original |
| `void CMenuSwitchController_SetParams(s32 arg0, s32 arg1)` | `0x02027410` | Règle le contrôleur qui ouvre un ou deux menus (type 0x37) : copie deux demandes de menu de 5 mots : id, écran puis trois arguments, en +0x10 et +0x24. | sûr, original |
| `void *CMenuSwitchController_Ctor(void *arg0, void *arg1)` | `0x02027484` | Constructeur du contrôleur qui ouvre un ou deux menus (type 0x37) : premier menu 0xC (GPMenu::CCore) sur l’écran 1, second menu 0x32 = aucun. | sûr, original |
| `void *CMenuSwitchControllerParams_Ctor(void *arg0)` | `0x0202751c` | Constructeur des paramètres de CMenuSwitchController : menu 0xC sur l’écran 1 (+0x10) et second menu 0x32 = aucun (+0x24). | sûr |
| `M2C_UNK **CStatPanelController_Dtor(M2C_UNK **arg0)` | `0x0202fcc0` | Destructeur complet du contrôleur du panneau mural : détruit ses paramètres (+0x18) et la base CController, sans libérer la mémoire. | sûr, original |
| `u8 **CStatPanelController_DeletingDtor(u8 **arg0)` | `0x0202fcf0` | Destructeur du contrôleur du panneau mural avec suppression : détruit ses paramètres et la base CController, puis libère la mémoire. | sûr, original |
| `s32 CStatPanelController_GetParams(s32 arg0)` | `0x0202fd28` | Renvoie l'adresse des paramètres du contrôleur du panneau mural, rangés en +0x18. | sûr, original |
| `void CStatPanelController_StartUse(u8 *arg0, s32 arg1)` | `0x0202fd30` | Le Sim arg1 va au panneau, l'ouvre (0x87, son 0x104), un contrôleur 55 ouvre le menu +0x28, il attend la fermeture puis envoie le message 4. | sûr |
| `s32 CStatPanelController_OnMessage(u8 *arg0, s32 arg1, void *arg2)` | `0x0202ffa0` | 10 : le Sim arg2 utilise le panneau ; 4 : le referme avec l'animation 0x88 et le son 0x103. | sûr, original |
| `void CStatPanelController_Update(void)` | `0x02030028` | Mise à jour vide : le contrôleur du panneau mural n'agit que sur réception de messages ou à l'activation. | sûr, original |
| `void CStatPanelController_SetParams(s32 arg0, s32 arg1)` | `0x0203002c` | Copie les paramètres communs et garde en +0x28 le numéro du menu que le panneau doit ouvrir (paramètre +0x10). | sûr, original |
| `void *CStatPanelController_Ctor(u8 *arg0, u8 *arg1)` | `0x02030058` | Constructeur du contrôleur 59 (panneau mural) : type 0x3B, menu à ouvrir lu dans les paramètres (+0x10). | sûr |
| `void *CStatPanelControllerParams_Ctor(void *arg0)` | `0x020300c0` | Prépare les paramètres du contrôleur 59 (panneau mural) ; le champ +0x10, menu à ouvrir, est mis à 0. | sûr |
| `void CMenu_Ctor(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x02046b24` | Constructeur commun des menus : numéro du menu en +4, trois paramètres en +8, +0xC et +0x10. | sûr, original |
| `void Game_LoadMenuOverlay(Obj *obj, s32 idx)` | `0x02046b6c` | Charge l'overlay de code du menu arg1 (table gMenuOverlays (0x0211e64c), -1 = aucun) après avoir déchargé le précédent (+0xE34). | sûr |
| `u8 *Game_CreateMenu(u8 *self, s32 type, s32 a, s32 b, s32 c)` | `0x02046c24` | Charge l'overlay du menu arg1 (1 à 49) puis alloue et construit l'objet de sa classe. | sûr |
| `s32 Game_GetPreviousMenu(s32 arg0, s32 arg1)` | `0x020480c4` | Renvoie les paramètres du menu précédent de l'écran arg1 (Game+0xDB0, 0x20 octets par écran). | sûr |
| `s32 Game_GetPreviousMenuId(s32 arg0, s32 arg1)` | `0x020480d0` | Renvoie le numéro du menu précédent de l'écran arg1. | sûr |
| `s32 Game_GetPendingMenuId(s32 arg0, s32 arg1)` | `0x020480dc` | Renvoie le numéro du menu en attente d'ouverture sur l'écran arg1, 0x32 = aucun. | sûr |
| `s32 Game_HasPendingPopup(void *arg0)` | `0x020480f0` | Renvoie 1 si un message attend d'être affiché (id de texte Game+0xE38 différent de -1). | sûr |
| `void Game_OpenMenu(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)` | `0x02048108` | Demande l'ouverture du menu arg1 sur l'écran arg2 avec les paramètres arg3 à arg5 ; prise en compte à l'image suivante. | sûr |
| `void Game_OpenMenuOnOtherScreen(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x02048128` | Demande l'ouverture du menu arg1 avec arg2 à arg4 sur l'écran opposé à l'écran courant. | sûr |
| `void Game_OpenMenuOnCurrentScreen(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x0204818c` | Demande l'ouverture du menu arg1 avec arg2 à arg4 sur l'écran courant. | sûr |
| `void *CPopupManager_Ctor(void *arg0)` | `0x020481c4` | Constructeur de l'objet global du jeu (gGame (0x02139fa4)) : messages, menus courants et en attente des deux écrans. | sûr, original |
| `M2C_UNK **CPopupManager_Dtor(M2C_UNK **arg0)` | `0x0204827c` | Destructeur de CPopupManager : retire l'objet de la liste des processus de VBlank. | sûr, original |
| `void CInvalidMenu_Dtor(M2C_UNK **arg0)` | `0x020482a0` | Destructeur du menu vide CInvalidMenu (menu 0), qui n'a rien à libérer. | sûr, original |
| `M2C_UNK **CInvalidMenu_DeletingDtor(M2C_UNK **arg0)` | `0x020482bc` | Destructeur du menu vide CInvalidMenu qui libère aussi l'objet. | sûr, original |
| `void CInvalidMenu_Start(void)` | `0x020482ec` | Ouverture du menu vide CInvalidMenu (menu 0), ne fait rien. | sûr, original |
| `void CInvalidMenu_Update(void)` | `0x020482f0` | Mise à jour du menu vide CInvalidMenu (menu 0), ne fait rien. | sûr, original |
| `void CInvalidMenu_Stop(void)` | `0x020482f4` | Fermeture du menu vide CInvalidMenu (menu 0), ne fait rien. | sûr, original |
| `void CBGDisplayMenu_Dtor(M2C_UNK **arg0)` | `0x02053fc4` | Destructeur du menu d'images fixes : remet les tables virtuelles, sans libérer la mémoire de l'objet. | sûr, original |
| `M2C_UNK **CBGDisplayMenu_DeletingDtor(M2C_UNK **arg0)` | `0x02053fe0` | Destructeur du menu d'images fixes : remet les tables virtuelles, puis libère la mémoire de l'objet. | sûr, original |
| `void CBGDisplayMenu_ShowPainting(Obj *o)` | `0x02054010` | Mode 5 : affiche en grand un tableau du joueur (pointeur en +0xC) : image de 48x32 points en 4 bits, numéro de palette à l'octet 0x301, palette lue dans le fichier 0x178C. | sûr |
| `void CBGDisplayMenu_Stop(void)` | `0x02054174` | Ne fait rien à la fermeture de l'écran d'images ; le nettoyage des fonds est fait par le menu suivant. | sûr, original |
| `void CBGDisplayMenu_Update(Obj *p)` | `0x02054178` | Gère l'écran d'images selon son mode (+0x28) : enchaînement automatique après un délai, balancement du tableau en mode 5, retour au titre ou vidéo suivante quand on touche l'écran. | sûr, original |
| `void CBGDisplayMenu_Start(Obj *o)` | `0x02054564` | Affiche un écran fixe selon le mode +0x28 : 0 toucher pour continuer, 1 et 2 images de licence, 3 textes légaux, 4 message d'erreur ou d'info, 5 tableau, 6 écran noir. | sûr, original |
| `void CCreditsMenu_Dtor(M2C_UNK **arg0)` | `0x02054a00` | Destructeur du générique : remet les tables virtuelles, sans libérer la mémoire de l'objet. | sûr, original |
| `M2C_UNK **CCreditsMenu_DeletingDtor(M2C_UNK **arg0)` | `0x02054a1c` | Destructeur du générique : remet les tables virtuelles, puis libère la mémoire de l'objet. | sûr, original |
| `void CCreditsMenu_DrawLine(s32 dummy, s32 arg1)` | `0x02054a4c` | Dessine la ligne arg1 du générique : texte 0xA69 + ligne (0x1B4 lignes en boucle) ; le préfixe ^1 donne la couleur 9, un autre ^ la couleur 3, et ~ une ligne vide. | sûr |
| `void CCreditsMenu_Stop(void)` | `0x02054b60` | Ferme le générique : arrête la perspective du fond, cache la couche 3 et restaure la couche et la police de texte sauvegardées. | sûr, original |
| `void CCreditsMenu_Update(Obj *o)` | `0x02054ba8` | Fait défiler le générique en perspective ; à la ligne 0x1B3, ou avec A, B, Select ou Start après la ligne 0x8E, revient à la salle sauvegardée (State+0x50). | sûr, original |
| `void CCreditsMenu_Start(Obj *o)` | `0x02054f00` | Ouvre le générique de fin : fond rotatif en perspective, polices et encres, vitesse d'une ligne par unité, image 0xBD3 sur l'autre écran et musique 0x17. | sûr, original |
| `M2C_UNK **CArtButton_Dtor(M2C_UNK **arg0)` | `0x02055448` | Destructeur d'une vignette de concept art : démonte l'acteur tactile de base, sans libérer la mémoire de l'objet. | sûr, original |
| `void *COptionPageConcept_Dtor(void *arg0)` | `0x0205546c` | Destructeur de la page de concept art des options : détruit l'acteur texte du titre (+8), sans libérer la mémoire de l'objet. | sûr, original |
| `void *COptionPageConcept_DeletingDtor(void *arg0)` | `0x020554b0` | Destructeur de la page de concept art des options : détruit l'acteur texte du titre (+8), puis libère la mémoire de l'objet. | sûr, original |
| `void *COptionPageCredits_Dtor(void *arg0)` | `0x020554fc` | Destructeur de la page de générique des options : détruit l'acteur texte du titre (+8), sans libérer la mémoire de l'objet. | sûr, original |
| `void *COptionPageCredits_DeletingDtor(void *arg0)` | `0x02055540` | Destructeur de la page de générique des options : détruit l'acteur texte du titre (+8), puis libère la mémoire de l'objet. | sûr, original |
| `void COptionsMenu_Dtor(M2C_UNK **arg0)` | `0x0205558c` | Destructeur du menu des options : remet les tables virtuelles, sans libérer la mémoire de l'objet. | sûr, original |
| `M2C_UNK **COptionsMenu_DeletingDtor(M2C_UNK **arg0)` | `0x020555a8` | Destructeur du menu des options : remet les tables virtuelles, puis libère la mémoire de l'objet. | sûr, original |
| `M2C_UNK **CArtButton_DeletingDtor(M2C_UNK **arg0)` | `0x020555d8` | Destructeur d'une vignette de concept art : démonte l'acteur tactile de base, puis libère la mémoire de l'objet. | sûr, original |
| `void IOptionPage_Update(void)` | `0x02055604` | Mise à jour par défaut d'une page d'options : ne fait rien ; les pages images et musique ou effets n'ont pas de travail par image. | sûr, original |
| `void CArtButton_OnTouchStart(u8 *o)` | `0x02055608` | Toucher d'une vignette de concept art : si elle est débloquée (+0x8D), charge sur l'autre écran l'image numéro +0xA de la table gConceptArt (0x02131bb4) (son 0x166) ; sinon son de refus 0xCC. | sûr, original |
| `void COptionPageConcept_Close(u8 *arg0)` | `0x020557bc` | Ferme la page de concept art des options : cache son titre et détruit les 12 vignettes gardées à partir de +0xC. | sûr, original |
| `void COptionPageConcept_Open(u8 *arg0)` | `0x02055814` | Crée les 12 vignettes de concept art (4 par ligne) ; chaque bit du u16 +0xC de l'en-tête de sauvegarde courant débloque une image, sinon un cadenas est montré. | sûr, original |
| `void COptionPageCredits_DrawLine(s32 arg0, s32 arg1)` | `0x020559c8` | Dessine une ligne du générique dans la page d'options : texte 0xA69 + arg1 modulo 0x1B4, avec les codes ^1, ^ et ~ ; copie de la version du générique de fin. | sûr |
| `void COptionPageCredits_Update(Obj *o)` | `0x02055adc` | Fait défiler le générique des options ; le stylet posé dans le cadre change l'angle du plan et son inclinaison selon la distance au centre (0x94, 0x6D). | sûr, original |
| `void COptionPageCredits_Close(void *arg0)` | `0x02055f20` | Ferme la page de générique des options : arrête la perspective et la fenêtre, cache la couche 3 et rend la couche et la police de texte précédentes. | sûr, original |
| `void COptionPageCredits_Open(Obj *o)` | `0x02055f7c` | Ouvre la page de générique des options : prépare le fond en perspective de la couche 3 et une fenêtre d'affichage de x 0x31 à 0xF7 et y 0x22 à 0xB8. | sûr, original |
| `void *IOptionPage_DeletingDtor(void *arg0)` | `0x0205626c` | Destructeur de la base des pages d'options : détruit l'acteur texte du titre (+8), puis libère la mémoire de l'objet. | sûr, original |
| `void *IOptionPage_Dtor(void *arg0)` | `0x020562ac` | Destructeur de la base des pages d'options : détruit l'acteur texte du titre (+8), sans libérer la mémoire de l'objet. | sûr, original |
| `void IOptionPage_Close(void *arg0)` | `0x020562e4` | Fermeture par défaut d'une page d'options : cache l'acteur texte du titre (+8) en effaçant son bit visible. | sûr, original |
| `void IOptionPage_Open(void *arg0)` | `0x020562f8` | Ouverture par défaut d'une page d'options : rend visible l'acteur texte du titre gardé en +8. | sûr, original |
| `void COptionsMenu_Stop(u8 *arg0)` | `0x0205630c` | Ferme le menu des options : ferme la page ouverte, détruit les 4 pages (+0x2C) et les 4 boutons (+0x3C), puis tous les acteurs de l'écran. | sûr, original |
| `M2C_UNK **CPageButton_DeletingDtor(M2C_UNK **arg0)` | `0x020563a0` | Destructeur d'un bouton de page des options : démonte l'acteur tactile de base, puis libère la mémoire de l'objet. | sûr, original |
| `void COptionsMenu_Update(T *t)` | `0x020563cc` | Change de page quand un des 4 boutons a été touché (son 0x16A) et met à jour la page courante (+0x28) ; B ou le bouton retour ramène à l'écran titre. | sûr, original |
| `void COptionsMenu_Start(Obj *arg0)` | `0x02056554` | Ouvre les options : charge les fonds et crée les 4 pages (volume musique, volume effets, concept art, générique ; textes 0x28 à 0x2B), leurs boutons et le bouton retour. | sûr, original |
| `void *COptionPageMusic_Dtor(void *arg0)` | `0x02056bf0` | Destructeur de la page de volume de la musique : détruit l'acteur texte du titre (+8), sans libérer la mémoire de l'objet. | sûr, original |
| `void *COptionPageMusic_DeletingDtor(void *arg0)` | `0x02056c34` | Destructeur de la page de volume de la musique : détruit l'acteur texte du titre (+8), puis libère la mémoire de l'objet. | sûr, original |
| `void *COptionPageSFX_Dtor(void *arg0)` | `0x02056c80` | Destructeur de la page de volume des effets : détruit l'acteur texte du titre (+8), sans libérer la mémoire de l'objet. | sûr, original |
| `void *COptionPageSFX_DeletingDtor(void *arg0)` | `0x02056cc4` | Destructeur de la page de volume des effets : détruit l'acteur texte du titre (+8), puis libère la mémoire de l'objet. | sûr, original |
| `M2C_UNK **CPageButton_Dtor(M2C_UNK **arg0)` | `0x02056d10` | Destructeur d'un bouton de page des options : démonte l'acteur tactile de base, sans libérer la mémoire de l'objet. | sûr, original |
| `void COptionPageMusic_Open(u8 *arg0)` | `0x02056d34` | Crée le curseur de volume de la musique (y = 0x60, x de 0x54 à 0xD4), placé selon State+0x2F70, et montre le titre de la page. | sûr, original |
| `void COptionPageMusic_Close(void *arg0)` | `0x02056eac` | Détruit le curseur de volume de la musique (+0xC) et cache le titre de la page d'options. | sûr, original |
| `M2C_UNK **CVolumeSlider_DeletingDtor(M2C_UNK **arg0)` | `0x02056ee4` | Destructeur du curseur de volume : démonte l'acteur tactile de base, puis libère la mémoire de l'objet. | sûr, original |
| `void COptionPageSFX_Open(u8 *arg0)` | `0x02056f10` | Crée le curseur de volume des effets sonores (y = 0x72, x de 0x54 à 0xD4), placé selon State+0x2F74, et montre le titre de la page. | sûr, original |
| `void COptionPageSFX_Close(void *arg0)` | `0x02057088` | Détruit le curseur de volume des effets sonores (+0xC) et cache le titre de la page d'options. | sûr, original |
| `M2C_UNK **CVolumeSlider_Dtor(M2C_UNK **arg0)` | `0x020570c0` | Destructeur du curseur de volume : démonte l'acteur tactile de base, sans libérer la mémoire de l'objet. | sûr, original |
| `void CVolumeSlider_OnTouchStart(void *arg0)` | `0x020570e4` | Au début du toucher, donne au curseur de volume son image enfoncée (gVolumeSliderImages (0x0211e83c)) et la palette 4. | sûr, original |
| `void CVolumeSlider_OnTouchMove(Obj *o)` | `0x02057108` | Pendant le glissement, applique tout de suite le rapport +0x90 au volume de la musique (State+0x2F70) ; sans effet pour le curseur des effets (+0xB0 nul). | sûr, original |
| `void CVolumeSlider_OnTouchEnd(Thing *t)` | `0x0205718c` | Au relâchement, remet l'image normale du curseur ; pour les effets, enregistre le volume dans State+0x2F74 et joue un son d'essai. | sûr, original |
| `M2C_UNK **CPopupManager_DeletingDtor(M2C_UNK **arg0)` | `0x0205729c` | Destructeur de l'objet global des messages et menus : retire l'objet des processus de VBlank, puis libère la mémoire de l'objet. | sûr, original |
| `void CPopupManager_UpdateButtons(O *o)` | `0x020572c8` | Gère les boutons d'un message ouvert au stylet ou avec A, B et Start ; le bouton choisi va en +0xC (0 = son 0x160, 1 = son 0x159) et lance la fermeture. | sûr |
| `void CPopupManager_CopyTilemap(O *o)` | `0x020577e4` | Recopie en mémoire vidéo la carte de tuiles 32x32 du message (+0x558) ; les lignes sous l'écran, selon la hauteur +0x548, sont remplies de tuiles vides. | sûr |
| `void CPopupManager_DrawButtons(u8 *arg0, s32 arg1, s32 arg2)` | `0x020578e4` | Dessine un ou deux boutons de 3x3 tuiles dans la carte du message arg0 ; arg2 = bouton montré enfoncé (0, 1), 3 = aucun. Le mode +0x10 donne les boutons présents. | sûr |
| `void CPopupManager_BuildWindow(O *o)` | `0x02057a14` | Construit la fenêtre d'un message : écrit le titre et le texte coupé en lignes, puis le cadre, le séparateur et les boutons dans la carte +0x558, centrée en hauteur. | sûr |
| `void CPopupManager_RestoreScreen(void *arg0)` | `0x020581d8` | Après la fermeture d'un message, remet palette, couches, défilement, fenêtres, police, acteurs en pause et commandes du joueur ; met +0x19 à 1 pour avertir le menu. | sûr |
| `void CPopupManager_OnVBlank(Func02058388Obj *o)` | `0x02058388` | À chaque VBlank, applique les fenêtres d'affichage et recopie la carte du message ouvert ; dans l'état 4, remet l'écran comme avant le message. | sûr, original |
| `void CPopupManager_Update(Fade *o)` | `0x0205844c` | Anime le message selon l'état +8 : 1 montée, 2 ouvert (appelle l'objet +0x28 puis la fonction +0x2C), 3 descente, 4 et 5 fermeture ; +0x1C et +0x20 = compteur et durée. | sûr |
| `void CPopupManager_Close(void *arg0)` | `0x020586fc` | Ferme le message affiché : état 3 (descente) sur 8 images, résultat 0 en +0xC ; à appeler quand une sauvegarde lancée par le message est finie. | sûr |
| `void Game_ShowPopup(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5)` | `0x0205871c` | Affiche un message : arg1 = texte, arg2 = titre (-1 aucun), arg3 = boutons (0 ou 1 un seul, 2 les deux, 3 aucun), arg4 = numéro gardé en +0x14, arg5 = animation. Son 0x163. | sûr |
| `void CPopupManager_LoadGraphics(u8 *arg0)` | `0x02058b3c` | Prépare la couche des messages selon +0xD90 (couche), +0xD94, +0xD98 et +0xD9C (première tuile), et y copie les tuiles des fichiers 0x21E7, 0x21EB, 0x21E9, 0x21E5 et 0x21E3. | sûr |
| `void CUnderConstructionMenu_Dtor(M2C_UNK **arg0)` | `0x02058d14` | Destructeur de l'écran « en construction » : remet les tables virtuelles, sans libérer la mémoire de l'objet. | sûr, original |
| `M2C_UNK **CUnderConstructionMenu_DeletingDtor(M2C_UNK **arg0)` | `0x02058d30` | Destructeur de l'écran « en construction » : remet les tables virtuelles, puis libère la mémoire de l'objet. | sûr, original |
| `void CUnderConstructionMenu_Stop(void)` | `0x02058d60` | Ferme l'écran « en construction » en remettant à zéro toutes les couches de fond. | sûr, original |
| `void CUnderConstructionMenu_Update(void)` | `0x02058d6c` | Ne fait rien : l'écran « en construction » est une image fixe, sans action possible. | sûr, original |
| `void CUnderConstructionMenu_Start(void)` | `0x02058d70` | Affiche l'écran « en construction » : image propre à la langue (table gUnderConstructionImages (0x02131da8), 6 langues) sur la couche 0 et fond 0x1EC7 sur la couche 1. | sûr, original |
| `void CInteractObjectMenu_DrawOptions(void *arg0)` | `0x020751f8` | Écrit les lignes du menu : nom du personnage ou « Object », puis « Interact Mission » si disponible, « Interact » et « Exit ». | sûr |
| `void CInteractObjectMenu_Stop(void)` | `0x02075364` | Ferme le menu 15 : remet à zéro toutes les couches de fond de l'écran. | sûr, original |
| `void CInteractObjectMenu_Update(u8 *arg0)` | `0x02075370` | Lit le stylet dans le menu 15 : envoie à l'acteur +0x24 le message 0xB (mission) ou 0xA (interagir), ou quitte, puis rouvre le menu 12. | sûr, original |
| `void CInteractObjectMenu_Start(void *arg0)` | `0x02075638` | Ouvre le menu 15 : charge le fond 0x9DC, prépare la couche de texte et écrit les choix. | sûr, original |
| `void Menu_CenterWindow(s32 *arg0, s32 *arg1, s32 arg2, s32 arg3)` | `0x02083fa8` | Calcule la case de départ (*arg0, *arg1) d'une fenêtre centrée de arg2 x arg3 cases sur un écran de 32 x 24. | sûr |
| `void Menu_FitWindowToText(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5)` | `0x02083fcc` | Agrandit la taille d'une fenêtre (*arg0 x *arg1 cases) pour contenir le texte arg3, coupé à 226 pixels, avec la marge arg4 et la hauteur minimale arg5 ; *arg2 = nombre de lignes. | sûr |
| `void Menu_DrawWindowFrame(u8 x, u8 y, u8 w, u8 h)` | `0x020840dc` | Dessine un cadre de fenêtre de arg2 x arg3 cases en (arg0, arg1) avec neuf tuiles consécutives : coins, bords et centre. | sûr |
| `void Menu_SetWindowTiles(s32 a0, s32 a1, u16 a2, s32 a3)` | `0x020843e8` | Choisit pour l'écran courant le fond arg0, la première tuile arg2 et la palette arg3 des cadres de fenêtre, et charge le fichier arg1 (0xFFFF = aucun). | sûr |
| `void CSpamMenu_Dtor(M2C_UNK **arg0)` | `0x020887fc` | Destructeur complet du menu de spam CSpamMenu : remet les tables virtuelles, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CSpamMenu_DeletingDtor(M2C_UNK **arg0)` | `0x02088818` | Destructeur de CSpamMenu avec suppression : remet les tables virtuelles puis libère la mémoire du menu. | sûr, original |
| `void CSpamMenu_Stop(void)` | `0x02088848` | Fermeture du menu de spam : efface les fonds et détruit tous les sprites de l'écran courant. | sûr, original |
| `void CSpamMenu_Update(u8 *o)` | `0x02088880` | Mise à jour du menu de spam : après confirmation, une chance sur deux de réussir (texte 0x984, le PNJ viendra à l'hôtel) ou d'être pris (0x985) ; +0x70 = état, +0x6C = PNJ choisi. | sûr, original |
| `void CSpamMenu_Start(Screen *o)` | `0x02088b30` | Ouverture du menu de spam : affiche les portraits des PNJ déjà rencontrés parmi les 15 de gSpamNpcs (0x0212294c), le curseur et les deux boutons ; texte 0x986 si aucun. | sûr, original |
| `M2C_UNK **CNPCButton_Dtor(M2C_UNK **arg0)` | `0x0208910c` | Destructeur complet du bouton de portrait CNPCButton du menu de spam. | sûr, original |
| `M2C_UNK **CNPCButton_DeletingDtor(M2C_UNK **arg0)` | `0x02089130` | Destructeur de CNPCButton avec suppression : nettoie la zone tactile puis libère la mémoire. | sûr, original |
| `M2C_UNK **CActionButton_Dtor(M2C_UNK **arg0)` | `0x0208915c` | Destructeur complet du bouton d'action CActionButton du menu de spam. | sûr, original |
| `M2C_UNK **CActionButton_DeletingDtor(M2C_UNK **arg0)` | `0x02089180` | Destructeur de CActionButton avec suppression : nettoie la zone tactile puis libère la mémoire. | sûr, original |
| `void CNPCButton_OnClick(u8 *o)` | `0x020891ac` | Appui sur un portrait : choisit ce PNJ (menu+0x6C), affiche son nom et place le curseur sur lui. | sûr, original |
| `void CActionButton_OnTouchStart(void *arg0)` | `0x02089234` | Début d'appui sur un bouton d'action : joue l'animation de sprite 0x1669 (bouton enfoncé). | sûr, original |
| `void CActionButton_OnTouchEnd(void *arg0)` | `0x02089260` | Fin d'appui sur un bouton d'action : joue l'animation de sprite 0x166B (bouton relâché). | sûr, original |
| `void CActionButton_OnClick(u8 *arg0)` | `0x0208928c` | Clic sur un bouton du menu de spam : le 1 quitte, le 2 demande confirmation (textes 0x983 et 0x982) avant l'envoi. | sûr, original |
| `void *CArtGallery_DeletingDtor(void *arg0)` | `0x0209cbe0` | Destructeur de l'écran de peinture CArtGallery avec suppression : détruit sa partie IVBlankProcess (+0x24) puis libère la mémoire. | sûr, original |
| `void *CArtGallery_Dtor(void *arg0)` | `0x0209cc28` | Destructeur de l'écran de peinture CArtGallery : détruit sa partie IVBlankProcess (+0x24) sans libérer la mémoire. | sûr, original |
| `void CArtGallery_BrushStroke(A *a, s32 mode, s32 flag)` | `0x0209cf74` | Trace au pinceau de la position précédente à celle du stylet avec le masque 3x3 de +0x44 ; arg1 non nul = gomme (couleur 1), arg2 non nul = début du trait. | sûr |
| `void CArtGallery_UpdateDrag(A *arg0)` | `0x0209d1ec` | Pendant que le stylet glisse, applique l'outil +0x34 : 0 pinceau, 1 gomme, 2 ligne, 4 rectangle, 5 rectangle plein ; les formes repartent de la toile enregistrée. | sûr |
| `void CArtGallery_SelectTool(u8 *arg0, s32 arg1)` | `0x0209d3f8` | Choisit l'un des 10 boutons d'outil (arg1) : change les images des boutons, l'outil +0x34 (0 à 5), la taille +0x40 et le masque de pinceau +0x44, avec le son 0x16A. | sûr |
| `void CArtGallery_Stop(void *arg0)` | `0x0209d638` | Ferme l'écran de peinture : remet la couleur 4, détruit les boutons, libère le fichier de palettes 0x178C et coupe le son du pinceau. | sûr, original |
| `void CArtGallery_Update(A *arg0)` | `0x0209d6a0` | Boucle de l'écran de peinture : stylet sur la zone 192x128 à partir de (32, 8), annulation par échange avec la copie +0x48, et bouton de fin qui affiche le texte 0x988. | sûr, original |
| `void CArtGallery_Start(Obj *o)` | `0x0209db54` | Ouvre l'écran de peinture : charge les fonds 0x178D à 0x178F, crée 10 outils, 2 flèches, 15 couleurs, annuler et terminer, puis copie la toile (48x32) à modifier. | sûr, original |
| `void CArtGallery_SetCanvas(s32 arg0)` | `0x0209e474` | Donne à l'écran de peinture la toile à modifier : arg0 = 48x32 octets, puis couleur +0x600, palette +0x605 et drapeau en cours +0x606 ; rangée dans gArtGallery (0x0213e5a0). | sûr |
| `M2C_UNK **CToolButton_Dtor(M2C_UNK **arg0)` | `0x0209e484` | Destructeur d'un bouton d'outil de l'écran de peinture ; appelle le destructeur de base IActorStylus, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CToolButton_DeletingDtor(M2C_UNK **arg0)` | `0x0209e4a8` | Destructeur d'un bouton d'outil de l'écran de peinture, puis libération de sa mémoire. | sûr, original |
| `M2C_UNK **CPaletteButton_Dtor(M2C_UNK **arg0)` | `0x0209e4d4` | Destructeur d'un bouton de couleur de l'écran de peinture ; appelle le destructeur de base IActorStylus. | sûr, original |
| `M2C_UNK **CPaletteButton_DeletingDtor(M2C_UNK **arg0)` | `0x0209e4f8` | Destructeur d'un bouton de couleur de l'écran de peinture, puis libération de sa mémoire. | sûr, original |
| `M2C_UNK **CArrowButton_Dtor(M2C_UNK **arg0)` | `0x0209e524` | Destructeur d'une flèche de changement de palette de l'écran de peinture ; appelle le destructeur de base IActorStylus. | sûr, original |
| `M2C_UNK **CArrowButton_DeletingDtor(M2C_UNK **arg0)` | `0x0209e548` | Destructeur d'une flèche de changement de palette de l'écran de peinture, puis libération de sa mémoire. | sûr, original |
| `void CToolButton_OnTouchStart(void *arg0)` | `0x0209e574` | Quand le stylet touche un outil, le sélectionne dans l'écran de peinture propriétaire (+0x90) ; le numéro de l'outil est en +0xA. | sûr, original |
| `void CPaletteButton_OnTouchStart(void *arg0)` | `0x0209e588` | Choisit la couleur touchée : déplace le cadre de sélection, joue le son 0xBD et écrit le numéro du bouton + 1 dans la toile (+0x600). | sûr, original |
| `void CArrowButton_OnTouchStart(M2C_UNK arg0)` | `0x0209e600` | Affiche la flèche enfoncée (image 1) quand le stylet la touche. | sûr, original |
| `void CArrowButton_OnTouchMove(u8 *arg0)` | `0x0209e610` | Affiche la flèche enfoncée tant que le stylet reste sur sa zone, relâchée dès qu'il en sort. | sûr, original |
| `void CArrowButton_OnTouchEnd(M2C_UNK arg0)` | `0x0209e650` | Affiche de nouveau la flèche relâchée (image 0) quand le stylet quitte l'écran. | sûr, original |
| `void CArrowButton_OnClick(void *arg0)` | `0x0209e660` | Passe à la palette précédente (bouton 0xC) ou suivante, parmi 16, la charge à l'écran et la retient dans la toile (+0x605) ; son 0x169. | sûr, original |
| `void *CMusicSaveMenu_Dtor(void *arg0)` | `0x020aca7c` | Destructeur de l'écran d'enregistrement des chansons : détruit le groupe de sprites (+0xF4) et le clavier de saisie (+0x2C). | sûr, original |
| `void *CMusicSaveMenu_DeletingDtor(void *arg0)` | `0x020acac4` | Destructeur de l'écran d'enregistrement des chansons, puis libération de sa mémoire. | sûr, original |
| `void CMusicSaveMenu_Stop(u8 *arg0)` | `0x020acf4c` | Ferme l'écran d'enregistrement des chansons : détruit ses boutons et images et libère le son compressé (+0x138). | sûr, original |
| `void CMusicSaveMenu_Update(O *arg0)` | `0x020acfe4` | Gère les trois emplacements, le bouton d'annulation (retour au mixeur) et les touches du clavier de saisie du nom. | sûr, original |
| `void CMusicSaveMenu_Start(Obj *o)` | `0x020ad228` | Ouvre l'écran d'enregistrement : lit les trois noms existants, comprime le son du joueur pour une chanson, dessine titres 0x70C et 0x70D, boutons et clavier. | sûr, original |
| `void *CMusicSaveMenu_Ctor(void *arg0, M2C_UNK arg1, s32 arg2, s32 arg3)` | `0x020ad8c4` | Constructeur de l'écran d'enregistrement des chansons (menu 19) : arg1 = 0 chanson ou 1 sonnerie, arg2 = session du mixeur gardée en +0x104. | sûr, original |
| `M2C_UNK **CRotateButton_Dtor(M2C_UNK **arg0)` | `0x020be59c` | Destructeur du bouton de rotation du menu de placement des meubles ; renvoie l'objet sans le libérer. | sûr, original |
| `M2C_UNK **CRotateButton_DeletingDtor(M2C_UNK **arg0)` | `0x020be5c0` | Détruit le bouton de rotation du menu de placement et libère sa mémoire. | sûr, original |
| `M2C_UNK **CBlueprintStylus_Dtor(M2C_UNK **arg0)` | `0x020be5ec` | Destructeur de la zone tactile du plan de la pièce ; renvoie l'objet sans le libérer. | sûr, original |
| `M2C_UNK **CGridObject_DeletingDtor(M2C_UNK **arg0)` | `0x020be610` | Détruit l'empreinte d'un meuble sur le plan et libère sa mémoire. | sûr, original |
| `void CPlacementMenu_Dtor(M2C_UNK **arg0)` | `0x020be63c` | Destructeur du menu de placement des meubles ; ne fait que remettre les tables virtuelles. | sûr, original |
| `M2C_UNK **CPlacementMenu_DeletingDtor(M2C_UNK **arg0)` | `0x020be658` | Détruit le menu de placement des meubles et libère sa mémoire. | sûr, original |
| `M2C_UNK **CBlueprintStylus_DeletingDtor(M2C_UNK **arg0)` | `0x020be688` | Détruit la zone tactile du plan de la pièce et libère sa mémoire. | sûr, original |
| `M2C_UNK **CGridObject_Dtor(M2C_UNK **arg0)` | `0x020be6b4` | Destructeur de l'empreinte d'un meuble sur le plan ; renvoie l'objet sans le libérer. | sûr, original |
| `s32 CGridObject_DrawOam(u8 *arg0)` | `0x020be6d8` | Dessine l'empreinte d'un meuble sur le plan avec 4 sprites matériels, un par coin, à la position de l'objet et avec sa palette. | sûr, original |
| `void CGridObject_SetSize(u8 *arg0, s32 arg1, s32 arg2)` | `0x020be7a0` | Fixe la taille de l'empreinte en cases (arg1 = largeur, arg2 = hauteur) et choisit la forme et la position des 4 sprites de coins. | sûr |
| `void CObjectButton_OnTouchEnd(u8 *p)` | `0x020be8bc` | Pose le meuble lâché : l'enregistre dans la pièce, le range en poche, ou le remet à sa place d'origine si l'endroit est interdit. | sûr, original |
| `void CObjectButton_OnTouchMove(u8 *arg0)` | `0x020bed68` | Suit le stylet pendant le déplacement d'un meuble : animation de passage, glissement hors du plan ou déplacement case par case. | sûr, original |
| `void CObjectButton_OnTouchStart(Obj *o)` | `0x020bee6c` | Prend un meuble du plan ou de la poche : joue le son 0x16A, affiche son nom, retient sa place d'origine et désactive le bouton de rotation. | sûr, original |
| `void CObjectButton_UpdatePosition(Obj *o, const Vec2 *cam)` | `0x020bf178` | Calcule la place à l'écran du meuble selon sa case et le défilement arg1 du plan ; cache son empreinte s'il est hors de la vue 176x124. | sûr |
| `void CObjectButton_Rotate(u8 *arg0)` | `0x020bf4b4` | Tourne le meuble d'un quart de tour autour de son centre, enregistre la nouvelle direction dans la pièce et déplace l'acteur 3D. | sûr |
| `void CObjectButton_EndTransition(u8 *arg0, s32 arg1)` | `0x020bf658` | Termine l'animation de passage entre liste et plan : affiche soit l'empreinte sur le plan, soit l'icône ; arg1 non nul = stylet levé. | sûr |
| `void CObjectButton_DragIcon(void *arg0)` | `0x020bf818` | Déplace l'icône du meuble hors du plan ; lance le passage au plan quand le stylet y entre et si la pièce contient moins de 14 objets. | sûr |
| `void CObjectButton_DragOnGrid(u8 *arg0)` | `0x020bf8f0` | Déplace un meuble sur les cases de 4 pixels du plan, vérifie la place, colore l'empreinte et montre l'acteur 3D ; les objets muraux sont traités à part. | sûr |
| `void CObjectButton_DragOnWall(Item *p)` | `0x020bfb1c` | Déplace un objet mural : l'accroche au mur le plus proche à moins de 6 cases, vérifie la place et tourne la caméra vers ce mur. | sûr |
| `void CObjectButton_SnapToWall(void *arg0)` | `0x020c0220` | Aligne la case d'un objet mural (+0x14C ou +0x150) sur la position du mur +0x15C, selon la direction +0x168. | sûr |
| `void CObjectButton_AutoScroll(void *arg0)` | `0x020c030c` | Fait défiler le plan de 8 pixels quand le stylet est à moins de 16 pixels du bord ; loin dehors, passe le meuble en icône si la poche a moins de 6 objets. | sûr |
| `u8 CObjectButton_CanPlaceAt(Item *p, s32 x, s32 y, s32 w, s32 h)` | `0x020c0404` | Renvoie 1 si le meuble tient en case (arg1, arg2) avec les demi-tailles arg3, arg4 : sol uniforme, aucun autre meuble, entrée de la pièce libre. | sûr |
| `void CObjectButton_StartTransition(void *arg0)` | `0x020c0708` | Lance l'animation de passage entre plan et liste : cache l'empreinte et l'acteur 3D, joue le son 0x175. | sûr |
| `void CObjectButton_Init(Icon *o)` | `0x020c07d0` | Remplit le bouton avec un objet de la poche (6 places) ou de la pièce (14 places) : acteur 3D, icône, taille, case et direction. | sûr |
| `void *CObjectButton_DeletingDtor(void *arg0)` | `0x020c0bd8` | Détruit le bouton de meuble, son empreinte et l'acteur 3D créé s'il vient encore de la poche, puis libère la mémoire. | sûr, original |
| `void *CObjectButton_Dtor(void *arg0)` | `0x020c0c94` | Détruit le bouton de meuble, son empreinte et l'acteur 3D créé s'il vient encore de la poche, sans libérer le bouton. | sûr, original |
| `void CBlueprintStylus_OnTouchEnd(u8 *arg0)` | `0x020c0d48` | Fin du glissement du plan : le défilement provisoire (+0x50 du menu) devient le défilement réel (+0x48). | sûr, original |
| `void CBlueprintStylus_OnTouchMove(u8 *obj)` | `0x020c0d98` | Fait glisser le plan de la pièce selon l'écart entre le point touché au départ et la position actuelle du stylet. | sûr, original |
| `void CBlueprintStylus_OnTouchStart(void)` | `0x020c0dec` | Début de contact sur le plan de la pièce : ne fait rien. | sûr, original |
| `void CRotateButton_OnTouchEnd(u8 *arg0)` | `0x020c0df0` | Si le stylet est encore sur le bouton, joue le son 0x173 et tourne d'un quart de tour le meuble choisi (+0x11C du menu). | sûr, original |
| `void CRotateButton_OnTouchMove(u8 *arg0)` | `0x020c0e74` | Change l'aspect du bouton de rotation selon que le stylet est dessus ou non, si le bouton est actif (+0x94). | sûr, original |
| `void CRotateButton_OnTouchStart(void *arg0)` | `0x020c0ee8` | Affiche le bouton de rotation enfoncé ; s'il est inactif (+0x94 à 0), joue seulement le son 0x160. | sûr, original |
| `void CPlacementMenu_FadeActors(u8 *arg0)` | `0x020c119c` | Rend peu à peu transparents le joueur et les acteurs de type 2 pendant l'ouverture du menu, selon l'avancement +0x68. | sûr |
| `void CPlacementMenu_StartExit(CamMove *o)` | `0x020c1628` | Lance la sortie du menu : replace le joueur dans la pièce et prépare en 16 images le retour de la caméra à son mode précédent (état 3). | sûr |
| `void CPlacementMenu_MoveObject(Obj *o, s32 b, s32 flag)` | `0x020c1970` | Transfère un objet de la poche vers la pièce (arg2 = 1) ou de la pièce vers la poche (arg2 = 0) ; arg1 = place de départ, décale les listes. | sûr |
| `void CPlacementMenu_ScrollBy(Cam *c, s32 dx, s32 dy)` | `0x020c1c64` | Fait défiler le plan de arg1, arg2 pixels en restant dans ses limites (fenêtre visible de 176x124). | sûr |
| `void CPlacementMenu_DragScroll(Cam *c, Fx32 dx, Fx32 dy)` | `0x020c1d80` | Défilement provisoire du plan pendant un glissement au stylet, borné aux limites ; ignoré si un meuble est tenu ou si le menu n'est pas prêt. | sûr |
| `void CPlacementMenu_Stop(u8 *arg0)` | `0x020c25f4` | Ferme le menu de placement : rend les fichiers du plan, détruit boutons et sprites ; dans la pièce 0x11, active le drapeau 0x23 si l'objet 0x24 est posé. | sûr, original |
| `void CPlacementMenu_Update(Obj *o)` | `0x020c27d0` | Gère l'ouverture, le plan, la vue murale et la sortie (+0x5C), la caméra, la position des boutons et la couleur clignotante ; rouvre le menu 12 à la fin. | sûr, original |
| `void CPlacementMenu_Start(Obj *o)` | `0x020c2eac` | Ouvre le menu de placement : charge le plan et la grille de la pièce, crée 6 boutons de poche, 14 de pièce, le bouton de rotation, et lance la vue de dessus. | sûr, original |

### ov001

Vidéos et construction, 10 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CBuildMenu_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur simple du menu de construction de salles CBuildMenu : remet la table virtuelle de CMenu sans libérer la mémoire. | sûr, original |
| `u8 *CBuildMenu_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur avec suppression du menu de construction de salles CBuildMenu : remet la table virtuelle de CMenu puis libère la mémoire. | sûr, original |
| `void CBuildMenu_CreateButtons(u8 *arg0, s32 arg1)` | `0x02149cb8` | Détruit les cinq boutons +0x24 puis crée ceux de la page arg1 (0 liste, 1 confirmation) à partir de la table data_ov001_0214b1a4. | sûr |
| `void CBuildMenu_ShowConfirm(u8 *arg0, s32 arg1)` | `0x0214a320` | Affiche la demande d'achat (texte 0x95E) de la salle d'indice arg1 dans la liste, avec son nom, son type et son prix. | sûr |
| `void CBuildMenu_UpdateRoomList(Obj *o)` | `0x0214a4ac` | Page liste : gère les flèches de défilement (+0x3C) et le choix d'une salle ; ouvre la confirmation si l'argent suffit, sinon joue le son 0x171. | sûr |
| `void CBuildMenu_ShowRoomList(Obj *o)` | `0x0214a980` | Affiche la page liste avec les salles visibles, nom, type et prix ; celles trop chères sont écrites dans une autre couleur d'encre. | sûr |
| `void CBuildMenu_Stop(void *arg0)` | `0x0214aba8` | Ferme le menu de construction : détruit les cinq boutons et le bouton de sortie, puis envoie le message 2 aux deux acteurs reçus à l'ouverture. | sûr, original |
| `void CBuildMenu_Update(void *arg0)` | `0x0214ac64` | Gère le bouton de sortie du menu de construction puis la page active selon +0x48 : 0 liste des salles, 1 confirmation d'achat. | sûr, original |
| `void CBuildMenu_Start(u8 *arg0)` | `0x0214acfc` | Ouvre le menu de construction : charge les fonds 0x3C7 à 0x3C9, affiche l'argent (texte 0x95B), crée le bouton de sortie et la liste des salles. | sûr, original |
| `void *CBuildMenu_Ctor(void *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x0214b088` | Constructeur du menu de construction (menu 0x20) : garde les deux acteurs arg1 et arg2 en +0xD0 et +0xD4 et vide les boutons. | sûr, original |

### ov002

Boutique, 8 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CBuyMenu_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur simple du menu de magasin CBuyMenu : remet la table virtuelle de CMenu sans libérer la mémoire. | sûr, original |
| `u8 *CBuyMenu_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur avec suppression du menu de magasin CBuyMenu : remet la table virtuelle de CMenu puis libère la mémoire. | sûr, original |
| `void CBuyMenu_Stop(void)` | `0x02149b8c` | Ferme le magasin : réinitialise les fonds, détruit tous les sprites de l'écran courant et rend les commandes au joueur. | sûr, original |
| `void CBuyMenu_Update(Shop *self)` | `0x02149be0` | Gère le magasin : défilement, choix d'un article ou d'un objet de poche, achat au double du prix +0xE, vente au prix simple ; neuf objets de quête sont invendables. | sûr, original |
| `void CBuyMenu_DrawText(u8 *arg0, s32 *arg1)` | `0x0214a8a8` | Redessine les textes du magasin : argent, nom, description et prix de l'article choisi ; active l'achat (+0x25D). L'article 0x16D est à moitié prix le 7 août. | sûr |
| `void CBuyMenu_FillGeneralStore(u8 *arg0)` | `0x0214adfc` | Choisit les 12 articles du magasin général avec la date réelle comme graine ; ajoute l'objet demandé par la quête 0x86D et les deux articles spéciaux State+0x47A0. | sûr |
| `void CBuyMenu_FillFoodShop(u8 *arg0)` | `0x0214b33c` | Remplit les 6 plats fixes selon le vendeur +0x260 : 0x30 Saloon Chick, 0x29 Safari Chick, 0x2F Futo Maki, 0x2E Cannonball Coleman ; articles 0x16D à 0x17F. | sûr |
| `void CBuyMenu_Start(u8 *arg0)` | `0x0214b6f8` | Ouvre le magasin : le vendeur 0x33 (Johnny Smith) donne le magasin général, les autres un stand de nourriture ; charge fonds, boutons et objets de poche. | sûr, original |

### ov005

Musique de l’hôtel, 18 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CHotelMusicMenu_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur simple du menu de musique de l'hôtel CHotelMusicMenu : remet la table virtuelle de CMenu. | sûr, original |
| `u8 *CHotelMusicMenu_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur avec suppression du menu de musique de l'hôtel CHotelMusicMenu : remet la table virtuelle de CMenu puis libère la mémoire. | sûr, original |
| `void CHotelMusicMenu_Stop(void *arg0)` | `0x02149b8c` | Ferme le menu de musique : envoie le message 2 au joueur, libère l'objet utilisé (+0x134 remis à 0) et détruit les huit boutons. | sûr, original |
| `void CHotelMusicMenu_Update(Menu *m)` | `0x02149c50` | Gère le choix de musique : défilement et sélection ; enregistre la musique de la salle courante en State+0x449C+salle et la joue aussitôt. | sûr, original |
| `void CSongButton_SetPressed(void *arg0, s32 arg1)` | `0x0214a180` | Change l'état affiché (+0x8D) du bouton de chanson et lance l'animation de sprite correspondante si l'état est différent. | sûr, original |
| `void CHotelMusicMenu_Start(Menu *o)` | `0x0214a1cc` | Ouvre le choix de musique : liste les trois morceaux du joueur présents sur la carte puis ceux débloqués, cinq visibles, et sélectionne celui de la salle. | sûr, original |
| `void *CHotelMusicMenu_Ctor(void *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x0214a84c` | Constructeur du menu de musique de l'hôtel (menu 0x22) : aucun bouton, aucune chanson et sélection vide (0xFF en +0x70). | sûr, original |
| `M2C_UNK **CPushButton_Dtor(M2C_UNK **arg0)` | `0x0214a8a4` | Destructeur du bouton simple CPushButton, utilisé pour les flèches et la sortie du menu de musique : nettoie sa base IActorStylus. | sûr, original |
| `M2C_UNK **CPushButton_DeletingDtor(M2C_UNK **arg0)` | `0x0214a8c8` | Destructeur avec suppression du bouton simple CPushButton : nettoie sa base IActorStylus puis libère la mémoire. | sûr, original |
| `M2C_UNK **CSongButton_Dtor(M2C_UNK **arg0)` | `0x0214a8f4` | Destructeur du bouton de chanson CSongButton : nettoie sa base IActorStylus sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CSongButton_DeletingDtor(M2C_UNK **arg0)` | `0x0214a918` | Destructeur avec suppression du bouton de chanson CSongButton : nettoie sa base IActorStylus puis libère la mémoire. | sûr, original |
| `void CPushButton_OnTouchStart(void **arg0)` | `0x0214a944` | Au début du toucher, passe le bouton simple à l'état enfoncé en appelant SetPressed avec 1. | sûr, original |
| `void CPushButton_OnClick(void **arg0)` | `0x0214a968` | Quand le clic est validé, relève le bouton simple en appelant SetPressed avec 0. | sûr, original |
| `void CPushButton_OnTouchMove(VA *arg0)` | `0x0214a98c` | Pendant le glissement, enfonce ou relève le bouton selon que le stylet (+0x80, +0x84) est dans sa zone +0x74. | sûr, original |
| `void CPushButton_SetPressed(void *arg0, s32 arg1)` | `0x0214a9d4` | Change l'état enfoncé (+0x8D) du bouton simple et joue l'animation de sprite correspondante, seulement si l'état est différent. | sûr, original |
| `void CSongButton_OnTouchStart(void **arg0)` | `0x0214aa30` | Au début du toucher, passe le bouton de chanson à l'état enfoncé en appelant SetPressed avec 1. | sûr, original |
| `void CSongButton_OnClick(void *arg0)` | `0x0214aa54` | Quand le clic est validé, marque la chanson comme sélectionnée (+0x8E = 1) ; le bouton reste alors enfoncé. | sûr, original |
| `void CSongButton_OnTouchMove(VA *arg0)` | `0x0214aa60` | Pendant le glissement, enfonce ou relève le bouton selon la position du stylet, sauf si la chanson est déjà sélectionnée (+0x8E). | sûr, original |

### ov007

Mentions légales, 5 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CLegalMenu_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur simple de l'écran des mentions légales CLegalMenu : remet la table virtuelle de CMenu. | sûr, original |
| `u8 *CLegalMenu_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur avec suppression de l'écran des mentions légales CLegalMenu : remet la table virtuelle de CMenu puis libère la mémoire. | sûr, original |
| `void CLegalMenu_Stop(void)` | `0x02149b8c` | Ferme l'écran des mentions légales en réinitialisant toutes les couches de fond des deux écrans. | sûr, original |
| `s32 CLegalMenu_Update(void *arg0)` | `0x02149be4` | Attend la fin du délai +0x18 ou l'appui sur une touche, puis ouvre les menus 0x18 et 0x2E sur les deux écrans. | sûr, original |
| `void CLegalMenu_Start(u8 *arg0)` | `0x02149c7c` | Affiche l'image légale 0x1390 sur les deux écrans et règle le délai +0x18 à 100 images. | sûr, original |

### ov011

Ov011, 6 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CNoteMenu_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur complet du menu des notes à lire : remet seulement les tables virtuelles, sans libérer la mémoire. | sûr, original |
| `u8 *CNoteMenu_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur du menu des notes avec suppression : remet la table virtuelle de base puis libère la mémoire. | sûr, original |
| `void CNoteMenu_Stop(u8 *arg0)` | `0x02149b8c` | Ferme la note : détruit le bouton, prévient l'acteur +0x28 par le message 2, puis fait apparaître le groupe +0x2E et lance le script +0x2F s'ils sont non nuls. | sûr, original |
| `void CNoteMenu_Update(u8 *arg0)` | `0x02149c34` | Attend le bouton tactile ou la touche A, joue le son 0x160 puis revient au menu principal 0xC. | sûr, original |
| `void CNoteMenu_Start(u8 *arg0)` | `0x02149cac` | Affiche la note : décors 0x1042 et 0x1041, puis le texte dont le numéro est en +0x2C ; les textes 0x4A8, 0x509 et 0x657 reçoivent le nom gardé en State+0x53. | sûr, original |
| `void *CNoteMenu_Ctor(void *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x02149f94` | Constructeur du menu de note (menu 33) : arg1 = numéro du texte, arg2 = acteur à prévenir, arg3 = groupe à créer (octet bas) et script à lancer (octet suivant). | sûr, original |

### ov014

Ov014, 22 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `M2C_UNK **CNavButton_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur complet d'un bouton de navigation du panneau de statistiques : appelle le destructeur de base IActorStylus. | sûr, original |
| `M2C_UNK **CNavButton_DeletingDtor(M2C_UNK **arg0)` | `0x02149b64` | Destructeur d'un bouton de navigation du panneau de statistiques avec suppression : destructeur de base puis libération de la mémoire. | sûr, original |
| `void CStatPanelMenu_Dtor(M2C_UNK **arg0)` | `0x02149b90` | Destructeur complet du panneau de statistiques : remet seulement les tables virtuelles, sans libérer la mémoire. | sûr, original |
| `u8 *CStatPanelMenu_DeletingDtor(u8 *obj)` | `0x02149bac` | Destructeur du panneau de statistiques avec suppression : remet la table virtuelle de base puis libère la mémoire. | sûr, original |
| `void CScreenStats_Open(u8 *arg0)` | `0x02149bdc` | Ouvre la page des statistiques de jeu : crée ses 4 icônes en colonne, tous les 40 pixels, à gauche des lignes de texte. | sûr, original |
| `void CScreenStats_Draw(s32 arg0, s32 arg1)` | `0x02149cb0` | Écrit les 4 compteurs de State+0x74 (extraterrestres, bandits, gains d'aspirateur, gains du détecteur, textes 0x7DC à 0x7DF) ; un nombre trop grand affiche le texte 0x7DB. | sûr, original |
| `void CScreenSkills_Open(Obj *o)` | `0x02149d78` | Ouvre la page des compétences : crée 5 icônes et 5 jauges dont l'image suit le niveau lu dans State+0x5B à +0x5F. | sûr, original |
| `s32 CScreenSkills_Draw(s32 arg0, s32 arg1)` | `0x02149eec` | Écrit les noms des 5 compétences (textes 0x95F à 0x963 : créativité, affaires, corps, charisme, mécanique), une ligne tous les 32 pixels. | sûr, original |
| `void CScreenHotel_Open(u8 *arg0)` | `0x02149f6c` | Ouvre la page de l'hôtel : crée ses 5 icônes en colonne, une tous les 32 pixels, devant les lignes de texte. | sûr, original |
| `void CScreenHotel_Draw(s32 unused, s32 arg1)` | `0x0214a02c` | Écrit la page de l'hôtel : score, clients reçus (State+0x84), argent gagné (+0x2F64), dépensé (+0x2F68) et bénéfice net avec son signe. | sûr, original |
| `void CScreenAspirations_Open(Obj *o)` | `0x0214a254` | Ouvre la page d'aspiration : icône de l'aspiration (State+0x68), jauge de progression et niveau de santé mentale (State+0x6C), avec leurs palettes. | sûr, original |
| `void CScreenAspirations_Draw(void *unused0, s32 arg1)` | `0x0214a4b4` | Écrit le nom de l'aspiration choisie (texte 0x7CA + State+0x68), son avantage (0x7CE et suivants) et la façon de progresser (0x7D2 et suivants). | sûr, original |
| `void CScreenMain_Open(Obj *o)` | `0x0214a590` | Ouvre la page d'accueil du panneau : crée 4 boutons (1 aspirations, 2 hôtel, 3 compétences, 4 statistiques) disposés en carré. | sûr, original |
| `void CScreenMain_Draw(s32 arg0, s32 arg1)` | `0x0214a850` | Écrit sous les 4 boutons d'accueil leurs titres centrés (textes 0x7C6 à 0x7C9) : aspirations, hôtel, compétences et statistiques. | sûr, original |
| `void IStatScreen_OpenWithBackButton(void *arg0)` | `0x0214a924` | Ouvre une page du panneau de statistiques : crée en haut à droite le bouton de retour vers la page +4 (5 = quitter), puis appelle Open. | sûr |
| `void CNavButton_OnTouchEnd(void *arg0)` | `0x0214aa20` | Fin du toucher : remet l'image normale et, si le stylet est encore dans la zone, va à la page indiquée par le numéro du bouton (+0xA). | sûr, original |
| `void CNavButton_OnTouchMove(void *arg0)` | `0x0214aa74` | Pendant le toucher, montre l'image enfoncée ou normale du bouton selon que le stylet est dans sa zone ou non. | sûr, original |
| `void CNavButton_OnTouchStart(u8 *arg0)` | `0x0214aab4` | Début du toucher d'un bouton du panneau : joue le son 0x159 et montre l'image enfoncée. | sûr, original |
| `void CStatPanelMenu_GoToScreen(u8 *arg0, s32 arg1)` | `0x0214aadc` | Change de page (arg1 = 0 à 4) avec fondu, ou ferme le panneau si arg1 = 5 ; la page 4 offre une tenue (texte 0x996) à 25 extraterrestres, puis à 25 bandits. | sûr |
| `void CStatPanelMenu_Stop(void)` | `0x0214ac7c` | Ferme le panneau de statistiques : réinitialise les décors et détruit tous les acteurs de l'écran courant. | sûr, original |
| `void CStatPanelMenu_Update(Obj *o)` | `0x0214acb4` | Gère le fondu de 16 images entre deux pages : état 1, disparition puis destruction des icônes ; état 2, ouverture et affichage de la page +0x38. | sûr, original |
| `void CStatPanelMenu_Start(Obj *o)` | `0x0214ae8c` | Ouvre le panneau de statistiques : crée ses 5 pages (+0x24 : accueil, aspirations, hôtel, compétences, statistiques) et écrit d'avance le texte de chacune. | sûr, original |

### ov016

Ov016, 10 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CTitleSceenMenu_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur complet de l'écran titre : remet seulement les tables virtuelles, sans libérer la mémoire. | sûr, original |
| `u8 *CTitleSceenMenu_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur de l'écran titre avec suppression : remet la table virtuelle de base puis libère la mémoire. | sûr, original |
| `void CTitleSceenMenu_ClearSelection(void *arg0)` | `0x02149b8c` | État 4 de l'écran titre : remet le choix courant +0x26 à -1 ; aucun passage vers cet état n'apparaît dans les autres fonctions du module. | probable |
| `void CTitleSceenMenu_UpdateButtons(u8 *arg0)` | `0x02149b98` | État 3 de l'écran titre : gère les 4 boutons tactiles, 0 créer un Sim (menu 0xA), 1 charger (0x19), 2 options (0x1C), 3 sans fil (0x1B). | sûr |
| `void CTitleSceenMenu_FadeInButtons(u8 *arg0)` | `0x02149ed4` | État 2 de l'écran titre : écrit les noms des 4 boutons (textes 6, 7, 0x27 et 9), charge le fond 0x1EC0 et fait apparaître l'ensemble en 16 images. | sûr |
| `void CTitleSceenMenu_CreateButtons(u8 *arg0)` | `0x0214a15c` | État 1 de l'écran titre : charge le décor 0x1EC1, prépare le fondu et crée les 4 boutons, chacun en version normale (+0x28) et enfoncée (+0x38). | sûr |
| `void CTitleSceenMenu_WaitForTouch(void *arg0)` | `0x0214a4f0` | État 0 de l'écran titre : attend un toucher de l'écran, joue le son 0x159, cache l'invitation et passe à l'état 1 (+0x25). | sûr |
| `void CTitleSceenMenu_Stop(void)` | `0x0214a5a4` | Ferme l'écran titre : réinitialise les décors et le mélange des deux écrans, puis détruit les acteurs de l'écran des boutons. | sûr, original |
| `void CTitleSceenMenu_Update(u8 *arg0)` | `0x0214a630` | Appelle la fonction de l'état courant (+0x25) dans la table gTitleStates (0x0214ab1c) : attente, création, fondu, boutons, remise à zéro du choix. | sûr, original |
| `void CTitleSceenMenu_Start(u8 *arg0)` | `0x0214a658` | Ouvre l'écran titre : décor selon la langue (table gTitleImages (0x0214ab90)), musique 0, décors 0x1EBE et 0x1EBF sur l'autre écran et invitation à toucher (texte 5). | sûr, original |
