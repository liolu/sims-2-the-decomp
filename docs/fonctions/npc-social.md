# Personnages, humeurs et téléphone

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

57 fiches de 0x2C octets à State+0x21DC : salle +4, état +0x10 (0 absent, 1 attend à l'accueil, 5 client, 0xA visiteur, 9 ennemi), numéro +0x18, humeur +0x1A, niveau d'amitié +0x1B, points d'amitié +0x1C (-100 à 100). `Npc_UpdateAll` (`0x02079e70`) les fait vivre. Les clients téléphonent grâce aux fonctions `GuestEvent_...`, une par texte et par humeur.

### Pour un mod

- **Amitié** : `Npc_AddFriendship` (`0x0208282c`) (fiche, points). **Humeur** : `Npc_SetMood` (`0x020828ac`) (fiche, 0 neutre, 1 colère, 2 romantique, 3 triste, 4 loufoque, 1).
- **Nom d'un personnage** : `Npc_GetName` (`0x02082810`).
- **Faire appeler quelqu'un** : `Npc_SendPhoneCall` (`0x020787e0`) (texte 0x853 et suivants).
- **Duel social** : `SocialGame_ResolveChoice` (`0x020b0700`) calcule les points ; table des coups à `0x02125ea8`.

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
	local state = lire(0x0213e434)
	if nouveau and state then
		for i = 0, 56 do nds.call(0x0208282c, state + 0x21DC + i * 0x2C, 100) end
	end
end)
```

## Toutes les fonctions

292 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [ov006](#ov006).

### main

Module principal, toujours chargé, 282 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `s32 CRebootAIControllerParams_Dtor(s32 arg0)` | `0x0201c69c` | Destructeur des paramètres de CRebootAIController : appelle seulement le destructeur de base et renvoie l’adresse reçue. | sûr |
| `s32 CNPCController_GetParams(s32 arg0)` | `0x0201e290` | Renvoie l’adresse des paramètres (+0x18) du contrôleur général des PNJ (type 5). | sûr, original |
| `u32 CNPCController_OnMessage(u32 arg0, u32 arg1)` | `0x0201e298` | Ignore tous les messages et renvoie toujours 0 : les vraies réactions sont dans les contrôleurs ajoutés selon le PNJ. | sûr, original |
| `void CNPCController_Update(void)` | `0x0201e2b0` | Fonction vide : le comportement du PNJ est entièrement confié au contrôleur ajouté par le constructeur. | sûr, original |
| `void CNPCController_SetParams(s32 arg0, s32 arg1)` | `0x0201e2b4` | Règle le contrôleur général des PNJ (type 5) : copie l’indicateur +0x10 et les deux valeurs +0x14 et +0x18 ; leur rôle dans cette classe est inconnu. | probable, original |
| `u8 **CNPCController_DeletingDtor(u8 **arg0)` | `0x0201e2f0` | Destructeur avec suppression du contrôleur général des PNJ (type 5) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `M2C_UNK **CNPCController_Dtor(M2C_UNK **arg0)` | `0x0201e328` | Destructeur du contrôleur général des PNJ (type 5) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `void *CNPCController_Ctor(Obj *a, u8 *b)` | `0x0201e358` | Constructeur du contrôleur général des PNJ (type 5) : selon l’id, ajoute vache, fantôme, ennemi, vendeur, Xizzle ou CGuisseppiController par défaut. | sûr, original |
| `void *CNPCControllerParams_Ctor(void *arg0)` | `0x0201e774` | Constructeur des paramètres de CNPCController : +0x10 à 1 et valeurs +0x14 et +0x18 à 9 ; leur rôle exact est inconnu. | probable |
| `M2C_UNK **CGuisseppiController_Dtor(M2C_UNK **arg0)` | `0x0201e7b0` | Destructeur du contrôleur du comportement ordinaire des PNJ de l’hôtel (type 0xC) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CGuisseppiController_DeletingDtor(u8 **arg0)` | `0x0201e7e0` | Destructeur avec suppression du contrôleur du comportement ordinaire des PNJ de l’hôtel (type 0xC) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CGuisseppiController_GetParams(s32 arg0)` | `0x0201e818` | Renvoie l’adresse des paramètres (+0x18) du contrôleur du comportement ordinaire des PNJ de l’hôtel (type 0xC). | sûr, original |
| `void CGuisseppiController_StartReactToMess(u8 *arg0)` | `0x0201e820` | Envoie le PNJ vers l’objet visé (+0x44), sale ou gênant, puis joue l’animation 0x128 ; une chance sur quatre de passer à l’humeur 1. | probable |
| `void CGuisseppiController_StartLookAtObject(u8 *arg0)` | `0x0201e97c` | Envoie le PNJ à 10.0 de l’objet visé (+0x44), le tourne vers lui et joue l’animation 0x56. | sûr |
| `void CGuisseppiController_StartVandalize(u8 *arg0, Actor *arg1, Actor *arg2)` | `0x0201ea94` | Fait dégrader un meuble par le PNJ : il s’approche, joue l’animation 0x55, puis arg1 disparaît en fondu pendant que arg2 apparaît. | probable |
| `s32 CGuisseppiController_StartLeaveByDoor(u8 *arg0, u8 *arg1)` | `0x0201ecf8` | Fait sortir le PNJ : marche vers arg1, ouverture de la porte (+0x48, message 0x26), fondu puis suppression de l’acteur. | sûr |
| `s32 CGuisseppiController_StartUseObject(void *arg0, void *arg1)` | `0x0201ef68` | Recopie les paramètres arg1 d’un objet utilisable, y met la position de l’objet visé et empile un CUseObjectController (type 0x14). | sûr |
| `s32 CGuisseppiController_OnMessage(Obj *a0, s32 code, s32 a2)` | `0x0201f190` | Réactions d’un PNJ d’hôtel : 8 rencontre, 0xB conversation, 0xD utiliser un objet, 0x1F sortir, 0x57 objet atteint, 0x5E changer la musique, 0x5F humeur. | sûr, original |
| `s32 CGuisseppiController_OnReachObject(Obj *o, Actor *a)` | `0x0201f768` | Choisit l’action devant l’objet arg1 d’après la table gGuisseppiObjectActions (0x0211d850) (id, réaction 0 à 4, colonne) : utiliser, regarder, critiquer, prendre une brochure ou, à l’humeur 1, dégrader. | sûr |
| `void CGuisseppiController_Update(Obj *o)` | `0x0201ff64` | Cerveau des PNJ : frayeur devant le costume de rat ou le fantôme, sortie par une porte, salut au joueur, visite d’un objet au hasard ou promenade. | sûr, original |
| `void CGuisseppiController_SetParams(s32 arg0, s32 arg1)` | `0x02021080` | Règle le contrôleur du comportement ordinaire des PNJ de l’hôtel (type 0xC) : copie l’indicateur +0x10 et les deux valeurs +0x14 et +0x18 ; leur rôle dans cette classe est inconnu. | probable, original |
| `void *CGuisseppiController_Ctor(void *arg0, void *arg1)` | `0x020210bc` | Constructeur du contrôleur du comportement ordinaire des PNJ de l’hôtel (type 0xC) : aucun objet visé (+0x44), aucune porte (+0x48), puis lance une promenade au hasard (type 0xA). | sûr, original |
| `void *CGuisseppiControllerParams_Ctor(void *arg0)` | `0x02021184` | Constructeur des paramètres de CGuisseppiController : +0x10 à 1 et valeurs +0x14 et +0x18 à 9 ; leur rôle exact est inconnu. | probable |
| `M2C_UNK **CGoonController_Dtor(M2C_UNK **arg0)` | `0x020211c0` | Destructeur du contrôleur des bandits, aliens et robots ennemis (type 0x2F) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CGoonController_DeletingDtor(u8 **arg0)` | `0x020211f0` | Destructeur avec suppression du contrôleur des bandits, aliens et robots ennemis (type 0x2F) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CGoonController_GetParams(s32 arg0)` | `0x02021228` | Renvoie l’adresse des paramètres (+0x18) du contrôleur des bandits, aliens et robots ennemis (type 0x2F). | sûr, original |
| `void CGoonController_OnActivate(void *arg0)` | `0x02021230` | Remet le champ +0x29 à -1 quand le contrôleur prend la main ; le rôle exact de ce champ est inconnu. | probable, original |
| `void CGoonController_StartSurrender(u8 *arg0)` | `0x0202123c` | Reddition d’un ennemi : avance la mission de sa bande, compte la capture (State +0x74 aliens, +0x78 autres), anime 0x7F, puis fondu et suppression. | sûr |
| `s32 CGoonController_AddAlert(P *p, s8 delta, s32 send)` | `0x02021508` | Ajoute arg1 au niveau d’alerte (+0x28, maximum 40) ; au passage de 10, affiche une bulle, prévient un autre ennemi si arg2 et renvoie 1. | sûr |
| `s32 CGoonController_ScareVictim(u8 *arg0, s32 arg1)` | `0x0202167c` | Message 0x24 : fait jouer à la victime arg1 les animations 0x12 puis 0x13 et la tourne vers l’ennemi ; renvoie 0. | sûr |
| `s32 CGoonController_OnDefeated(u8 *self)` | `0x02021724` | Message 0x46 : ennemi vaincu, crée un effet de coup au hasard (objets 0x117 à 0x119), puis lance la reddition ou la fuite selon l’id. | sûr |
| `s32 CGoonController_OnStunned(u8 *arg0)` | `0x02021908` | Message 0x45 : ennemi étourdi, attache l’effet de sa bande (objets 0x10F à 0x113) et joue plusieurs fois l’animation 0x78. | sûr |
| `s32 CGoonController_OnHit(u8 *a)` | `0x02021ac4` | Message 0x44 : ennemi touché, libère sa victime (+0x44), pose +0x3E et le fait fuir en courant à l’opposé du joueur. | sûr |
| `s32 CGoonController_OnMessage(u8 *arg0, s32 arg1, u8 *arg2)` | `0x02021cfc` | Réactions d’un ennemi : 0x22 alerte, 0x43 immobilisé, 0x44 touché, 0x45 étourdi, 0x46 vaincu, 0x47 à 0x49 lisent ses états, 0x5D flaque. | sûr, original |
| `void CGoonController_EscapeWithCart(Act *self)` | `0x020223bc` | Fuite des bandits 0x1C à 0x1F : crée un chariot (objet 0x11A), le pousse, monte dedans puis disparaît avec lui. | sûr |
| `void CGoonController_EscapeWithPropeller(u8 *arg0)` | `0x0202283c` | Fuite des robots : sort une hélice (objet 0x11B), joue les animations 0x79 à 0x7E et supprime l’ennemi ; pose +0x40. | sûr |
| `void CGoonController_EscapeWithLadder(void *arg0)` | `0x02022a00` | Fuite des truands 0x18 à 0x1B : sort une échelle (objet 0x114), joue l’animation 0x7E avec le son 3 de la bande, puis supprime l’ennemi. | sûr |
| `void CGoonController_EscapeByTeleport(void *arg0)` | `0x02022adc` | Fuite des aliens : effet de téléportation (objet 0x116), animations 0x79, 0x7A, 0x81 et 0x82, puis suppression de l’ennemi. | sûr |
| `void CGoonController_EscapeXizzle(void *arg0)` | `0x02022c90` | Fuite de l’empereur Xizzle (PNJ 1) : joue l’animation 0x79 avec le son 3 de la bande puis supprime l’acteur ; pose +0x40. | sûr |
| `void CGoonController_StartHarassNpc(u8 *arg0, s32 arg1)` | `0x02022d40` | Attaque le PNJ arg1 : retire son contrôleur 5, s’en approche, l’effraie (message 0x24), joue 0x75 et 0x76, puis le libère (message 0x23). | sûr |
| `void CGoonController_XizzleHarassNpc(u8 *arg0, s32 arg1)` | `0x02022f0c` | Version Xizzle de l’attaque d’un PNJ : sort le pistolet laser (objets 0x122 et 0x123), joue l’animation 0xB3, puis libère la victime. | sûr |
| `void CGoonController_CatchPlayer(u8 *arg0)` | `0x020230f4` | L’ennemi attrape le joueur : caméra en état 3, animations 0x75 et 0x76, puis contrôleur d’échec 0x33 avec la cause 0 (aliens) ou 8. | sûr |
| `void CGoonController_XizzleCatchPlayer(u8 *arg0)` | `0x0202339c` | Version Xizzle de la capture du joueur : pistolet laser, animation 0xB3, son 0x24D et contrôleur d’échec 0x33 de cause 0. | sûr |
| `s32 CGoonController_GetGoonType(void *arg0)` | `0x020235a0` | Renvoie la bande selon l’id : 0 aliens (0, 0x20-0x23), 1 robots (0x24-0x27), 2 bandits (0x1C-0x1F), 3 truands (0x18-0x1B), 4 Xizzle, 5 autre. | sûr |
| `void CGoonController_ChaseOrFleePlayer(Act *o)` | `0x02023620` | Selon l’alerte (+0x28) : marche vers le joueur dès 9, court dès 19 ; si le joueur porte le costume de rat, fuit à l’opposé, sauf les robots. | sûr |
| `void CGoonController_StartEscape(void *arg0)` | `0x02023bc8` | Libère la victime, retire l’objet tenu et lance la fuite propre à la bande : chariot, hélice, téléportation, etc. ; pose +0x40. | sûr |
| `void CGoonController_ShootLaserAtPlayer(Act *o)` | `0x02023d24` | Tir laser sur le joueur : crée le rayon (objet 0x124) et l’impact (0x125), joue 0xB9, impose 150 images d’attente et baisse probablement une jauge du joueur. | sûr |
| `void CGoonController_UpdatePatrol(Act *o)` | `0x020241ec` | Patrouille : attaque parfois un PNJ proche, capture le joueur à 15.0, et augmente l’alerte s’il est vu de face ou court à proximité. | sûr |
| `s32 CGoonController_OnTurnedToPuddle(u8 *arg0)` | `0x020246b4` | Message 0x5D : élimine l’ennemi, joue l’animation 0x80 et le remplace par une flaque (objet 0x115), puis compte un alien capturé (State +0x74). | probable |
| `void CGoonController_Update(s32 arg0)` | `0x02024808` | Fait patrouiller l’ennemi ; après un coup, lance sa fuite, sauf pour les robots qui reprennent la patrouille. Décompte aussi le délai de tir (+0x48). | sûr, original |
| `void CGoonController_SetParams(s32 arg0)` | `0x020248b4` | Règle le contrôleur des bandits, aliens et robots ennemis (type 0x2F) : ne copie que les paramètres de base ; aucun réglage propre à la classe. | sûr, original |
| `void *CGoonController_Ctor(void *arg0, void *arg1)` | `0x020248c4` | Constructeur du contrôleur des bandits, aliens et robots ennemis (type 0x2F) : alerte (+0x28), états touché, étourdi et vaincu (+0x3E à +0x40), victime (+0x44) et délai de tir (+0x48) à zéro. | sûr, original |
| `s32 CGoonControllerParams_Ctor(s32 arg0)` | `0x0202496c` | Constructeur des paramètres de CGoonController : aucun réglage propre au-delà du type. | sûr |
| `M2C_UNK **CCowController_Dtor(M2C_UNK **arg0)` | `0x02024990` | Destructeur du contrôleur des vaches et taureaux (type 0x2A) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CCowController_DeletingDtor(u8 **arg0)` | `0x020249c0` | Destructeur avec suppression du contrôleur des vaches et taureaux (type 0x2A) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CCowController_GetParams(s32 arg0)` | `0x020249f8` | Renvoie l’adresse des paramètres (+0x18) du contrôleur des vaches et taureaux (type 0x2A). | sûr, original |
| `s32 CCowController_RestartWander(u8 *obj, u8 *arg1)` | `0x02024a00` | Message 3 : relance la promenade lente de la vache, ou renvoie le message 3 à l’acteur arg1 si elle est déjà occupée. | sûr |
| `s32 CCowController_StartTipping(void *arg0, void *arg1)` | `0x02024ac4` | Message 0x4A : amène le joueur arg1 au point d’utilisation le plus proche, joue 0x15, puis fait basculer la vache (message 0x5B) du bon côté. | probable |
| `s32 CCowController_OnMessage(Obj *obj, s32 code, s32 arg)` | `0x02024c9c` | Réactions de la vache : 0x4A la basculer, 0x5B animations de chute, 0x5A avec du chocolat (0x13E) change sa peau (fichier 0x7FB), 8 rencontre. | sûr, original |
| `void CCowController_Update(u8 *o)` | `0x02024ff8` | Décompte +0x38 et relance la promenade lente au hasard si la vache n’a plus de contrôleur 0xA et n’est pas occupée (+0x36). | sûr, original |
| `void CCowController_SetParams(s32 arg0, s32 arg1)` | `0x020250a8` | Règle le contrôleur des vaches et taureaux (type 0x2A) : copie l’indicateur +0x10 et les deux valeurs +0x14 et +0x18 et efface +0x36 ; leur rôle dans cette classe est inconnu. | probable, original |
| `u8 *CCowController_Ctor(u8 *obj, u8 *params)` | `0x020250ec` | Constructeur du contrôleur des vaches et taureaux (type 0x2A) : lance une promenade au hasard lente (0.3) sans les animations propres au personnage. | sûr, original |
| `void *CCowControllerParams_Ctor(void *arg0)` | `0x020251cc` | Constructeur des paramètres de CCowController : +0x10 à 1 et valeurs +0x14 et +0x18 à 9 ; leur rôle exact est inconnu. | probable |
| `M2C_UNK **CGhostController_Dtor(M2C_UNK **arg0)` | `0x02025208` | Destructeur du contrôleur du fantôme (type 0x2B) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CGhostController_DeletingDtor(u8 **arg0)` | `0x02025238` | Destructeur avec suppression du contrôleur du fantôme (type 0x2B) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CGhostController_GetParams(s32 arg0)` | `0x02025270` | Renvoie l’adresse des paramètres (+0x18) du contrôleur du fantôme (type 0x2B). | sûr, original |
| `void CGhostController_StartGoToFridge(u8 *arg0)` | `0x02025278` | Choisit au hasard un objet proche ; si c’est un frigo libre (table gFridgeObjects (0x0211e180)), le fantôme y va et s’envoie le message 0x57. | sûr |
| `void CGhostController_HauntSocial(u8 *arg0)` | `0x020253f4` | Pendant une rencontre du joueur, se place à côté de l’interlocuteur, joue l’animation 0xB2 et baisse de 10.0 une jauge de la rencontre. | sûr |
| `s32 CGhostController_OnMessage(void *arg0, s32 arg1, void *arg2)` | `0x020256e4` | Réactions du fantôme : 0x1F quitter la salle, 0xE utiliser le frigo (contrôleur 0x20), 0x57 frigo atteint, lui envoie alors le message 0xA. | sûr, original |
| `void CGhostController_Update(void *arg0)` | `0x020258ac` | Perturbe la rencontre du joueur en cours, visite parfois un frigo, sinon se promène au hasard. | sûr, original |
| `void CGhostController_SetParams(s32 arg0, s32 arg1)` | `0x020259f8` | Règle le contrôleur du fantôme (type 0x2B) : copie l’indicateur +0x10 et les deux valeurs +0x14 et +0x18 ; leur rôle dans cette classe est inconnu. | probable, original |
| `void *CGhostController_Ctor(void *arg0, void *arg1)` | `0x02025a34` | Constructeur du contrôleur du fantôme (type 0x2B) : aucun frigo visé (+0x40) et pas de perturbation en cours (+0x54). | sûr, original |
| `void *CGhostControllerParams_Ctor(void *arg0)` | `0x02025ad4` | Constructeur des paramètres de CGhostController : +0x10 à 1 et valeurs +0x14 et +0x18 à 9 ; leur rôle exact est inconnu. | probable |
| `M2C_UNK **CNotGoonCommanderController_Dtor(M2C_UNK **arg0)` | `0x02025b10` | Destructeur du contrôleur de l’empereur Xizzle allié, PNJ 0x38 (type 0x4B) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CNotGoonCommanderController_DeletingDtor(u8 **arg0)` | `0x02025b40` | Destructeur avec suppression du contrôleur de l’empereur Xizzle allié, PNJ 0x38 (type 0x4B) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CNotGoonCommanderController_GetParams(s32 arg0)` | `0x02025b78` | Renvoie l’adresse des paramètres (+0x18) du contrôleur de l’empereur Xizzle allié, PNJ 0x38 (type 0x4B). | sûr, original |
| `s32 CNotGoonCommanderController_OnMessage(void *arg0, s32 arg1, M2C_UNK arg2)` | `0x02025b80` | Réagit au message 5 (pause de 100 images en +0x3C) et au message 0x24 (effrayer la victime) ; renvoie 0. | sûr, original |
| `s32 CNotGoonCommanderController_ScareVictim(u8 *arg0, void *arg1)` | `0x02025bd8` | Message 0x24 : fait jouer à la victime arg1 les animations 0x12 puis 0x13 et la tourne vers Xizzle ; renvoie 0. | sûr |
| `void CNotGoonCommanderController_StartZapNpc(u8 *arg0)` | `0x02025c80` | Vise le PNJ disponible le plus proche, retire son contrôleur 5, s’en approche et tire au pistolet laser (objets 0x122 et 0x123, animation 0xB3). | sûr |
| `void CNotGoonCommanderController_StartVisitObject(void *arg0)` | `0x02025f04` | Choisit au hasard un objet proche (+0x44), marche jusqu’à lui et joue l’animation 0x55 avec le son 0x246. | sûr |
| `void CNotGoonCommanderController_Update(u8 *arg0)` | `0x02025ff8` | Toutes les 200 images, vise un PNJ (une chance sur quatre) ou visite un objet ; libère l’ancienne victime et se promène entre-temps. | sûr, original |
| `void CNotGoonCommanderController_SetParams(s32 arg0, s32 arg1)` | `0x02026138` | Règle le contrôleur de l’empereur Xizzle allié, PNJ 0x38 (type 0x4B) : copie l’indicateur +0x10 et les deux valeurs +0x14 et +0x18 ; leur rôle dans cette classe est inconnu. | probable, original |
| `void *CNotGoonCommanderController_Ctor(void *arg0, void *arg1)` | `0x02026174` | Constructeur du contrôleur de l’empereur Xizzle allié, PNJ 0x38 (type 0x4B) : aucune victime (+0x34), aucun objet visé (+0x44) et délai d’action nul (+0x48). | sûr, original |
| `void *CNotGoonCommanderControllerParams_Ctor(void *arg0)` | `0x02026208` | Constructeur des paramètres de CNotGoonCommanderController : +0x10 à 1 et valeurs +0x14 et +0x18 à 9 ; leur rôle exact est inconnu. | probable |
| `M2C_UNK **CRebootAIController_Dtor(M2C_UNK **arg0)` | `0x02026244` | Destructeur du contrôleur qui relance le comportement d’un personnage (type 0x49) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CRebootAIController_DeletingDtor(u8 **arg0)` | `0x02026274` | Destructeur avec suppression du contrôleur qui relance le comportement d’un personnage (type 0x49) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CRebootAIController_GetParams(s32 arg0)` | `0x020262ac` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui relance le comportement d’un personnage (type 0x49). | sûr, original |
| `void CRebootAIController_Update(void *arg0)` | `0x020262b4` | Relance CActorCharacter_InitBehaviour pour recréer contrôleurs et interaction de l’acteur, puis se termine ; sert aux PNJ bloqués. | sûr, original |
| `void CRebootAIController_SetParams(s32 arg0)` | `0x020262d4` | Règle le contrôleur qui relance le comportement d’un personnage (type 0x49) : ne copie que les paramètres de base ; aucun réglage propre. | sûr, original |
| `void *CRebootAIController_Ctor(void *arg0, void *arg1)` | `0x020262e4` | Constructeur du contrôleur qui relance le comportement d’un personnage (type 0x49) : aucun champ propre, il agit dès sa première mise à jour. | sûr, original |
| `s32 CRebootAIControllerParams_Ctor(s32 arg0)` | `0x02026344` | Constructeur des paramètres de CRebootAIController : aucun réglage propre au-delà du type. | sûr |
| `M2C_UNK **CHighFiveController_Dtor(M2C_UNK **arg0)` | `0x02026c1c` | Destructeur du contrôleur du geste « tope là » (type 0xB) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CHighFiveController_DeletingDtor(u8 **arg0)` | `0x02026c4c` | Destructeur avec suppression du contrôleur du geste « tope là » (type 0xB) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CHighFiveController_GetParams(s32 arg0)` | `0x02026c84` | Renvoie l’adresse des paramètres (+0x18) du contrôleur du geste « tope là » (type 0xB). | sûr, original |
| `void CHighFiveController_OnActivate(u8 *arg0)` | `0x02026c8c` | Arrête l’acteur, joue l’animation 0xF9 vers le partenaire, puis attend sa réponse avec un CWaitForController. | sûr, original |
| `s32 CHighFiveController_OnMessage(u8 *arg0, s32 arg1, u8 *arg2)` | `0x02026d40` | Au message 5 (fin d’attente), joue l’animation 0x40 si le partenaire a répondu, sinon l’animation 1, puis se termine. | sûr, original |
| `void CHighFiveController_Update(void)` | `0x02026dd4` | Fonction vide : le geste est géré par OnActivate et par la réponse au message 5. | sûr, original |
| `void CHighFiveController_SetParams(s32 arg0, s32 arg1)` | `0x02026dd8` | Règle le contrôleur du geste « tope là » (type 0xB) : copie l’acteur partenaire (+0x10) dans le contrôleur (+0x28). | sûr, original |
| `void *CHighFiveController_Ctor(void *arg0, void *arg1)` | `0x02026e04` | Constructeur du contrôleur du geste « tope là » (type 0xB) : aucun partenaire par défaut. | sûr, original |
| `M2C_UNK **CSocialController_Dtor(M2C_UNK **arg0)` | `0x02027188` | Destructeur du contrôleur de rencontre sociale entre deux personnages (type 0xD) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CSocialController_DeletingDtor(u8 **arg0)` | `0x020271b8` | Destructeur avec suppression du contrôleur de rencontre sociale entre deux personnages (type 0xD) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CSocialController_GetParams(s32 arg0)` | `0x020271f0` | Renvoie l’adresse des paramètres (+0x18) du contrôleur de rencontre sociale entre deux personnages (type 0xD). | sûr, original |
| `s32 CSocialController_OnMessage(void *arg0, s32 arg1)` | `0x020271f8` | Le message 0x40 met fin à la rencontre sociale ; tous les autres messages sont ignorés. | sûr, original |
| `void CSocialController_Update(void *arg0)` | `0x02027218` | Fait avancer la rencontre sociale +0x28 par func_020b0c84 ; ne fait rien pour le participant passif (objet nul). | sûr, original |
| `void CSocialController_SetParams(s32 arg0, s32 arg1)` | `0x02027244` | Règle le contrôleur de rencontre sociale entre deux personnages (type 0xD) : copie l’objet de la rencontre (+0x10, 0 pour le PNJ passif) et la valeur +0x14, de rôle inconnu. | sûr, original |
| `void *CSocialController_Ctor(u8 *arg0, u8 *arg1)` | `0x02027278` | Constructeur du contrôleur de rencontre sociale entre deux personnages (type 0xD) : aucun objet de rencontre par défaut. | sûr, original |
| `void *CSocialControllerParams_Ctor(void *arg0)` | `0x020272e4` | Constructeur des paramètres de CSocialController : objet de rencontre nul (+0x10) et valeur +0x14 nulle. | sûr |
| `M2C_UNK **CShopkeeperController_Dtor(M2C_UNK **arg0)` | `0x020287bc` | Destructeur du contrôleur des vendeurs et employés immobiles (type 0x1D) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CShopkeeperController_DeletingDtor(u8 **arg0)` | `0x020287ec` | Destructeur avec suppression du contrôleur des vendeurs et employés immobiles (type 0x1D) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CShopkeeperController_GetParams(s32 arg0)` | `0x02028824` | Renvoie l’adresse des paramètres (+0x18) du contrôleur des vendeurs et employés immobiles (type 0x1D). | sûr, original |
| `void CShopkeeperController_Update(void)` | `0x0202882c` | Fonction vide : le vendeur n’agit que par son contrôleur d’attente et ses interactions. | sûr, original |
| `void CShopkeeperController_SetParams(s32 arg0)` | `0x02028830` | Règle le contrôleur des vendeurs et employés immobiles (type 0x1D) : ne copie que les paramètres de base ; aucun réglage propre à la classe. | sûr, original |
| `void *CShopkeeperController_Ctor(void *arg0, void *arg1)` | `0x02028840` | Constructeur du contrôleur des vendeurs et employés immobiles (type 0x1D) : joue une animation de base 2 ou 3 au hasard puis ajoute un contrôleur d’attente (type 1). | sûr, original |
| `s32 CShopkeeperControllerParams_Ctor(s32 arg0)` | `0x02028900` | Constructeur des paramètres de CShopkeeperController : aucun réglage propre au-delà du type. | sûr |
| `s32 CBasePlayerController_StartSocial(u8 *arg0, u8 *arg1)` | `0x02033d90` | Message 0xC : commence une interaction sociale avec le PNJ arg1 : crée l'objet de scène de 0x124 octets, lance le contrôleur 13 et ouvre CSocialScreen (menu 31). | sûr |
| `s32 CBasePlayerController_StartHighFive(A *a, Obj *b)` | `0x02033e64` | Message 9 : place le joueur à 8 unités du personnage arg1, joue l'animation 0x40 et lui envoie le message 2, probablement pour se taper dans la main. | probable |
| `void CCellphoneMenu_Dtor(M2C_UNK **arg0)` | `0x02059230` | Destructeur du menu téléphone : remet les tables virtuelles, sans libérer la mémoire de l'objet. | sûr, original |
| `M2C_UNK **CCellphoneMenu_DeletingDtor(M2C_UNK **arg0)` | `0x0205924c` | Destructeur du menu téléphone : remet les tables virtuelles, puis libère la mémoire de l'objet. | sûr, original |
| `void CCellphoneMenu_Stop(void)` | `0x0205927c` | Range le téléphone : détruit ses sprites, efface State+0x3034 (téléphone ouvert), joue le son 0xE6 et l'animation 0xC7, puis rend les commandes au joueur. | sûr, original |
| `void CCellphoneMenu_Update(Obj *o)` | `0x0205934c` | Lit les commandes et affiche la page +0x88 : 0 accueil, 1 appel, 2 messages, 3 lecture, 4 sonneries, 5 répertoire, 6 femme de ménage, 7 contacts, 8 blague, 9 ami, 10 fermeture. | sûr, original |
| `void CCellphoneMenu_ReadInput(void *arg0)` | `0x02059c88` | Lit croix haut, bas, A et les trois touches dessinées à l'écran ; met +0x8F (haut), +0x8E (bas), +0x90 (valider) ou la page 10 si la croix de fermeture est touchée. | sûr |
| `void CCellphoneMenu_UpdateIncomingMessage(u8 *arg0, s32 *arg1, u8 *arg2)` | `0x02059fb0` | Page 1 : affiche le message reçu à l'ouverture (PNJ +0x44, texte +0x40, 4 paramètres +0x2C), joue la voix +0x48 et propose de revenir à l'accueil. | sûr |
| `void CCellphoneMenu_UpdateMaidReply(void *arg0, s32 *arg1, u8 *arg2)` | `0x0205a434` | Page 6 : affiche la réponse de la femme de ménage (texte +0x862, voir 0x81F à 0x822) avec la voix 0x1A0, puis revient au répertoire. | sûr |
| `void CCellphoneMenu_UpdatePrankReply(void *arg0, s32 *arg1, u8 *arg2)` | `0x0205a820` | Page 8 : affiche la réponse du PNJ +0x864 à une blague téléphonique (texte +0x868) et joue sa voix, puis revient à la liste des contacts. | sûr |
| `void CCellphoneMenu_UpdateFriendReply(u8 *arg0, s32 *arg1, u8 *arg2)` | `0x0205ac44` | Page 9 : le PNJ appelé dit son humeur (texte 0x826 + humeur) et sa salle (texte 0x43 + salle) avec le texte 0x824, ou 0x825 s'il n'est pas en ville. | sûr |
| `void CCellphoneMenu_UpdateContacts(void *arg0, s32 *arg1, M2C_UNK arg2)` | `0x0205b12c` | Page 7 : liste les clients de l'hôtel et les PNJ rencontrés (bit 0 de +0x14). Valider appelle l'ami, ou fait une blague : une chance sur deux de mettre le PNJ en colère. | sûr |
| `void CCellphoneMenu_UpdatePhonebook(Obj *o, s32 *y, u8 *buf)` | `0x0205b638` | Page 5 : appeler un ami, la femme de ménage ou faire une blague. Le ménage coûte 10 par tas de saleté, 10 à 50 par objet abîmé ; il est payé puis noté par le bit 0x100 de State+0. | sûr |
| `void CCellphoneMenu_UpdateMessageList(Page *o, s32 *y, u8 *buf)` | `0x0205bda0` | Page 2 : liste les messages gardés (10 au plus, State+0x3038, 0x24 octets chacun) avec une marque sur les non lus (+0x1F nul) ; valider ouvre la lecture. | sûr |
| `void CCellphoneMenu_UpdateMessageView(Page *o, s32 *y, u8 *buf)` | `0x0205c414` | Page 3 : affiche un message, le marque lu et joue sa voix ; choix suivant (0x81A), supprimer (0x819) ou retour à la liste. | sûr |
| `void CCellphoneMenu_UpdateRingtones(u8 *arg0, s32 *arg1)` | `0x0205cc9c` | Page 4 : choix de la sonnerie, gardé dans State+0x31C5 : 0 à 3 = musiques 0x19 à 0x1C, 4 à 6 = airs composés par le joueur (State+0x46DC, 0x40 octets chacun). | sûr |
| `void CCellphoneMenu_UpdateHome(Page *o, s32 *y)` | `0x0205cfec` | Page 0 : accueil du téléphone avec 4 choix (table gCellphoneHomeChoices (0x0211e99c)) : messages et leur nombre, répertoire, sonneries, fermer. | sûr |
| `void CCellphoneMenu_Start(Obj *o)` | `0x0205d35c` | Sort le téléphone : animation 0xC5 et objet 0xFD dans la main du joueur, commandes bloquées, fonds 0x970, 0x971 et 0x976, sprites des touches, page d'accueil ou message reçu. | sûr, original |
| `void *CCellphoneMenu_Ctor(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3)` | `0x0205ddfc` | Construit le menu téléphone (8) ; arg1 = message reçu de 0x24 octets à copier en +0x28 (ou nul), arg2 non nul = ouvrir directement ce message. | sûr, original |
| `void Phone_LoadFromSave(M2C_UNK arg0)` | `0x0205df0c` | Relit depuis la sauvegarde les 0x198 octets du téléphone (State+0x3030) : messages, appel en attente et sonnerie choisie. | sûr |
| `void Phone_WriteToSave(M2C_UNK arg0)` | `0x0205df1c` | Écrit dans la sauvegarde les 0x198 octets du téléphone (State+0x3030) : messages, appel en attente et sonnerie choisie. | sûr |
| `void Phone_Update(u8 *arg0)` | `0x0205df2c` | Fait sonner le téléphone toutes les 100 images (200 pour un air composé) ; après 5 sonneries, l'appel manqué va dans les messages, signalés par 5 bips (son 0xC7). | sûr |
| `void Phone_AnswerCall(u8 *arg0)` | `0x0205e148` | Décroche l'appel en attente (+0x170) : prépare ses paramètres de texte, marque le PNJ comme rencontré et ouvre le menu de conversation 14 avec le texte de l'appel. | sûr |
| `void Phone_AddMessage(u8 *arg0, u8 *arg1)` | `0x0205e2d8` | Range le message arg1 (0x24 octets) dans la première place libre des 10 du téléphone arg0, non lu, et lance le signal de nouveau message ; perdu si tout est plein. | sûr |
| `void Phone_ReceiveCall(Phone *o, u16 sim, s32 text, s32 icon, Args *args, Kinds *kinds)` | `0x0205e398` | Fait appeler un PNJ : arg0 = téléphone (State+0x3030), arg1 = PNJ, arg2 = id de texte, arg3 = son de voix, arg4 = 4 paramètres, arg5 = leurs types (1 nombre). Hors jeu normal, laisse un message. | sûr |
| `void Phone_Ctor(void *arg0)` | `0x0205e868` | Vide le téléphone arg0 : 10 messages de 0x24 octets en +8, aucun appel en attente (+0x170), sonnerie 0 (+0x195). | sûr |
| `void Phone_DeleteMessage(List *l, u8 idx)` | `0x0205e9ac` | Supprime le message numéro arg1 du téléphone arg0 et remonte les suivants pour que la liste reste sans trou. | sûr |
| `void GuestEvent_LowScoreLoopy(void)` | `0x0205f968` | Appel d'un client dérangé (texte 0x905) : score de l'hôtel trop bas ; la fonction est vide, l'appel n'a pas de conséquence. | probable |
| `void GuestEvent_LowScoreSad(void)` | `0x0205f96c` | Appel d'un client triste (texte 0x904) : score de l'hôtel trop bas ; la fonction est vide, l'appel n'a pas de conséquence. | probable |
| `void GuestEvent_LowScoreFlirty(void)` | `0x0205f970` | Appel d'un client amoureux (texte 0x903) : score de l'hôtel trop bas ; la fonction est vide, l'appel n'a pas de conséquence. | probable |
| `void GuestEvent_LowScoreAngry(void)` | `0x0205f974` | Appel d'un client en colère (texte 0x902) : score de l'hôtel trop bas ; la fonction est vide, l'appel n'a pas de conséquence. | probable |
| `void GuestEvent_LowScoreHappy(void)` | `0x0205f978` | Appel d'un client joyeux (texte 0x901) : score de l'hôtel trop bas ; la fonction est vide, l'appel n'a pas de conséquence. | probable |
| `void GuestEvent_NoisyPartyFlirty(void)` | `0x0205fc9c` | Appel d'un client amoureux (texte 0x8F6) : fête bruyante chez un autre client ; la fonction est vide, l'appel n'a pas de conséquence. | probable |
| `void GuestEvent_NoisyPartySad(void)` | `0x0205fca0` | Appel d'un client triste (texte 0x8F5) : fête bruyante chez un autre client ; la fonction est vide, l'appel n'a pas de conséquence. | probable |
| `void GuestEvent_NoisyPartyLoopy(void)` | `0x0205fca4` | Appel d'un client dérangé (texte 0x8F4) : fête bruyante chez un autre client ; la fonction est vide, l'appel n'a pas de conséquence. | probable |
| `void GuestEvent_NoisyPartyAngry(void)` | `0x0205fca8` | Appel d'un client en colère (texte 0x8F3) : fête bruyante chez un autre client ; la fonction est vide, l'appel n'a pas de conséquence. | probable |
| `void GuestEvent_NoisyPartyHappy(void)` | `0x0205fcac` | Appel d'un client joyeux (texte 0x8F2) : fête bruyante chez un autre client ; la fonction est vide, l'appel n'a pas de conséquence. | probable |
| `void GuestEvent_SmalltalkFlirty(void)` | `0x0205fd88` | Appel sans conséquence d'un client amoureux (texte 0x8E8, simple bavardage ou faux numéro) ; la fonction est vide. | sûr |
| `void GuestEvent_RampageFlirty(s32 arg0, s32 arg1)` | `0x0205fdf8` | Appel d'un client amoureux (texte 0x8DE) : un autre client saccage l'hôtel ; met en colère (humeur 1) le PNJ arg1, dont on se plaint. | sûr |
| `void GuestEvent_SmalltalkLoopy(void)` | `0x0205ff04` | Appel sans conséquence d'un client dérangé (texte 0x8C6, simple bavardage ou faux numéro) ; la fonction est vide. | sûr |
| `void GuestEvent_RampageLoopy(s32 arg0, s32 arg1)` | `0x0205ff74` | Appel d'un client dérangé (texte 0x8BC) : un autre client saccage l'hôtel ; met en colère (humeur 1) le PNJ arg1, dont on se plaint. | sûr |
| `void GuestEvent_SmalltalkAngry(void)` | `0x02060080` | Appel sans conséquence d'un client en colère (texte 0x8A8, simple bavardage ou faux numéro) ; la fonction est vide. | sûr |
| `void GuestEvent_RampageAngry(s32 arg0, s32 arg1)` | `0x020600f0` | Appel d'un client en colère (texte 0x89E) : un autre client saccage l'hôtel ; met en colère (humeur 1) le PNJ arg1, dont on se plaint. | sûr |
| `void GuestEvent_SmalltalkSad(void)` | `0x020601fc` | Appel sans conséquence d'un client triste (texte 0x88A, simple bavardage ou faux numéro) ; la fonction est vide. | sûr |
| `void GuestEvent_RampageSad(s32 arg0, s32 arg1)` | `0x0206026c` | Appel d'un client triste (texte 0x880) : un autre client saccage l'hôtel ; met en colère (humeur 1) le PNJ arg1, dont on se plaint. | sûr |
| `void GuestEvent_SawSasquatchHappy(void)` | `0x02061284` | Appel sans conséquence d'un client joyeux (texte 0x86B) : il croit avoir vu un sasquatch ; la fonction est vide. | sûr |
| `void GuestEvent_RampageHappy(s32 arg0, s32 arg1)` | `0x02061bac` | Appel d'un client joyeux (texte 0x861) : un autre client saccage l'hôtel ; met en colère (humeur 1) le PNJ arg1, dont on se plaint. | sûr |
| `void *PhoneMessage_Assign(u8 *arg0, u8 *arg1)` | `0x02061d74` | Copie un message téléphonique de 0x24 octets de arg1 vers arg0 : date, 4 paramètres, types, texte +0x18, PNJ +0x1C, drapeaux, voix +0x20. | sûr |
| `void GuestEvent_TurnsSadFlirty(s32 arg0)` | `0x02061f54` | Appel d'un client amoureux (texte 0x8DC) : il se compare à un sapin sans aiguilles ; la fonction change son humeur en tristesse (3). | sûr |
| `void GuestEvent_TurnsAngryFlirty(s32 arg0)` | `0x02061f88` | Appel d'un client amoureux (texte 0x8DB) : il est jaloux ; la fonction change son humeur en colère (1). | sûr |
| `void GuestEvent_LobbyFightFlirty(s32 arg0, s32 arg1)` | `0x02061fbc` | Appel d'un client amoureux (texte 0x8DA) : il part défendre le joueur contre arg1 : les deux sont mis en colère et placés dans le hall (salle 13) ; la seconde mission ne reçoit pas de date limite (erreur du jeu). | sûr |
| `void GuestEvent_ShoeSizeQuestionFlirty(void)` | `0x020621ac` | Appel sans conséquence d'un client amoureux (texte 0x8D9) : il demande la pointure du joueur ; la fonction est vide. | sûr |
| `void GuestEvent_PersonalQuestionsFlirty(void)` | `0x020621b0` | Appel sans conséquence d'un client amoureux (texte 0x8D8) : il pose des questions intimes ; la fonction est vide. | sûr |
| `void GuestEvent_HeartacheDoctorFlirty(void)` | `0x020621b4` | Appel sans conséquence d'un client amoureux (texte 0x8D7) : il réclame un docteur pour son cœur ; la fonction est vide. | sûr |
| `void GuestEvent_SecretMeetingFlirty(void)` | `0x020621b8` | Appel sans conséquence d'un client amoureux (texte 0x8D6) : il attend dans un lieu secret ; la fonction est vide. | sûr |
| `void GuestEvent_LoveDeclarationFlirty(void)` | `0x020621bc` | Appel sans conséquence d'un client amoureux (texte 0x8D5) : il déclare son amour ; la fonction est vide. | sûr |
| `void GuestEvent_PizzaOrderFlirty(void)` | `0x020621c0` | Appel sans conséquence d'un client amoureux (texte 0x8D4) : faux numéro, il voulait une pizza ; la fonction est vide. | sûr |
| `void GuestEvent_MissesPlayerFlirty(void)` | `0x02062340` | Appel sans conséquence d'un client amoureux (texte 0x8D1) : le joueur lui manque ; la fonction est vide. | sûr |
| `void GuestEvent_PickupLineFlirty(void)` | `0x02062344` | Appel sans conséquence d'un client amoureux (texte 0x8D0) : il drague le joueur ; la fonction est vide. | sûr |
| `void GuestEvent_TurnsSadLoopy(s32 arg0)` | `0x02062348` | Appel d'un client dérangé (texte 0x8BB) : il a la migraine ; la fonction change son humeur en tristesse (3). | sûr |
| `void GuestEvent_TurnsAngryLoopy(s32 arg0)` | `0x0206237c` | Appel d'un client dérangé (texte 0x8BA) : il s'ennuie ; la fonction change son humeur en colère (1). | sûr |
| `void GuestEvent_EverybodyLoopyLoopy(void)` | `0x020625c8` | Appel d'un client dérangé (texte 0x8B6) : tout le monde fait la fête ; met les 57 PNJ de la table State+0x21DC dans l'humeur dérangé (4). | sûr |
| `void GuestEvent_FeelsSickLoopy(void)` | `0x0206275c` | Appel sans conséquence d'un client dérangé (texte 0x8B4) : il se sent malade ; la fonction est vide. | sûr |
| `void GuestEvent_MumbleLoopy(void)` | `0x02062760` | Appel sans conséquence d'un client dérangé (texte 0x8B3) : il bredouille ; la fonction est vide. | sûr |
| `void GuestEvent_BabbleLoopy(void)` | `0x02062764` | Appel sans conséquence d'un client dérangé (texte 0x8B2) : il raconte n'importe quoi ; la fonction est vide. | sûr |
| `void GuestEvent_TurnsSadAngry(s32 arg0)` | `0x02062768` | Appel d'un client en colère (texte 0x89D) : il s'excuse de sa colère ; la fonction change son humeur en tristesse (3). | sûr |
| `void GuestEvent_EverybodyAngryAngry(void)` | `0x020628f8` | Appel d'un client en colère (texte 0x89A) : tout le monde s'énerve ; met en colère (humeur 1) les 57 PNJ de la table State+0x21DC. | sûr |
| `void GuestEvent_InsultAngry(void)` | `0x02062954` | Appel sans conséquence d'un client en colère (texte 0x899) : il insulte le joueur ; la fonction est vide. | sûr |
| `void GuestEvent_HelipadComplaintAngry(void)` | `0x02062958` | Appel sans conséquence d'un client en colère (texte 0x898) : il se plaint de l'absence d'héliport ; la fonction est vide. | sûr |
| `void GuestEvent_LobbyFightAngry(s32 arg0, s32 arg1)` | `0x02062988` | Appel d'un client en colère (texte 0x896) : il va s'en prendre à arg1 : les deux sont mis en colère et placés dans le hall (salle 13), mission 0x896 d'une heure. | sûr |
| `void GuestEvent_ThreatAngry(void)` | `0x02062bec` | Appel sans conséquence d'un client en colère (texte 0x895) : il menace de tout casser ; la fonction est vide. | sûr |
| `void GuestEvent_TurnsInTheMoodSad(s32 arg0)` | `0x02062cec` | Appel d'un client triste (texte 0x87F) : il veut de la compagnie ; la fonction change son humeur en « in the mood » (2). | sûr |
| `void GuestEvent_PaintingOpinionSad(void)` | `0x02062f68` | Appel sans conséquence d'un client triste (texte 0x87A) : il parle d'un tableau du joueur ; la fonction est vide. | sûr |
| `void GuestEvent_WantsPonySad(void)` | `0x02062f6c` | Appel sans conséquence d'un client triste (texte 0x879) : il réclame un poney ; la fonction est vide. | sûr |
| `void GuestEvent_TurnsLoopySad(s32 arg0)` | `0x02062f70` | Appel d'un client triste (texte 0x878) : il tient des propos décousus ; la fonction change son humeur en dérangé (4). | sûr |
| `void GuestEvent_CriesForMommySad(void)` | `0x020630dc` | Appel sans conséquence d'un client triste (texte 0x876) : il pleure puis raccroche ; la fonction est vide. | sûr |
| `void GuestEvent_SniffleSad(void)` | `0x020630e0` | Appel sans conséquence d'un client triste (texte 0x875) : il pleure sans raison ; la fonction est vide. | sûr |
| `void GuestEvent_TurnsSadHappy(s32 arg0)` | `0x02063110` | Appel d'un client joyeux (texte 0x85F) : il se sent seul ; la fonction change son humeur en tristesse (3). | sûr |
| `void GuestEvent_TurnsAngryHappy(s32 arg0)` | `0x02063144` | Appel d'un client joyeux (texte 0x85E) : il annonce devoir quitter la ville ; la fonction change seulement son humeur en colère (1), sans le faire partir. | probable |
| `void GuestEvent_LobbyFightHappy(s32 arg0, s32 arg1)` | `0x02063178` | Appel d'un client joyeux (texte 0x85D) : dispute entre les clients arg0 et arg1 : les met en colère et les place une heure dans le hall (salle 13) ; la seconde mission ne reçoit pas de date limite (erreur du jeu). | sûr |
| `void GuestEvent_MeaningOfLifeHappy(void)` | `0x02063368` | Appel sans conséquence d'un client joyeux (texte 0x85C) : bavardage sur le sens de la vie ; la fonction est vide. | sûr |
| `void GuestEvent_SuntanQuestionHappy(void)` | `0x0206336c` | Appel sans conséquence d'un client joyeux (texte 0x85B) : bavardage sur le bronzage ; la fonction est vide. | sûr |
| `void GuestEvent_PaintingOpinionHappy(void)` | `0x020635dc` | Appel sans conséquence d'un client joyeux (texte 0x858) : bavardage : il donne son avis sur un tableau du joueur ; la fonction est vide. | sûr |
| `void GuestEvent_DoctorCallHappy(void)` | `0x020635e0` | Appel sans conséquence d'un client joyeux (texte 0x857) : bavardage : il croit appeler un docteur ; la fonction est vide. | sûr |
| `void GuestEvent_SawSomethingHappy(void)` | `0x02063760` | Appel sans conséquence d'un client joyeux (texte 0x854) : bavardage : il a vu quelque chose d'étrange ; la fonction est vide. | sûr |
| `void GuestEvent_ComplimentHappy(void)` | `0x02063764` | Appel sans conséquence d'un client joyeux (texte 0x853) : bavardage : il adore l'hôtel ; la fonction est vide. | sûr |
| `void GuestEvent_NoEffect(void)` | `0x02063768` | Fonction vide partagée par les appels sans conséquence de toutes les humeurs : gâteau, canular, fausses questions (textes 0x872 à 0x874, 0x891 à 0x893, 0x8AF à 0x8B1, etc.). | sûr |
| `void CNPCMoodMeter_Update(u8 *arg0)` | `0x02071984` | Fait glisser la jauge du personnage vers sa valeur de 2 points par image et la redessine si besoin ; palette selon State+0x216C. | sûr, original |
| `void CNPCMoodMeter_SetNpc(u8 *arg0, s32 arg1)` | `0x02071a90` | Prépare la jauge pour le personnage arg1 : longueur 6 (+0x18), valeur initiale, charge l'image et écrit son nom en haut de l'écran. | sûr |
| `M2C_UNK **CNPCMoodMeter_BaseDtor(M2C_UNK **arg0)` | `0x02071d94` | Efface les deux lignes du haut de la couche 2 et remet la table virtuelle de la jauge ; appelée en quittant une conversation. | sûr, original |
| `void CNPCMoodMeter_Ctor(void *arg0)` | `0x02071ddc` | Construit la jauge d'humeur d'un personnage : image 0x1694, position de tuile 0x98, ligne 0, longueur 6. | sûr, original |
| `void Npc_ResetTable(W *w)` | `0x02078420` | Remet à zéro les 57 fiches de PNJ (0x2C octets), les 5 chambres louées et les 10 demandes ; l'état de départ vient de gNpcInitialRecords (0x02132904). | sûr |
| `void Npc_SendPhoneCall(W *w, u8 o, s32 id, u8 type)` | `0x020787e0` | Envoie au téléphone l'appel arg2 (id de texte 0x853 et suivants) du PNJ arg1 : choisit l'objet ou le PNJ cité, exécute l'effet de la table gPhoneCallEffects (0x02121678) et utilise la voix de l'humeur arg3. | sûr |
| `void Npc_StartGoonRaid(u8 *arg0)` | `0x02078cb0` | Déclenche au hasard une attaque dans une salle parmi 5, 13, 3, 2 et 19 : bande de Jimmy (0x907), robots (0x908), aliens (0x909) ou Crime Spree Bob (0x90A), avec appel du concierge. | sûr |
| `void Npc_MakeRandomCall(W *w, u8 idx)` | `0x02078e94` | Fait téléphoner le PNJ arg1 : client selon son humeur (plages de textes 0x853 à 0x8F1), habitant ou visiteur via des listes, inconnu sur le score de l'hôtel (0x901 à 0x905). | sûr |
| `void Npc_UpdateAll(O *o)` | `0x02079e70` | Mise à jour de tous les PNJ à chaque image : demandes, arrivées, départs, humeurs, ventes de tableaux et appels à chaque minute, messages d'anniversaire et de jours spéciaux, bonus de la cartouche GBA. | sûr |
| `s32 Npc_PickRandomCaller(u8 *arg0, s32 arg1)` | `0x0207c038` | Choisit un PNJ différent de arg1 : client de l'hôtel dans 95 % des cas, sinon un PNJ ordinaire de 2 à 23 dont l'état le permet. | sûr |
| `void Npc_SpreadMoods(Town *o)` | `0x0207dfc4` | Rend les humeurs contagieuses : un PNJ à moins de 4 unités peut prendre celle du voisin ; tous passent à l'humeur 5 près de Bigfoot nourri depuis moins d'un jour. | sûr |
| `void Npc_UpdateRoamers(O *o)` | `0x0207e390` | De temps en temps (3 chances sur 1001 par image), change la salle des PNJ absents et fait entrer ceux qui viennent dans la salle courante, si elle n'est pas pleine. | sûr |
| `void Npc_ChooseDestination(O *o, s32 idx)` | `0x0207e5f4` | Choisit la prochaine salle (+4) du PNJ arg1 selon son état : client dans sa chambre aux heures prévues, sinon salle publique construite au hasard ; +8 impose une salle, 0x21 = aucune. | sûr |
| `void Npc_AssignRooms(u8 *arg0)` | `0x0207ea00` | Répartit les 57 PNJ dans les salles à chaque chargement et active le fantôme (0x37) si le tableau 0x5E est posé dans une chambre. | sûr |
| `void Npc_SpawnVisitor(O *o)` | `0x0207eb3c` | Fait venir au hasard un PNJ de l'état 0 comme visiteur (état 10) dans une salle publique 1, 4, 16, 24, 26 ou 31 ; cinq au maximum, avant 23 h. | sûr |
| `void Npc_SpawnForRoom(O *o, s32 room)` | `0x02080300` | À l'entrée dans la salle arg1, crée les acteurs des demandes, le PNJ vaincu en prison (+0xD06, salle 14) puis tous les PNJ qui s'y trouvent, dans la limite gRoomMaxNpcs (0x021201c8). | sûr |
| `void Npc_SpawnExtraRobot(O *o)` | `0x02081c00` | Dans la salle 0x13, si State+0x47A8 vaut 1 ou 2 et qu'aucun robot (PNJ 0x24 à 0x28) n'est présent, crée le PNJ 0x28 au point le plus éloigné ; remet le compteur à 0 ailleurs. | probable |
| `void Npc_PlaceAtSpawnPoint(Thing *t, s32 flag, s32 a2)` | `0x020824a4` | Place le PNJ arg0 à un point d'apparition libre ; arg1 non nul = déjà dans la salle, sinon il entre par la porte la plus proche, qui s'ouvre. | sûr |
| `void *Npc_TableCtor(void *arg0)` | `0x020825b0` | Constructeur de la table des PNJ (State+0x21DC) : valeurs vides pour 57 fiches et 10 demandes, puis remise à zéro complète. | sûr |
| `u16 Npc_GetVoiceSound(u8 *arg0, s32 arg1)` | `0x020827a4` | Renvoie l'id de son numéro arg1 du PNJ arg0 (table gNpcVoiceSounds (0x02121944)) ; le 19 septembre, tous les PNJ prennent la voix de Pepper Pete (16). | sûr |
| `void Npc_GetName(void *arg0)` | `0x02082810` | Renvoie le nom du PNJ arg0 : texte 0x143 + id de la fiche (+0x18). | sûr |
| `void Npc_AddFriendship(u8 *arg0, s32 arg1)` | `0x0208282c` | Ajoute arg1 à l'amitié (+0x1C, -100 à 100), un de plus si l'aspiration vaut 2, puis recalcule le niveau +0x1B avec les seuils gFriendshipThresholds (0x021201b0) (-50, -30, -1, 30, 50, 75). | sûr |
| `void Npc_SetMood(void *arg0, u8 arg1, s32 arg2)` | `0x020828ac` | Donne l'humeur arg1 (0 neutre, 1 colère, 2 romantique, 3 triste, 4 loufoque) au PNJ arg0, prévient son acteur si arg2 = 1 et refait sa liste d'actions. | sûr |
| `s32 Npc_GetGiftRequest(u8 *arg0, s32 arg1, u16 *arg2, u8 *arg3)` | `0x02082924` | Cherche le cadeau attendu par le PNJ arg1 (deux places en State+0x3028) ; écrit l'objet dans arg2 et le script dans arg3, renvoie 1 si trouvé. | sûr |
| `void Npc_SetGiftRequest(u8 *arg0, u8 arg1, u16 arg2, u8 arg3)` | `0x0208297c` | Enregistre que le PNJ arg1 attend l'objet arg2, avec le script arg3 ; l'objet 0x14B efface la demande. | sûr |
| `s32 Npc_GetActionRequest(u8 *arg0, s32 arg1, s32 *arg2, u8 *arg3)` | `0x02082a3c` | Cherche la demande du PNJ arg1 dans les trois places de State+0x301C ; écrit la valeur s16 dans arg2 et le script dans arg3, renvoie 1 si trouvée. | probable |
| `void Npc_SetActionRequest(u8 *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x02082a94` | Enregistre pour le PNJ arg1 la valeur arg2 et le script arg3 dans une des trois places de State+0x301C ; arg2 = 0 efface la demande. | probable |
| `s32 World_CountNpcs(void)` | `0x020860b0` | Compte les PNJ (acteurs de type 2) présents dans la salle, pour ne pas dépasser la limite gRoomMaxNpcs (0x021201c8). | sûr |
| `void *World_CreateNpc(void *unused, s32 arg1)` | `0x02087b10` | Crée l'acteur du PNJ d'id arg1 (0x220 octets) ; il est caché et en pause si le jeu l'est. | sûr |
| `void Bubble_SetPosition(Snd *s, const Vec3 *v)` | `0x02088294` | Place l'image de la bulle arg0 à la position arg1, 15 unités plus haut sauf pour le type 3. | sûr |
| `void Bubble_LoadImage(void *arg0)` | `0x0208836c` | Charge l'image et la palette de la bulle selon son type (+4) et son numéro (+6) ; le type 1 alterne deux images, 0x44 en type 2 = au hasard. | sûr |
| `void Bubble_Hide(void *arg0)` | `0x02088470` | Supprime la bulle affichée au-dessus d'un personnage et efface son bit d'activité. | sûr |
| `void Bubble_Update(void *arg0, void *arg1)` | `0x020884cc` | Mise à jour de la bulle arg0 de l'acteur arg1 : durée restante (+8), position au-dessus de la tête, clignotement du type 1 et visibilité. | sûr |
| `void Bubble_Show(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4)` | `0x02088610` | Affiche une bulle au-dessus de l'acteur arg1 : arg2 = type (0 à 4), arg3 = numéro d'image, arg4 = durée en images, 0 = sans limite. | sûr |
| `void *Bubble_Dtor(void *arg0)` | `0x02088790` | Destructeur de la bulle d'un personnage (acteur+0x214) : supprime l'image si elle est active. | sûr |
| `void Bubble_Ctor(void *arg0)` | `0x020887ec` | Constructeur de la bulle d'un personnage (acteur+0x214) : aucune image, inactive. | sûr |
| `s32 ObjectDef_GetNpc(s32 arg0)` | `0x0208afe8` | Renvoie la définition du PNJ arg0 : gObjectDefs (0x02122a00) + (arg0 + 2) x 0x12 octets ; +8 = texte du nom, +0xA = image du portrait. | sûr |
| `M2C_UNK **CInteractableConcierge_Dtor(M2C_UNK **arg0)` | `0x0208fd44` | Destructeur complet de l'interaction pour le concierge (CInteractableConcierge) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableConcierge_DeletingDtor(M2C_UNK **arg0)` | `0x0208fd68` | Destructeur de l'interaction pour le concierge (CInteractableConcierge) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableConcierge_DoAction(u8 *arg0, s32 arg1)` | `0x0208fd94` | Concierge : 0x47 ouvre le registre (menu 41 CCheckInMenu), 4 bavarde avec un conseil au hasard (textes 0x9A6 à 0x9B8), 6 lance sa conversation de mission. | sûr, original |
| `void *CInteractableConcierge_Ctor(u8 *arg0, void *arg1)` | `0x0208fef0` | Crée les actions du concierge : registre (0x47), bavarder (4) et « What's up? » (6) si une conversation l'attend (valeur autre que 0xD8). | sûr, original |
| `M2C_UNK **CInteractableCow_Dtor(M2C_UNK **arg0)` | `0x02090068` | Destructeur complet de l'interaction pour la vache (CInteractableCow) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableCow_DeletingDtor(M2C_UNK **arg0)` | `0x0209008c` | Destructeur de l'interaction pour la vache (CInteractableCow) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableCow_DoAction(Handler *h, s32 idx)` | `0x020900b8` | Vache : 0x5A traire donne un lait (0x145 à 0x148 selon +0x1D pourboire et +0x1E), 0x59 pourboire (message 0x4A), 5 cadeau, 0x1D prend la cloche mystique (objet 0x4D). | sûr, original |
| `u8 *CInteractableCow_Ctor(u8 *arg0, u8 *arg1)` | `0x02090514` | Crée les actions de la vache (PNJ 0x35) : pourboire, traire, cadeau, et prendre la cloche si le drapeau 0x25 est mis et l'objet 0x4D absent des poches. | sûr, original |
| `void CInteractableGhost_Ctor(void *arg0, s32 arg1)` | `0x020936dc` | Crée l'interaction du fantôme (PNJ 0x37), qui n'offre aucune action. | sûr, original |
| `M2C_UNK **CInteractableGhost_Dtor(M2C_UNK **arg0)` | `0x02093718` | Destructeur complet de l'interaction pour le fantôme (CInteractableGhost) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableGhost_DeletingDtor(M2C_UNK **arg0)` | `0x0209373c` | Destructeur de l'interaction pour le fantôme (CInteractableGhost) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `M2C_UNK **CInteractableCommanderNotGoon_Dtor(M2C_UNK **arg0)` | `0x02095364` | Destructeur complet de l'interaction pour un PNJ à conversation (CInteractableCommanderNotGoon) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableCommanderNotGoon_DeletingDtor(M2C_UNK **arg0)` | `0x02095388` | Destructeur de l'interaction pour un PNJ à conversation (CInteractableCommanderNotGoon) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableCommanderNotGoon_DoAction(void *arg0)` | `0x020953b4` | Lance la conversation en attente du PNJ (table State +0x2FA4) et retire « What's up? » (6) si elle n'est pas répétable. | sûr, original |
| `void *CInteractableCommanderNotGoon_Ctor(void *arg0, void *arg1)` | `0x0209541c` | Crée l'interaction du PNJ avec « What's up? » (6), seulement si une conversation l'attend (valeur autre que 0xD8). | sûr, original |
| `M2C_UNK **CInteractableNPC_Dtor(M2C_UNK **arg0)` | `0x020954e4` | Destructeur complet de l'interaction pour un PNJ (CInteractableNPC) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableNPC_DeletingDtor(M2C_UNK **arg0)` | `0x02095508` | Destructeur de l'interaction pour un PNJ (CInteractableNPC) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableNPC_DoAction(Handler *h, s32 idx)` | `0x02095534` | Actions d'un PNJ : 3 interaction sociale, 5 cadeau, 6 conversation, 7 payer, 0x2D enregistrer, 0x2E départ, 0x48 expulser, 0x4E secourir, 0x5C déranger. Marque le PNJ comme rencontré (fiche +0x14, bit 0). | sûr, original |
| `void CInteractableNPC_ResetActions(void *arg0, s32 arg1)` | `0x02095c94` | Vide la liste d'actions du PNJ puis la reconstruit pour l'acteur arg1 ; appelé par CCheckInMenu après un changement. | sûr |
| `void CInteractableNPC_BuildActions(u8 *arg0, u8 *arg1)` | `0x02095cac` | Ajoute les actions possibles du PNJ arg1 selon sa fiche State +0x21DC : +0x10 vaut 1 pour l'enregistrer, 2 pour le départ, 5 pour l'expulser ; puis paiement, conversation, social et cadeau. | sûr |
| `void CInteractableNPC_GetActionText(u8 *arg0, s32 arg1)` | `0x02096094` | Texte de l'action du PNJ : pour 3, texte 0x79B + humeur du PNJ (fiche +0x1A : impressionner, calmer...) ; pour 7, ajoute la somme demandée. | sûr, original |
| `u8 *CInteractableNPC_Ctor(u8 *arg0, void *arg1)` | `0x02096148` | Crée les actions d'un PNJ : seulement « Rescue » (0x4E) si une demande 0x8B8 ou 0x868 le concerne, sinon la liste normale ; cas spécial du PNJ 0xD. | sûr, original |
| `M2C_UNK **CInteractableSheriff_Dtor(M2C_UNK **arg0)` | `0x020970e8` | Destructeur complet de l'interaction pour le shérif (CInteractableSheriff) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableSheriff_DeletingDtor(M2C_UNK **arg0)` | `0x0209710c` | Destructeur de l'interaction pour le shérif (CInteractableSheriff) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableSheriff_DoAction(u8 *arg0, s32 arg1)` | `0x02097138` | Shérif : 0x5F paie une caution de 200 $ et libère le PNJ, 0x3F vend une plaque pour 10 $, 0x40 en vend dix pour 100 $ (stock State +0x25). | sûr, original |
| `void CInteractableSheriff_GetActionText(s32 arg0, s32 arg1)` | `0x02097554` | Renvoie le texte de l'action du shérif, avec 200 comme montant pour « Bail » (0x5F). | sûr, original |
| `void *CInteractableSheriff_Ctor(void *arg0, s32 arg1)` | `0x02097590` | Crée les actions du shérif : vendre 10 ou 1 plaque selon le stock State +0x25, et payer la caution (0x5F) si la demande 0x89C est active. | sûr, original |
| `M2C_UNK **CInteractableShopkeeper_Dtor(M2C_UNK **arg0)` | `0x02097738` | Destructeur complet de l'interaction pour un marchand (CInteractableShopkeeper) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableShopkeeper_DeletingDtor(M2C_UNK **arg0)` | `0x0209775c` | Destructeur de l'interaction pour un marchand (CInteractableShopkeeper) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableShopkeeper_DoAction(Edit *ed, s32 idx)` | `0x02097788` | Marchand : ouvre CBuyMenu (0x2B) ou CBuildMenu (0x2C), ou achète au joueur : pièce de vaisseau 150 $, courge 20 $, barre 40 $ ; par dix 1500, 200 et 400 $. | sûr, original |
| `void CInteractableShopkeeper_Ctor(void *arg0, void *arg1)` | `0x0209865c` | Crée les actions du marchand : construire pour le PNJ 0x2C, sinon acheter ; revente des barres au PNJ 0x2C, des courges au 0x30 et des pièces de vaisseau au 0x33. | sûr, original |
| `void SocialGame_End(Battle *o)` | `0x020af9ec` | Termine le jeu social : relation du PNJ selon la table gSocialGameResults (0x02125e98), humeur, objectif ou cadeau si gagné, perte de 30 points de santé mentale sinon, puis remet caméra et personnages. | sûr |
| `void SocialGame_AddMeter(void *arg0, volatile s32 arg1, s32 arg2, ...)` | `0x020b0658` | Ajoute arg1 (Fx32) à une jauge et la redessine : arg2 non nul = jauge du PNJ (+0xDC), sinon celle du joueur (+0xD4) ; le fantôme s'en sert. | sûr |
| `void SocialGame_ResolveChoice(void *arg0, s32 arg1)` | `0x020b0700` | Compare l'action choisie arg1 (0 à 2) à celle attendue (+0xC4) : si elle est bonne et à temps, tour gagné (mode 5), sinon tour perdu (mode 6). | sûr |
| `void SocialGame_SetMode(St *o, s32 mode)` | `0x020b0780` | Change la phase +0x18 : 1 choix fait, 2 attente, 3 geste, 4 signal du PNJ, 5 tour gagné, 6 tour perdu, 7 arrivée de la caméra ; animations, sons et dégâts. | sûr |
| `void SocialGame_Update(Battle *o)` | `0x020b0c84` | Avance le jeu social chaque image : phases, délais, fin quand une jauge est vide, sons retardés ; B abandonne, L et R tournent la caméra. | sûr |
| `void SocialGame_Start(Battle *o)` | `0x020b1228` | Commence le jeu social : jauges (joueur State+0x2164, PNJ 100), actions selon l'humeur (table gSocialGameMoves (0x02125ea8)), musique, placement face à face et caméra. | sûr |
| `void *SocialGame_Ctor(u8 *arg0, s32 arg1, u8 *arg2)` | `0x020b2ac8` | Constructeur de l'état du jeu social (0x124 octets) : arg1 = joueur (+0x1C), arg2 = PNJ (+0x20) ; retient la fiche du PNJ en +0xBC et part en mode 0. | sûr |
| `M2C_UNK **CSocialScreen_Dtor(M2C_UNK **arg0)` | `0x020b2bfc` | Destructeur de l'écran tactile du jeu social : détruit le groupe de sprites en +0x24. | sûr, original |
| `M2C_UNK **CSocialScreen_DeletingDtor(M2C_UNK **arg0)` | `0x020b2c30` | Destructeur de l'écran tactile du jeu social, puis libération de sa mémoire. | sûr, original |
| `void CSocialScreen_UpdateButtonAnims(P *p)` | `0x020b2c6c` | Joue les 5 images d'enfoncement des trois boutons d'action en alternant les plans ; à la fin, transmet le choix au jeu social. | sûr |
| `void CSocialScreen_Stop(void *arg0)` | `0x020b2e88` | Ferme l'écran du jeu social : détruit les trois textes, arrête l'animation de palette, libère le fichier 0x3F8 et vide les plans. | sûr, original |
| `void CSocialScreen_Update(O *o)` | `0x020b2f08` | Écran du jeu social : détecte la touche d'une action (son 0x15E si bonne, 0x15D sinon) et illumine l'action attendue, ou les trois si le niveau +0x11 vaut 1 ou 2. | sûr, original |
| `void CSocialScreen_Start(P *p)` | `0x020b3154` | Ouvre l'écran du jeu social : crée les trois boutons d'action, leurs icônes et leurs noms (texte 0x7B7 + humeur × 3 + bouton). | sûr, original |

### ov006

Cadeaux, 10 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CGiveGiftMenu_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur simple du menu de cadeau CGiveGiftMenu : remet la table virtuelle de CMenu sans libérer la mémoire. | sûr, original |
| `u8 *CGiveGiftMenu_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur avec suppression du menu de cadeau CGiveGiftMenu : remet la table virtuelle de CMenu puis libère la mémoire. | sûr, original |
| `void CGiveGiftMenu_SelectPocket(u8 *arg0, s32 arg1)` | `0x02149b8c` | Sélectionne l'objet de poche arg1 (-1 = aucun) : cadre, nom et description ; bloque les objets de quête, sauf pour leur destinataire (par exemple 0x4E pour le PNJ 0x15). | sûr |
| `void CGiveGiftMenu_Stop(void *arg0)` | `0x02149e4c` | Ferme le menu de cadeau : libère le personnage et le joueur de leur attente, rend les commandes et détruit cadre, boutons et objets. | sûr, original |
| `M2C_UNK **CActorGiftPocket_DeletingDtor(M2C_UNK **arg0)` | `0x02149f9c` | Destructeur avec suppression d'une case d'objet du menu de cadeau : nettoie sa base IActorStylus puis libère la mémoire. | sûr, original |
| `void CGiveGiftMenu_Update(u8 *arg0)` | `0x02149fc8` | Donne l'objet choisi au personnage : réaction, retrait de la poche et script de quête si c'est l'objet demandé ; nourrir le PNJ 5 déclenche une conversation. | sûr, original |
| `void CGiveGiftMenu_Start(u8 *arg0)` | `0x0214a370` | Ouvre le menu de cadeau : portrait et nom du personnage (texte 0x976), une case par objet de poche, boutons donner et sortir ; les deux acteurs se font face. | sûr, original |
| `u8 *CGiveGiftMenu_Ctor(u8 *p, s32 arg1)` | `0x0214a9f0` | Constructeur du menu de cadeau (menu 0xD) : arg1 = personnage qui reçoit ; six cases vides et aucune sélection (+0x4C = -1). | sûr, original |
| `M2C_UNK **CActorGiftPocket_Dtor(M2C_UNK **arg0)` | `0x0214aa5c` | Destructeur d'une case d'objet du menu de cadeau : nettoie sa base IActorStylus sans libérer la mémoire. | sûr, original |
| `void CActorGiftPocket_OnTouchStart(u8 *arg0)` | `0x0214aa80` | Au toucher d'une case, joue le son 0x161 et sélectionne l'objet de poche correspondant (+0xA) dans le menu de cadeau +0x90. | sûr, original |
