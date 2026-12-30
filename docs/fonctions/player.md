# Joueur : santé mentale, compétences

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Les données du joueur sont à State+0x18 (`Player_...`), la santé mentale à State+0x2164 (`Sanity_...` : valeur +0, maximum +4), son acteur à World+0xF8. Les cinq compétences sont des octets de 0 à 10 à State+0x5B : créativité, affaires, physique, charisme, mécanique.

### Pour un mod

- **Compétences** : `Player_AddSkillPoint` (`0x02083634`), ou écrivez les octets.
- **Vitesse** : `Player_MoveCameraRelative` (`0x0203274c`) reçoit « courir » en deuxième argument.
- **Position** : acteur + 0x78 (X, Y, Z en 0x1000 = 1 unité) ; `World_PlaceOnGround` (`0x020873e4`) repose l'acteur sur le sol.

```lua
-- santé mentale toujours pleine, compétences au maximum
nds.hook(0x020659cc, function(state, r1, r2, r3, original)
	local a, b = original(state, r1, r2, r3)
	nds.write32(state + 0x2164, nds.read32(state + 0x2168))
	for i = 0, 4 do nds.write8(state + 0x5B + i, 10) end
	return a, b
end)
```

## Toutes les fonctions

69 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 69 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `s32 State_SetInputLock(s32 arg0, s32 arg1, s32 arg2)` | `0x0200fb30` | Active ou retire le drapeau 0x80 de State, qui bloque les commandes ; sans effet si le drapeau 0x40 est actif, sauf si arg2 force. | probable |
| `M2C_UNK **CActorHero_DeletingDtor(M2C_UNK **arg0)` | `0x0200fb6c` | Destructeur de CActorHero avec suppression : nettoie le personnage puis libère la mémoire (0x244 octets). | sûr, original |
| `M2C_UNK **CActorHero_Dtor(M2C_UNK **arg0)` | `0x0200fb98` | Destructeur complet de CActorHero : remet la table virtuelle et appelle le destructeur de CActorCharacter. | sûr, original |
| `void *CActorHero_Ctor(void *arg0, M2C_UNK arg1)` | `0x0200fbbc` | Constructeur du Sim joueur CActorHero : construit le personnage puis initialise l'apparence (+0x220) et le délai en +0x238. | sûr, original |
| `M2C_UNK **CBasePlayerController_Dtor(M2C_UNK **arg0)` | `0x02031bbc` | Destructeur complet du contrôleur principal du joueur : détruit ses paramètres (+0x18) et la base CController, sans libérer la mémoire. | sûr, original |
| `u8 **CBasePlayerController_DeletingDtor(u8 **arg0)` | `0x02031bec` | Destructeur du contrôleur principal du joueur avec suppression : détruit ses paramètres et la base CController, puis libère la mémoire. | sûr, original |
| `s32 CBasePlayerController_GetParams(s32 arg0)` | `0x02031c24` | Renvoie l'adresse des paramètres du contrôleur principal du joueur, rangés en +0x18. | sûr, original |
| `void CBasePlayerController_UpdateModelSwap(u8 *arg0)` | `0x02031c2c` | Change le modèle du joueur vers l'id +0x78 (0x39/0x3A normal, 0x3B/0x3C costume de rat) : animation 0x8E, chargement du modèle, 0x8F, puis commandes rendues. | sûr |
| `void Player_SetWatergunActive(u8 *arg0, s32 a1, s32 a2, s32 a3)` | `0x02031eb8` | Envoie le message 0x11 au joueur arg0 : a1 non nul sort le pistolet à eau (contrôleur 17), 0 le range. | sûr |
| `void Player_SetCameraRelativeMove(u8 *arg0, s32 a1, s32 a2, s32 a3)` | `0x02031efc` | Envoie le message 1 au joueur arg0 : a1 = 1 pour un déplacement relatif à la caméra, 0 pour tourner sur place et avancer. | sûr |
| `s32 Player_MoveTankStyle(Ent *o, s32 run)` | `0x02031f40` | Déplace arg0 en mode char : Haut/Bas avancent, Gauche/Droite tournent, blocage devant murs, objets et PNJ ; vitesse 0x6A0, triplée en course. Renvoie 1 s'il bouge. | sûr |
| `void Player_MoveCameraRelative(Ent *o, s32 run, s32 slow)` | `0x0203274c` | Déplace arg0 dans la direction de la croix par rapport à la caméra : vitesse 0x6A0, triplée si arg1 et course active, divisée par 3 si arg2. | sûr |
| `void CBasePlayerController_UpdateMovement(Self *o)` | `0x02033370` | Gère le joueur à chaque image : déplacement, course (B, State+0x2158), ralenti jusqu'à l'heure State+0x3C, acteur proche (+0x28), feux, animations de marche et d'attente. | sûr |
| `s32 CBasePlayerController_ScratchLotteryTicket(void *arg0, void *arg1)` | `0x020338a0` | Message 0x54 : le joueur va à l'objet arg1, le regarde, lui envoie 0x2F (payer 1 simflouz) et reste en animation 0x2C pendant le jeu à gratter. | sûr |
| `s32 CBasePlayerController_PickUpTrash(void *arg0, void *arg1)` | `0x02033a78` | Message 0x10 : le joueur va jusqu'au déchet arg1, joue l'animation 0x52, puis envoie le message 0 qui le supprime. | sûr |
| `s32 CBasePlayerController_StartUseObject(void *arg0, void *arg1)` | `0x02033c10` | Message 0xD : copie les paramètres arg1 (0x58 octets), y met la position de l'acteur proche (+0x28) et lance le contrôleur 20 CUseObjectController. | sûr |
| `s32 CBasePlayerController_ResumeIdle(u8 *arg0)` | `0x020340a8` | Message 4 : remet le joueur en animation d'attente (ou en pose +0x7C si +0x30), et réaffiche l'acteur caché +0x80 à la hauteur 50. | sûr |
| `s32 CBasePlayerController_PickUpSkillpoint(u8 *arg0, u8 *arg1)` | `0x02034210` | Message 0x21 : ramasse le point de compétence arg1 (objets 0x47 à 0x4B), augmente son compteur State+0x5B..0x5F (maximum 10) et joue l'animation 0xAA. | sûr |
| `s32 CBasePlayerController_OnMessage(u8 *arg0, s32 arg1, u8 *arg2)` | `0x02034328` | Aiguillage des ordres au joueur : 0xD utiliser, 0xC social, 0x10 déchet, 0x11 pistolet à eau, 0x13 bloquer les commandes, 0x3F modèle, 0x41 costume de rat, 0x4B carte, 0x54 loterie. | sûr, original |
| `void CBasePlayerController_Update(Unk020347e8 *obj)` | `0x020347e8` | Chaque image : déplacement normal si les commandes ne sont pas bloquées (State drapeau 0x80), puis changement de modèle si +0x78 n'est pas nul. | sûr, original |
| `void CBasePlayerController_SwitchRatSuit(u8 *arg0, s32 arg1)` | `0x0203484c` | Choisit le modèle avec ou sans costume de rat : arg1 = 1 mettre, -1 enlever, 0 inverser ; ajuste le drapeau State 0x20 et bloque les commandes. | sûr |
| `void CBasePlayerController_SetParams(s32 arg0)` | `0x020349e0` | Copie dans le contrôleur principal du joueur (+0x18) les paramètres communs : animation, donnée, rappel de fin et type. | sûr, original |
| `Obj *CBasePlayerController_Ctor(Obj *o, Arg *arg)` | `0x020349f0` | Constructeur du contrôleur 7 : débloque les commandes (State 0x80), déplacement relatif à la caméra (+0x31 = 1), animations +0x7A à +0x7E = 4, 5, 6. | sûr |
| `s32 CBasePlayerControllerParams_Ctor(s32 arg0)` | `0x02034adc` | Prépare les paramètres du contrôleur principal du joueur : type 7 (0x7), aucun champ propre. | sûr |
| `s32 CClothingController_GetParams(s32 arg0)` | `0x02034b00` | Renvoie l'adresse des paramètres du contrôleur de changement de tenue, rangés en +0x18. | sûr, original |
| `void CClothingController_OnActivate(void *arg0)` | `0x02034b08` | En costume de rat (modèles 0x3B, 0x3C ou drapeau State 0x20), termine aussitôt le contrôleur sans changer de tenue. | sûr, original |
| `s32 CClothingController_OnMessage(u8 *arg0, s32 arg1)` | `0x02034b50` | 0x29 : applique la tenue demandée (+0x28) au joueur et finit l'effet ; 0x28 : supprime l'objet de tourbillon 0x127. | sûr, original |
| `void CClothingController_Update(u8 *arg0)` | `0x02034c3c` | Au premier passage, crée sur le joueur l'effet de tourbillon (objet 0x127) et empile animations 0x8E, 0x8F et messages 0x29, 0x28 du changement de tenue. | sûr, original |
| `void CClothingController_SetParams(s32 arg0, s32 arg1)` | `0x02034e08` | Copie les paramètres communs, la tenue voulue (+0x10, rangée en +0x28) et l'indicateur d'effet (+0x18, rangé en +0x30). | sûr, original |
| `void *CClothingController_DeletingDtor(void *arg0)` | `0x02034e3c` | Destructeur avec suppression : remet le bit 0x40 de l'état d'animation (+0x1F8) de l'acteur puis libère la mémoire. | sûr, original |
| `void *CClothingController_Dtor(void *arg0)` | `0x02034e88` | Destructeur complet : remet le bit 0x40 de l'état d'animation (+0x1F8) de l'acteur, sans libérer la mémoire. | sûr, original |
| `void *CClothingController_Ctor(void *arg0, void *arg1)` | `0x02034ecc` | Constructeur du contrôleur 61 (changement de tenue) : tenue 0, effet actif (+0x30 = 1), changement non forcé (+0x31 = 0) par défaut. | sûr |
| `void *CClothingControllerParams_Ctor(void *arg0)` | `0x02034f48` | Prépare les paramètres du contrôleur 61 : tenue voulue +0x10 = 0, +0x14 = -1, effet de tourbillon actif (+0x18 = 1). | sûr |
| `s32 CFailureController_GetParams(s32 arg0)` | `0x02036c28` | Renvoie l'adresse des paramètres du contrôleur d'échec du joueur, rangés en +0x18. | sûr, original |
| `void CFailureController_ShowGrimCowboySand(u8 *arg0)` | `0x02036c30` | Message 0x4D : crée l'effet de sable du cow-boy de la mort (objet 0x11D), son 0xC9, fondu du joueur en 40 images, puis envoi vers la destination +0x2C. | sûr |
| `void CFailureController_ShowGrimCowboy(u8 *arg0)` | `0x02036d80` | Message 0x4C : fait apparaître le cow-boy de la mort (objet 0x11C), change la météo, joue l'animation 0x83 puis enchaîne avec le message 0x4D. | sûr |
| `void CFailureController_StartGoonDefeat(void *arg0)` | `0x02036f04` | Échec 8, lancé quand un malfrat bat le joueur : effondrement, animation 0x6B avec la voix 0xE, puis envoi vers la destination +0x2C. | probable |
| `void CFailureController_StartArrest(u8 *arg0)` | `0x02036fb0` | Échecs 1, 5 et 7, probablement une arrestation : cage 0x112 (« Surrender Cell »), drapeau State 0x31 si l'argent atteint 200, sinon 0x32, puis destination +0x2C. | probable |
| `void CFailureController_StartAbduction(u8 *arg0)` | `0x02037184` | Échec 0 : enlèvement par rayon extraterrestre (objet 0x11E, son 0x254), envoi vers la destination +0x2C, puis marche ralentie 60 secondes (State+0x3C). | sûr |
| `void CFailureController_PlayFailureAnim(u8 *arg0)` | `0x0203734c` | Joue l'animation et la voix de la cause +0x28 (tables gFailureAnims (0x0211e464) et gFailureVoices (0x0211e48c)) ; avec l'animation 0x67, crée aussi l'objet 0x101 (Ick Pile) en fondu. | sûr |
| `void CFailureController_OnActivate(u8 *arg0)` | `0x02037520` | Lance l'échec +0x28 (0 à 9) : ferme les outils en cours, bloque les commandes et choisit enlèvement, cow-boy de la mort, arrestation ou défaite ; +0x30 = probablement la réapparition. | sûr, original |
| `s32 CFailureController_OnMessage(void *obj, s32 cmd)` | `0x020377bc` | 0x4C : apparition du cow-boy de la mort ; 0x4D : son effet de sable et la disparition du joueur ; renvoie toujours 0. | sûr, original |
| `void CFailureController_Update(void *arg0)` | `0x02037808` | Quand +0x34 vaut 1, rend le joueur transparent peu à peu : alpha (+0x210) égal au compteur +0x38, plafonné à 0x1F, diminué à chaque image. | sûr, original |
| `void CFailureController_SetParams(s32 arg0, s32 arg1)` | `0x02037898` | Copie la cause de l'échec (+0x10 vers +0x28), la destination (+0x14 vers +0x2C) et l'indicateur de réapparition probable (+0x18 vers +0x30). | sûr, original |
| `u8 **CFailureController_DeletingDtor(u8 **arg0)` | `0x020378d4` | Destructeur du contrôleur d'échec du joueur avec suppression : détruit ses paramètres et la base CController, puis libère la mémoire. | sûr, original |
| `M2C_UNK **CFailureController_Dtor(M2C_UNK **arg0)` | `0x0203790c` | Destructeur complet du contrôleur d'échec du joueur : détruit ses paramètres (+0x18) et la base CController, sans libérer la mémoire. | sûr, original |
| `void *CFailureController_Ctor(void *arg0, void *arg1)` | `0x0203793c` | Constructeur du contrôleur 51 (échec du joueur) : type 0x33, cause, destination et indicateur +0x30 à 0 avant copie des paramètres. | sûr |
| `void *CFailureControllerParams_Ctor(void *arg0)` | `0x020379ac` | Prépare les paramètres du contrôleur 51 : cause de l'échec (+0x10), destination (+0x14) et indicateur +0x18 à 0. | sûr |
| `void Sanity_StartCollapse(u8 *arg0)` | `0x020746f4` | Fait craquer le joueur (contrôleur 0x33) quand la jauge est vide ; la scène dépend du menu 0x2A, de la salle 10 ou de l'envie en cours. | sûr |
| `void Sanity_ApplyActivity(s32 *arg0)` | `0x020747f8` | Rend de la santé mentale pour l'activité +0x6C (0 à 5) selon +0x70, doublée si State+0x68 vaut 3 ; chaque activité s'épuise puis se recharge. | sûr |
| `void Sanity_UpdateUrges(Obj *o)` | `0x02074978` | Fait avancer les 5 envies (+0x10, 12 octets : compteur, délai, état) et, toutes les 1800 images, en déclenche une au hasard selon son poids. | sûr |
| `void Sanity_ResetAfterCollapse(O *o)` | `0x02074b58` | Après un malaise, remet à zéro les envies déclenchées et rend au joueur un huitième de sa santé mentale maximale. | sûr |
| `void Sanity_ClearUrge(Unk02074bc0 *obj, s32 index)` | `0x02074bc0` | Satisfait l'envie arg1 (0 à 4) : remet son compteur et son état à zéro et l'annule si c'était l'envie en cours (+0x50). | sûr |
| `void Sanity_Init(void *arg0)` | `0x02074bec` | Prépare la santé mentale d'une nouvelle partie : valeur et maximum à 100, niveau 0, aucune envie, six activités pleines. | sûr |
| `void Sanity_Update(Obj *o)` | `0x02074c98` | Fait baisser la santé mentale à chaque image (+0 valeur, +4 maximum, +0xC vitesse), plus vite au désert ou au congélateur, et déclenche la crise à 0. | sûr |
| `void Player_UnlockConceptArt(u32 a0, u32 id)` | `0x020833ac` | Débloque l'illustration liée au PNJ arg1 (12 entrées en gConceptArtUnlocks (0x02121e54), bits State+0x47A4) quand il devient ami, et affiche le texte 0x995. | sûr |
| `void Player_ResetName(s32 arg0)` | `0x02083498` | Remet le nom du joueur (arg0+0x3B) à la valeur par défaut « Sim ». | sûr |
| `void Player_RestorePosition(Cam *c, Thing *t)` | `0x020834b0` | Replace l'acteur arg1 à la position et à l'orientation gardées en arg0+0x2130, par exemple au retour d'un menu. | sûr |
| `void Player_SavePosition(u8 *arg0, u8 *arg1)` | `0x020835f0` | Mémorise la position et l'orientation de l'acteur arg1 en arg0+0x2130, avant de quitter la carte pour un autre menu. | sûr |
| `void Player_AddSkillPoint(s32 arg0, s32 arg1)` | `0x02083634` | Ajoute un point, 10 au maximum, à la compétence arg1 : 0 créativité, 1 affaires, 2 physique, 3 charisme, 4 mécanique (State+0x5B et suivants). | sûr |
| `void Player_StartPlateCooldown(void *arg0)` | `0x02083afc` | Interdit pendant 300 secondes l'apparition d'une nouvelle plaque d'immatriculation (State+0x2160). | probable |
| `s32 Player_IsPlateReady(void *arg0)` | `0x02083b20` | Renvoie 1 si le délai de 300 secondes depuis la dernière plaque d'immatriculation est passé. | probable |
| `void Player_AddMoodWin(s32 arg0, s32 arg1)` | `0x02083b84` | Augmente, jusqu'à 2, le compteur de victoires sociales contre l'humeur arg1 (State+0x2140 + arg1). | probable |
| `void Player_GetAspirationProgress(s32 *arg0, u8 *arg1)` | `0x02083ba8` | Écrit dans *arg0 la progression (0 à 1, Fx32) vers le niveau d'aspiration suivant : points +0x58 divisés par 6, 18 ou 30 selon le niveau +0x54. | sûr |
| `void Player_AddAspirationPoint(u8 *arg0, s32 arg1)` | `0x02083bf0` | Ajoute un point si l'humeur arg1 correspond à l'aspiration +0x50 ; au-delà de 6, 18 ou 30 points, monte de niveau et porte la santé mentale maximale à 150, 225 ou 300. | sûr |
| `void Player_Reset(u8 *arg0)` | `0x02083e18` | Remet à zéro les données du joueur pour une nouvelle partie : poches, objets ramassés, compétences et aspiration ; les deux jauges +0 et +4 valent 100. | sûr |
| `void *Player_Ctor(void *arg0)` | `0x02083efc` | Constructeur des données du joueur (State+0x18) : vide les objets au sol des 33 salles, met le nom « Sim » puis tout à zéro. | sûr |
| `void World_SendHeroMessage0x11(void *arg0)` | `0x02086074` | Envoie au joueur le message de contrôleur 0x11 avec la valeur arg0 ; utilisé par l'arme à eau, rôle exact inconnu. | à vérifier |
| `u8 *World_CreatePlayer(void)` | `0x020879c8` | Crée l'acteur du joueur avec le modèle State+0x47D0 et l'apparence State+0x47AC, puis le place à sa position de départ ; renvoie l'acteur. | sûr |
