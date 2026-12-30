# Monde et salles

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

La structure `World` (`[0x0213e580]`) contient la salle courante : numéro +0xF4, joueur +0xF8, décor +0xFC. `World_LoadRoom` (`0x02088048`) charge une salle, `World_UnloadRoom` (`0x02087f18`) la vide. 33 salles, de 0 à 0x20 : 5 Town Square, 9 Desert, 0xD Hotel Lobby, 0xE Jail, 0x14 Penthouse ; nom = texte 0x43 + numéro. Leur description est dans la table `0x021332e0`.

### Pour un mod

- **Savoir où est le joueur** : lisez `nds.read32(monde + 0xF4)`.
- **Agir à l'entrée d'une salle** : accrochez `World_LoadRoom` (`0x02088048`) (deuxième argument = salle).
- **Aller ailleurs** : demandez le menu 2 (la carte) avec le numéro de la salle, et le menu 12 (la console), comme `Script_OpGoToRoom` (`0x0204231c`). La recette le fait. Une salle pas encore ouverte peut dérouter l'histoire : essayez sur une copie de la sauvegarde.
- **Zones** : `World_AddZone` (`0x0209b488`), `World_CheckTriggerZones` (`0x02086108`) (0x12 sortie, 0x13 déclencheur).
- **Incendies** : `Fire_AddToRoom` (`0x02063c68`), `Fire_Reset` (`0x02063f64`).

```lua
-- noter chaque salle visitée
nds.hook(0x02088048, function(monde, salle, r2, r3, original)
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
	local jeu, state = lire(0x02139fa4), lire(0x0213e434)
	if nouveau and jeu and state and nds.call(0x02064198, state) == 1 then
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

## Toutes les fonctions

103 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 103 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `M2C_UNK **CActorMapExit_Dtor(M2C_UNK **arg0)` | `0x02010974` | Destructeur complet d'une porte ou sortie CActorMapExit : remet la table virtuelle et nettoie le modèle. | sûr, original |
| `M2C_UNK **CActorMapExit_DeletingDtor(M2C_UNK **arg0)` | `0x02010998` | Destructeur de CActorMapExit avec suppression : nettoie le modèle de la porte puis libère sa mémoire. | sûr, original |
| `void CActorMapExit_Update(void *arg0)` | `0x02010b18` | Fait vivre la porte : états 0 fermée, 1 fermeture, 2 ouverte, 3 ouverture (+0x211), avec minuterie de 0x1E images en +0x212. | sûr, original |
| `void CActorMapExit_Open(u8 *arg0)` | `0x02010c28` | Lance l'ouverture de la porte : état 3 en +0x211, animation et son d'ouverture, minuterie remise à 0x1E. | sûr |
| `u8 *CActorMapExit_Ctor(u8 *arg0, s32 arg1, s32 arg2)` | `0x02010cb4` | Constructeur d'une porte ou sortie CActorMapExit : charge le modèle de l'id donné (table gDoorModels (0x0211cc3c)) et la met en état fermé. | sûr, original |
| `void CActorMapExit_ReadBoxTest(Unk02011394 *obj)` | `0x02011394` | Lit le résultat du test de visibilité lancé sur le processeur 3D et note si la porte est à l'écran. | sûr |
| `void CActorMapExit_StartBoxTest(u8 *arg0)` | `0x020113f8` | Envoie au processeur 3D un test de boîte englobante pour savoir si la porte est visible. | sûr |
| `Ent *World_SpawnFromRecord(Rec *p)` | `0x0203a700` | Crée l'élément de salle décrit par arg0 (type en +6 : 1 personnage, 2 objet, 3/4/7 zones, 4 sortie, 5 lumière, 8 moniteur, 10 objet horaire, 11 son) et renvoie l'acteur. | sûr |
| `u32 *RoomScripts_FindEntrance(Hdr *arg0, s32 arg1)` | `0x02052cd0` | Renvoie l'entrée de salle d'id arg1 (position s16, angles, id en +0xC), ou à défaut celle d'id 0. | sûr |
| `void *RoomScripts_Dtor(void *arg0)` | `0x020530f8` | Libère le tampon de 0x800 octets (+8) contenant les tables de scripts et d'entrées de la salle. | sûr |
| `Obj *RoomScripts_Ctor(Obj *o, u8 *data, u16 sel)` | `0x02053128` | Lit le fichier de salle arg1 : entrées, jeu de scripts commun 0 et jeu arg2 choisi selon la mission en cours. | sûr |
| `void Dust_LoadFromSave(s32 arg0)` | `0x0205ee20` | Relit la saleté de l'hôtel (State+0x4530) : nombre de tas par salle (+8, 33 octets), dates par salle (+0x2C) et date globale (+0xB0). | sûr |
| `void Dust_WriteToSave(s32 arg0)` | `0x0205ee54` | Écrit dans la sauvegarde la saleté de l'hôtel (State+0x4530) : nombre de tas par salle (+8), dates (+0x2C) et date globale (+0xB0). | sûr |
| `void Dust_EnterRoom(Room *o, s32 id)` | `0x0205ee88` | À l'entrée dans la salle arg1 : toutes les 300 secondes, salit d'un tas la salle nettoyée depuis le plus longtemps, puis pose les tas de poussière (objet 0x100) de la salle. | sûr |
| `void Dust_CatchUp(Q *self, s32 *arg1)` | `0x0205f114` | Rattrape le temps passé console éteinte : ajoute un tas par jour écoulé (10 au plus, total 9) à chaque salle construite qui se salit ; arg1 = heure actuelle. | sûr |
| `void Dust_ClearAllRooms(s32 arg0)` | `0x0205f278` | Met à zéro les tas de saleté des 33 salles (octets +8) ; utilisée après le passage de la femme de ménage. | sûr |
| `u16 Dust_CountAll(s32 arg0)` | `0x0205f29c` | Renvoie le nombre total de tas de saleté des 33 salles ; sert au prix de la femme de ménage (10 simoleons chacun). | sûr |
| `void Dust_Add(u8 *arg0, s32 arg1, s32 arg2)` | `0x0205f2d0` | Ajoute arg2 tas de saleté à la salle arg1 (9 au plus), si elle est construite et si la table gDustRooms (0x02131f34) permet qu'elle se salisse. | sûr |
| `void Dust_RemoveFromCurrentRoom(u8 *arg0)` | `0x0205f350` | Retire un tas de saleté du compte de la salle courante (arg0+0), quand le joueur vient d'en nettoyer un. | sûr |
| `void Dust_Reset(void *arg0)` | `0x0205f384` | Remet la saleté à zéro pour une nouvelle partie : 33 salles propres, dates égales à l'heure du jeu (State+0x480C), aucune salle courante (0x21). | sûr |
| `void Dust_Ctor(void *arg0)` | `0x0205f3e8` | Constructeur de la saleté de l'hôtel : met les 33 dates de salle et la date globale à la valeur vide 0x80000000. | sûr |
| `void GuestEvent_FreezerFireLoopy(void)` | `0x0205f97c` | Appel d'un client dérangé (texte 0x8FB) : enfermé, il a mis le feu au congélateur ; ajoute 5 flammes dans la salle 10 (State+0x4620). | sûr |
| `void GuestEvent_FreezerFireSad(void)` | `0x0205fa1c` | Appel d'un client triste (texte 0x8FA) : enfermé, il a mis le feu au congélateur ; ajoute 5 flammes dans la salle 10 (State+0x4620). | sûr |
| `void GuestEvent_FreezerFireFlirty(void)` | `0x0205fabc` | Appel d'un client amoureux (texte 0x8F9) : enfermé, il a mis le feu au congélateur ; ajoute 5 flammes dans la salle 10 (State+0x4620). | sûr |
| `void GuestEvent_FreezerFireAngry(void)` | `0x0205fb5c` | Appel d'un client en colère (texte 0x8F8) : enfermé, il a mis le feu au congélateur ; ajoute 5 flammes dans la salle 10 (State+0x4620). | sûr |
| `void GuestEvent_FreezerFireHappy(void)` | `0x0205fbfc` | Appel d'un client joyeux (texte 0x8F7) : enfermé, il a mis le feu au congélateur ; ajoute 5 flammes dans la salle 10 (State+0x4620). | sûr |
| `void GuestEvent_BrokenPlumbingFlirty(void)` | `0x0205fcbc` | Appel d'un client amoureux (texte 0x8EC) : plomberie en panne ; ajoute 3 flaques (Ick Pile, State+0x45E4) dans chacune des salles 29, 18, 20, 15 et 8. | sûr |
| `void GuestEvent_TumbleweedsFlirty(void)` | `0x0205fd98` | Appel d'un client amoureux (texte 0x8E6) : fait venir les boules d'herbes sèches ; ne fait qu'appeler GuestEvent_StartTumbleweeds. | sûr |
| `void GuestEvent_BrokenPlumbingLoopy(void)` | `0x0205fe38` | Appel d'un client dérangé (texte 0x8CA) : plomberie en panne ; ajoute 3 flaques (Ick Pile, State+0x45E4) dans chacune des salles 29, 18, 20, 15 et 8. | sûr |
| `void GuestEvent_TumbleweedsLoopy(void)` | `0x0205ff14` | Appel d'un client dérangé (texte 0x8C4) : fait venir les boules d'herbes sèches ; ne fait qu'appeler GuestEvent_StartTumbleweeds. | sûr |
| `void GuestEvent_BrokenPlumbingAngry(void)` | `0x0205ffb4` | Appel d'un client en colère (texte 0x8AC) : plomberie en panne ; ajoute 3 flaques (Ick Pile, State+0x45E4) dans chacune des salles 29, 18, 20, 15 et 8. | sûr |
| `void GuestEvent_TumbleweedsAngry(void)` | `0x02060090` | Appel d'un client en colère (texte 0x8A6) : fait venir les boules d'herbes sèches ; ne fait qu'appeler GuestEvent_StartTumbleweeds. | sûr |
| `void GuestEvent_BrokenPlumbingSad(void)` | `0x02060130` | Appel d'un client triste (texte 0x88E) : plomberie en panne ; ajoute 3 flaques (Ick Pile, State+0x45E4) dans chacune des salles 29, 18, 20, 15 et 8. | sûr |
| `void GuestEvent_TumbleweedsSad(void)` | `0x0206020c` | Appel d'un client triste (texte 0x888) : fait venir les boules d'herbes sèches ; ne fait qu'appeler GuestEvent_StartTumbleweeds. | sûr |
| `void GuestEvent_BrokenPlumbingHappy(void)` | `0x0206057c` | Appel d'un client joyeux (texte 0x86F) : plomberie en panne ; ajoute 3 flaques (Ick Pile, State+0x45E4) dans chacune des salles 29, 18, 20, 15 et 8. | sûr |
| `void GuestEvent_StartTumbleweeds(void)` | `0x02061358` | Événement des boules d'herbes sèches : effet 0x869 pendant 12 heures au désert (salle 9) ou en ville (salle 5, une chance sur deux), nombre 4. | sûr |
| `void GuestEvent_DirtyRoomFlirty(M2C_UNK arg0)` | `0x020621c4` | Appel d'un client amoureux (texte 0x8D3) : sa chambre est sale ; ajoute 5 tas de saleté dans sa salle (State+0x4530). | sûr |
| `void GuestEvent_RoomFireFlirty(M2C_UNK arg0)` | `0x02062284` | Appel d'un client amoureux (texte 0x8D2) : sa chambre est en feu ; ajoute 5 flammes dans sa salle (State+0x4620). | sûr |
| `void GuestEvent_RoomFireLoopy(M2C_UNK arg0)` | `0x0206250c` | Appel d'un client dérangé (texte 0x8B7) : sa chambre est en feu ; ajoute 5 flammes dans sa salle (State+0x4620). | sûr |
| `void GuestEvent_RoomFireSad(M2C_UNK arg0)` | `0x02062eac` | Appel d'un client triste (texte 0x87B) : sa chambre est en feu ; ajoute 5 flammes dans sa salle (State+0x4620). | sûr |
| `void GuestEvent_DirtyRoomHappy(M2C_UNK arg0)` | `0x020635e4` | Appel d'un client joyeux (texte 0x856) : sa chambre est sale ; ajoute 5 tas de saleté dans sa salle (State+0x4530). | sûr |
| `void GuestEvent_RoomFireHappy(M2C_UNK arg0)` | `0x020636a4` | Appel d'un client joyeux (texte 0x855) : sa chambre est en feu ; ajoute 5 flammes dans sa salle (State+0x4620). | sûr |
| `void Fire_LoadFromSave(s32 arg0)` | `0x0206376c` | Relit depuis la sauvegarde les incendies (State+0x4620) : 7 compteurs de flammes (+4) et une partie de leurs dates (13 octets seulement en +0xC). | sûr |
| `void Fire_WriteToSave(s32 arg0)` | `0x02063794` | Écrit dans la sauvegarde les incendies (State+0x4620) : 7 compteurs de flammes (+4) et 13 octets des dates (+0xC). | sûr |
| `void Fire_EnterRoom(Room *o, s32 id)` | `0x020637bc` | À l'entrée dans la salle arg1 : retire une flamme par 600 secondes écoulées (un feu éteint seul détruit un meuble), puis pose les objets Fire (0x104) de la salle. | sûr |
| `void Fire_AddToRoom(M2C_UNK arg0, s32 arg1)` | `0x02063c68` | Ajoute une flamme à la salle arg1 si elle peut brûler : 18, 15, 8, 29, 20 (chambres), 10 (congélateur) ou 6 (mairie) ; arg0 = State+0x4620. | sûr |
| `void Fire_AddFlame(u8 *arg0, s32 arg1)` | `0x02063d3c` | Ajoute une flamme au compteur arg1 (0 à 6, 10 au plus) et, si c'est la salle courante, crée l'objet Fire 0x104 à un point de type 2. | sûr |
| `void Fire_RemoveFlame(s32 *arg0)` | `0x02063e88` | Retire une flamme au compteur de la salle courante de arg0 (State+0x4620), quand le joueur en éteint une. | sûr |
| `u8 Fire_GetCount(s32 arg0, s32 arg1)` | `0x02063ea8` | Renvoie le nombre de flammes de la salle arg1, ou 0 si elle ne peut pas brûler ; arg0 = State+0x4620. | sûr |
| `void Fire_Reset(T *p)` | `0x02063f64` | Éteint les 7 incendies possibles et remet leurs dates à l'heure actuelle ; aucune salle courante (0x21). | sûr |
| `Func0206403CObj *Fire_Ctor(Func0206403CObj *o)` | `0x0206403c` | Constructeur des incendies : met les 7 dates (+0xC) à la valeur vide 0x80000000 et renvoie l'objet. | sûr |
| `s32 State_CanChangeRoom(s32 *arg0)` | `0x02064198` | Renvoie 1 si le joueur peut changer de salle : aucun message, aucun menu en attente, pas de mode placement (menu 0x14), commandes libres (bit 0x80 de State+0). | sûr |
| `void State_TryEnterExit(u8 *obj, u8 *arg)` | `0x020643fc` | Quand le joueur touche la sortie arg1 : passe à la salle +0x19 si elle est construite ou en travaux ; sinon son de refus 0xCC, une seule fois (salle notée en +0x4820). | sûr |
| `void State_IsRoomBuilt(s32 arg0, s32 arg1)` | `0x0206462c` | Renvoie 1 si la salle arg1 est construite dans l'hôtel (bits de State+0x4410). | sûr |
| `void CMap_PlayWardrobeExit(Self *self)` | `0x02075dec` | Au retour en mode 0x10 ou 0x11, replace le joueur ; en mode 0x10, le fait sortir de l'objet 0xB3, change sa tenue (State+0x13) et joue les animations. | probable |
| `void CMap_UpdateAmbience(Obj *o, s32 flag)` | `0x02076230` | Choisit selon la salle, l'heure et la nuit les deux sons d'ambiance (+0x44, +0x48) et l'effet de ciel ou météo ; au désert, gère les bords dangereux. | sûr |
| `void CMap_Stop(u8 *obj)` | `0x02076c90` | Quitte la salle : efface le bandeau de message, détruit le monde, enlève l'effet de météo et coupe tous les sons. | sûr, original |
| `u8 Room_IsPublic(s32 arg0, s32 arg1)` | `0x0207fa54` | Renvoie 1 si les PNJ peuvent se promener dans la salle arg1, d'après la table d'octets gRoomIsPublic (0x021201ec) (33 salles) ; arg0 est ignoré. | sûr |
| `void Room_GetRandomSpawnPoint(s32 arg0)` | `0x0208220c` | Écrit dans arg0 une position au hasard dans une des zones de type 0 de la salle courante. | sûr |
| `void Room_FindFreeSpawnPoint(s32 *pos, s32 flag)` | `0x02082268` | Cherche en cinq essais une position libre dans une zone de type 0, ou 0x11 si arg1 est non nul, en testant la place avec un objet temporaire 0x101. | sûr |
| `void CScene_UpdateNightNodes(u8 *o)` | `0x020844c4` | Affiche la nuit seulement deux parties du décor (Room_GetNightNodes) ; de jour, règle la transparence du premier matériau du modèle 1 dans les salles 2 et 20. | sûr |
| `void CScene_PlaceAtEntrance(Owner *o, Thing *t, s32 id)` | `0x020845bc` | Place l'acteur arg1 à l'entrée numéro arg2 de la salle : position et angle lus dans le fichier de scripts. | sûr |
| `u16 CScene_FindNearestEntrance(Obj *o, const Vec3 *pos)` | `0x0208475c` | Renvoie le numéro de l'entrée de la salle la plus proche de la position arg1. | sûr |
| `void CScene_FindEntrance(void *arg0)` | `0x0208484c` | Renvoie l'entrée arg1 du fichier de scripts de la salle, simple relais vers RoomScripts_FindEntrance. | sûr |
| `void CScene_Load(Obj *o)` | `0x02084894` | Charge la salle +4 : modèles 3D (six au plus), murs qui s'effacent, scripts choisis selon la mission (gRoomScriptSets (0x02121eb4)) et musique de la salle ou choisie par le joueur. | sûr |
| `void *CScene_DeletingDtor(void *arg0)` | `0x020852f8` | Destructeur de CScene avec suppression : libère modèles, groupes de murs, ressource et scripts de la salle, puis la mémoire. | sûr, original |
| `void *CScene_Dtor(S *arg0)` | `0x02085424` | Destructeur complet de CScene : libère modèles, groupes de murs, ressource et scripts, et remet le numéro de salle à 0x21 (aucune). | sûr, original |
| `void *CScene_Ctor(void *arg0, s32 arg1)` | `0x02085548` | Constructeur du décor de la salle arg1 : vide les six modèles et les six groupes de murs, puis charge la salle. | sûr, original |
| `s32 World_CheckTriggerZones(u8 *arg0, u8 *arg1)` | `0x02086108` | Teste si l'acteur arg1 est dans une boîte de la liste World+0x34 : type 0x12 = sortie vers une autre salle, 0x13 = zone qui lance un script. | sûr |
| `void *World_FindActor(s32 unused, s32 arg1, s32 arg2)` | `0x02087268` | Renvoie le premier acteur de la salle de type arg1 et d'id arg2, ou 0. | sûr |
| `void World_UnloadRoom(void *arg0)` | `0x02087f18` | Décharge la salle : décor, acteurs, lumières, effets et zones, puis met le numéro de salle à 0x21 (aucune). | sûr |
| `void World_Update(void *arg0)` | `0x02087fe4` | Mise à jour de la salle : murs qui s'effacent, effets, éclairage selon l'heure et zones de sortie si aucun menu n'est en attente. | sûr |
| `void World_LoadRoom(void *arg0, s32 arg1)` | `0x02088048` | Charge la salle arg1 : décor (+0xFC), meubles, joueur (+0xF8), effets et éclairage ; prépare aussi le désert pour la salle 9. | sûr |
| `u8 *World_Ctor(u8 *o)` | `0x02088180` | Constructeur de World : aucune salle (0x21), pas de joueur, puis enregistre l'objet dans gWorld (0x0213e580) et crée les effets gParticleEffects (0x0213e56c). | sûr |
| `s32 Room_GetModelDesc(s32 arg0, s32 arg1)` | `0x02088200` | Renvoie la description du modèle 3D arg1 de la salle arg0 : table gRoomModelTable (0x021332e0), entrée +0x14 de 8 octets (animations, fichier, nombre). | sûr |
| `u16 Room_GetNightNodes(s32 arg0)` | `0x02088218` | Renvoie les numéros des deux parties du décor visibles la nuit dans la salle arg0 (octets du u16 +0x12, 0xFFFF = aucune). | sûr |
| `u16 Room_GetSpecialModelIndex(s32 arg0)` | `0x0208822c` | Renvoie le numéro du modèle de la salle arg0 dessiné à part (drapeau 0x10000, probablement ciel ou lointain) ; 0xFFFF = aucun. | probable |
| `u16 Room_GetModelCount(s32 arg0)` | `0x02088240` | Renvoie le nombre de modèles 3D de la salle arg0 (u16 +0xE de sa description). | sûr |
| `M2C_UNK **CInteractableElevator_Dtor(M2C_UNK **arg0)` | `0x020914ec` | Destructeur complet de l'interaction pour l'ascenseur (CInteractableElevator) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableElevator_DeletingDtor(M2C_UNK **arg0)` | `0x02091510` | Destructeur de l'interaction pour l'ascenseur (CInteractableElevator) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `void CInteractableElevator_GoToRoom(void *arg0, s32 arg1)` | `0x0209153c` | Fait marcher le joueur dans l'ascenseur puis programme le menu 2 CMap pour la pièce arg1 (0xD hall, 0x1B 2e étage, 0x14 penthouse, 0x13 terrasse) ; met le bit 0x80000 de State. | sûr |
| `s32 CInteractableElevator_DoAction(u8 *arg0, s32 arg1)` | `0x0209170c` | Ascenseur : 0x4A mène au hall (0xD), 0x4B au 2e étage (0x1B), 0x4C au penthouse (0x14), 0x4D à la terrasse (0x13) ; 0x50 pirate l'accès au penthouse (drapeau 0x2E remis à 0). | sûr, original |
| `u8 *CInteractableElevator_Ctor(u8 *arg0, u8 *arg1)` | `0x02091834` | Crée les étages proposés selon la pièce ; penthouse et terrasse doivent être construits. Avec le drapeau 0x2E, il faut pirater : objectif 0x1F et State +0x5F d'au moins 5. | sûr, original |
| `s32 Zone_Contains(u8 *arg0, u8 *arg1)` | `0x0209b0ec` | Teste si la position arg1 est dans la zone arg0 en x et z (centre +0, demi-tailles +0xC et +0x14) ; la hauteur est ignorée. | sûr |
| `void Zone_GetRandomPoint(s32 *arg0, s32 *arg1)` | `0x0209b190` | Écrit dans arg1 un point au hasard de la zone arg0, en x et z ; la hauteur reste celle du centre. | sûr |
| `void Zone_Dtor(void)` | `0x0209b29c` | Destructeur vide d'une zone de pièce ; appelé juste avant de libérer sa mémoire. | sûr |
| `void Zone_CtorGeneric(void *arg0)` | `0x0209b2a0` | Constructeur d'une zone ordinaire de 0x1C octets : centre à zéro, taille par défaut, type +0x18 à 21 (aucun), +0x19 à +0x1B à 0xFF. | sûr |
| `void Zone_BaseCtor(void *arg0)` | `0x0209b2fc` | Constructeur de base commun aux zones spéciales (promenade, poussière, sortie, déclencheur) : centre à zéro, type +0x18 à 21, champs +0x19 à +0x1B à 0xFF. | sûr |
| `void *Zone_CtorDust(void *arg0)` | `0x0209b358` | Constructeur d'une zone de type 1, où le jeu fait apparaître les tas de poussière (objet 0x100). | probable |
| `s32 World_GetTriggerZones(s32 arg0)` | `0x0209b378` | Renvoie la seconde liste de zones de World (+0x34), celle des sorties (0x12) et des déclencheurs de script (0x13). | sûr |
| `s32 World_GetZoneCount(s32 arg0, s32 arg1)` | `0x0209b380` | Compte les zones de type arg1 dans la pièce ; le type 0x12 renvoie toute la liste +0x34, sorties et déclencheurs de script compris. | sûr |
| `void *World_GetZone(s32 arg0, s32 arg1, s32 arg2)` | `0x0209b3e0` | Renvoie la zone numéro arg2 parmi celles du type arg1, ou 0 ; le type 0x12 parcourt toute la liste +0x34, sorties et déclencheurs. | sûr |
| `void *World_AddZone(void *arg0, void *arg1, void *arg2, s32 arg3)` | `0x0209b488` | Crée une zone de type arg3 (centre arg1, demi-taille arg2) et l'ajoute à World : types 0x12 et 0x13 dans la liste +0x34, les autres en +0. Renvoie la zone, ou 0 pour le type 21. | sûr |
| `void World_DestroyZones(VA *arg0)` | `0x0209b648` | Libère toutes les zones des deux listes de World (+0 et +0x34) et efface le drapeau +0x68 ; sans effet s'il est déjà nul. | sûr |
| `void World_ResetZones(s32 arg0)` | `0x0209b6fc` | Vide les zones de l'ancienne pièce si besoin, puis met le drapeau +0x68 : les listes sont prêtes pour la nouvelle pièce. | sûr |
| `void *World_InitZones(void *arg0)` | `0x0209b724` | Construit au démarrage les deux listes de zones vides de World (+0 et +0x34) et met le drapeau +0x68 à zéro. | sûr |
| `void ZoneExit_Enter(u8 *arg0)` | `0x0209b838` | Fait sortir le joueur vers la pièce +0x19, entrée +0x1A : ouvre la porte +0x1C, sinon passe par CMap. Une pièce en travaux (date State +0x4418) mène à 0x16, ou à 0x17 à moins de 4 h de la fin. | sûr |
| `void ZoneExit_SetDoor(void *arg0, s32 arg1)` | `0x0209b9d0` | Attache à la zone de sortie l'acteur porte CActorMapExit (arg1, gardé en +0x1C). | sûr |
| `void ZoneExit_SetDestination(void *arg0, s8 arg1, s8 arg2)` | `0x0209b9d8` | Fixe la destination d'une zone de sortie : arg1 pièce (+0x19), arg2 numéro d'entrée dans cette pièce (+0x1A). | sûr |
| `void *ZoneExit_Ctor(void *arg0)` | `0x0209b9e4` | Constructeur d'une zone de type 0x12, sortie vers une autre pièce, sans porte attachée (+0x1C = 0). | sûr |
| `void *Zone_CtorWander(void *arg0)` | `0x0209ba0c` | Constructeur d'une zone de type 0, où les PNJ choisissent un point au hasard pour se promener. | probable |
| `void RoomGrid_PlaceActor(Thing *t, s32 x, s32 z, s32 dir, House *h)` | `0x020c1eb4` | Place l'acteur arg0 dans la pièce selon la grille arg4 : arg1, arg2 = case et arg3 = direction, ou numéro de mur et case pour un objet mural. | sûr |
| `u16 RoomGrid_GetFileId(s32 arg0)` | `0x020c3fc8` | Renvoie le numéro de fichier de la grille de placement de la pièce aménageable arg0 (table gRoomGridFiles (0x02127754)). | sûr |
