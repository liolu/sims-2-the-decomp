# Hôtel : chambres, clients, factures

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

L'hôtel est à State+0x41F8 (`Hotel_...`) : six chambres de 0x58 octets (jusqu'à 14 meubles), salles disponibles à +0x210, salles construites à +0x218, fins de travaux à +0x220. Les factures sont à State+0x41E4 (`Bills_...`), la saleté dans `Ick_...` et `Dust_...`.

### Pour un mod

- **Prix d'une nuit** : `Room_GetBasePrice` (`0x02077c88`) (400 à 1000) ; note complète : `Npc_GetRoomBill` (`0x0207fcfc`).
- **Clients** : `Npc_UpdateArrivals` (`0x0207ee48`), `Npc_CheckIn` (`0x0207f2e8`), `Npc_CheckOut` (`0x0207f63c`).
- **Ouvrir une salle** : `Hotel_SetRoomUnlocked` (`0x02073580`) (peut être construite) ou `Hotel_SetRoomBuilt` (`0x020734a0`) (construite). La seconde peut lancer la suite de l'histoire : sauvegardez avant.
- **Nettoyer** : `Dust_ClearAllRooms` (`0x0205f278`), `Ick_ClearAll` (`0x02074344`).

```lua
-- chambres deux fois plus chères, factures à zéro
nds.hook(0x02077c88, function(salle, r1, r2, r3, original)
	local prix, r = original(salle, r1, r2, r3)
	return prix * 2, r
end)
nds.hook(0x020759e4, function() return 0, 0 end)
```

## Toutes les fonctions

100 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [ov001](#ov001), [ov004](#ov004), [ov012](#ov012).

### main

Module principal, toujours chargé, 85 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CActorObject_SetDirtyVariant(Obj *o, u16 page, s32 mode)` | `0x02011cdc` | Remplace l'objet par sa version sale ou propre : arg1 = id propre, arg2 = 1 pour sale ; met aussi à jour la table de la pièce (State +0x41F8). | sûr |
| `M2C_UNK **CSetDirtyController_Dtor(M2C_UNK **arg0)` | `0x020282c4` | Destructeur du contrôleur qui salit ou nettoie un objet (type 0x3E) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CSetDirtyController_DeletingDtor(u8 **arg0)` | `0x020282f4` | Destructeur avec suppression du contrôleur qui salit ou nettoie un objet (type 0x3E) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CSetDirtyController_GetParams(s32 arg0)` | `0x0202832c` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui salit ou nettoie un objet (type 0x3E). | sûr, original |
| `void CSetDirtyController_Update(void *arg0)` | `0x02028334` | Remplace l’objet par sa version sale ou propre avec CActorObject_SetDirtyVariant, seulement dans une pièce de l’hôtel, puis se termine. | sûr, original |
| `void CSetDirtyController_SetParams(s32 arg0, s32 arg1)` | `0x020283b0` | Règle le contrôleur qui salit ou nettoie un objet (type 0x3E) : copie l’objet (+0x10, 0 = soi-même), l’id de sa version propre (+0x14) et l’état voulu (+0x16 : 1 = sale). | sûr, original |
| `void *CSetDirtyController_Ctor(void *arg0, void *arg1)` | `0x020283ec` | Constructeur du contrôleur qui salit ou nettoie un objet (type 0x3E) : objet nul, id 0x14B = aucun et état propre. | sûr, original |
| `void *CSetDirtyControllerParams_Ctor(void *arg0)` | `0x02028464` | Constructeur des paramètres de CSetDirtyController : objet nul (+0x10), id 0x14B = aucun (+0x14), état propre (+0x16 = 0). | sûr |
| `void GuestEvent_LeavesPayingFlirty(M2C_UNK arg0)` | `0x02061f28` | Appel d'un client amoureux (texte 0x8DD) : il quitte l'hôtel en payant sa note ; libère sa chambre dans la table State+0x2BC0. | sûr |
| `void GuestEvent_LeavesWithoutPayingLoopy(M2C_UNK arg0)` | `0x020623b0` | Appel d'un client dérangé (texte 0x8B9) : il quitte l'hôtel sans payer ; libère sa chambre dans la table State+0x2BC0. | sûr |
| `void GuestEvent_LeavesWithoutPayingAngry(M2C_UNK arg0)` | `0x020628cc` | Appel d'un client en colère (texte 0x89B) : il quitte l'hôtel sans payer ; libère sa chambre dans la table State+0x2BC0. | sûr |
| `void GuestEvent_SneaksOutAngry(M2C_UNK arg0)` | `0x0206295c` | Appel d'un client en colère (texte 0x897) : il quitte l'hôtel sans payer (voleur repenti) ; libère sa chambre dans la table State+0x2BC0. | sûr |
| `void GuestEvent_LostInDesertSad(M2C_UNK arg0)` | `0x02062d20` | Appel d'un client triste (texte 0x87E) : il quitte l'hôtel sans payer (perdu au désert) ; libère sa chambre dans la table State+0x2BC0. | sûr |
| `void GuestEvent_LeavesPayingSad(M2C_UNK arg0)` | `0x02062d4c` | Appel d'un client triste (texte 0x87D) : il quitte l'hôtel en payant sa note ; libère sa chambre dans la table State+0x2BC0. | sûr |
| `void GuestEvent_LeavesPayingHappy(M2C_UNK arg0)` | `0x020630e4` | Appel d'un client joyeux (texte 0x860) : il quitte l'hôtel en payant sa note ; libère sa chambre dans la table State+0x2BC0. | sûr |
| `u16 Hotel_GetObjectOfMonth(s32 arg0, s32 arg1)` | `0x02072da4` | Renvoie le numéro d'objet rangé en +0x31C pour le mois arg1 ; utilisé par le script qui crée l'objet du mois de la console. | probable |
| `void Hotel_ReadSave(s32 arg0)` | `0x02072db4` | Relit l'hôtel (State+0x41F8) depuis la sauvegarde : 6 chambres meublées, salles disponibles et construites, fins de travaux, chaudière et statue. | sûr |
| `void Hotel_WriteSave(s32 arg0)` | `0x02072ed0` | Écrit l'hôtel (State+0x41F8) dans la sauvegarde, dans le même ordre que la lecture : chambres, salles, travaux, chaudière et statue. | sûr |
| `void Hotel_CatchUpTimers(void *arg0, s32 dummy, volatile s32 arg2)` | `0x02072fec` | Rattrape le temps passé console éteinte jusqu'à arg2 : consomme les barres de combustible (+0x2C8) et les offrandes de la statue (5 par semaine, +0x2D0). | sûr |
| `s32 Hotel_IsStatueOfferingActive(void *arg0)` | `0x020730b4` | Renvoie 1 si les offrandes à la statue égyptienne courent encore : échéance +0x2D4 pas encore dépassée par l'heure State+0x480C. | sûr |
| `void Hotel_Update(Obj *o)` | `0x020730dc` | Met à jour l'hôtel selon l'heure : combustible, offrandes, fin des travaux (date +0x220 par salle, active le drapeau associé) et humeur du personnage 5 (Bigfoot). | sûr |
| `void Hotel_StartStatueOffering(void *arg0)` | `0x02073334` | Après une offrande à la statue, fixe l'échéance +0x2D4 à une semaine (0x93A80 secondes) si la précédente est passée. | sûr |
| `void Hotel_StartFurnace(void *arg0)` | `0x02073364` | Après l'ajout d'une barre, fixe la fin de combustion +0x2CC à 3 jours plus 2 heures par point de State+0x5F et active le bit 4 de State. | sûr |
| `s32 Hotel_IsBigfootUpsetRecent(void *arg0)` | `0x020733bc` | Renvoie 1 si moins de 24 heures ont passé depuis la date +0x2DC ; utilisé seulement pour le personnage 5 (Bigfoot) et son humeur. | probable |
| `s32 Hotel_GetScore(u8 *obj)` | `0x020733f0` | Calcule le score de l'hôtel : somme de l'octet +2 de la table gRoomBuildInfo (0x0211f9ec) pour chacune des 33 salles construites (100 au maximum affiché). | sûr |
| `void Hotel_SetBuiltTrigger(void *arg0, u8 arg1, s8 arg2)` | `0x02073444` | Retient que la fin de construction de la salle arg1 devra activer le drapeau arg2 (une seule paire, en +0x336 ; 0x21 et 0x58 = vide). | sûr |
| `void Hotel_SetRoomBuilt(u8 *arg0, s32 arg1, s32 arg2)` | `0x020734a0` | Marque la salle arg1 comme construite ou non (bits +0x218, donc State+0x4410) et active le drapeau associé ; la salle 0x1C note aussi l'heure. | sûr |
| `s32 Hotel_IsRoomBuilt(s32 arg0, s32 arg1)` | `0x0207355c` | Renvoie 1 si la salle arg1 est construite (bits +0x218 de l'hôtel, donc State+0x4410). | sûr |
| `void Hotel_SetRoomUnlocked(s32 arg0, s32 arg1, s32 arg2)` | `0x02073580` | Rend la salle arg1 disponible ou non à la construction (bits +0x210 de l'hôtel, donc State+0x4408). | sûr |
| `s32 Hotel_IsRoomUnlocked(s32 arg0, s32 arg1)` | `0x020735a8` | Renvoie 1 si la salle arg1 est disponible à la construction (bits +0x210 de l'hôtel, donc State+0x4408). | sûr |
| `s32 Hotel_IsPenthouseOccupied(void)` | `0x020735cc` | Renvoie 1 dans la salle 0x14 (Penthouse) quand la mission State+0x2F78 vaut 1, 2 ou 3 non terminée : les meubles sont alors bloqués. | sûr |
| `s32 Hotel_HasTrashInRoom(void *arg0)` | `0x02073674` | Renvoie 1 si la chambre courante (+0x2E0) contient un objet numéro 6 à 8 (débris), ce qui empêche certaines actions sur les meubles. | sûr |
| `void Hotel_CleanAllRooms(Slot *p)` | `0x020736bc` | Remet les 6 chambres en état : retire les débris (objets 6 à 11) et remplace chaque meuble sale par sa version propre (numéro - 1) ; lancée par le bit 0x100 de State. | sûr |
| `s32 Hotel_TrashObject(u8 *arg0, s32 arg1, s32 arg2)` | `0x020739d4` | Remplace le meuble arg2 de la chambre arg1 par un débris (objet 6 à 11 selon sa taille) ; refusé dans la salle où se trouve le joueur. | sûr |
| `void Hotel_RemoveObject(u8 *arg0, s32 arg1, s32 arg2)` | `0x02073b48` | Retire le meuble arg2 de la chambre arg1, décale les suivants et met à jour le compte par catégorie (+0x38) et le total (+0x54). | sûr |
| `void Hotel_RemoveObjectFromCurrentRoom(void *arg0, s32 arg1)` | `0x02073c24` | Retire le meuble arg1 de la chambre courante (+0x2E0) ainsi que son acteur dans la liste +0x2E4, puis met à jour les compteurs. | sûr |
| `void Hotel_AddObjectToCurrentRoom(u8 *arg0, B4 arg1, u8 *arg2)` | `0x02073cd0` | Ajoute le meuble arg1 (4 octets : objet, x, y, direction) à la chambre courante, retient son acteur et augmente les compteurs. | sûr |
| `void Hotel_InitNewGame(Obj *o)` | `0x02073d48` | Prépare l'hôtel d'une nouvelle partie : 6 chambres avec 6 meubles de la table gNewGameFurniture (0x0211fa70), objets du mois et tous les compteurs vides. | sûr |
| `void *Hotel_GetRoomInfo(s32 arg0)` | `0x02073f6c` | Renvoie la fiche de la salle arg0 dans gRoomBuildInfo (0x0211f9ec) (4 octets) : u16 prix ou valeur, u8 score, u8 lien vers une autre salle. | sûr |
| `s32 Hotel_GetGuestRoomId(s32 arg0)` | `0x02073f7c` | Renvoie le numéro de salle de la chambre arg0 (0 à 5) : 8, 29, 17, 15, 18 ou 20 (table gGuestRooms (0x0211f9d4)). | sûr |
| `s32 Hotel_FindGuestRoom(s32 arg0)` | `0x02073f8c` | Renvoie l'indice 0 à 5 de la chambre meublable qui correspond à la salle arg0, ou -1 si cette salle n'en est pas une. | sûr |
| `void Ick_SpawnInRoom(Pair *a, s32 id)` | `0x02073fdc` | À l'entrée dans la salle arg1, crée ses tas de saleté (objet 0x101) à des endroits libres ; un personnage d'humeur 4 a 5 % de chance d'en ajouter. | sûr |
| `void Ick_ClearAll(u8 *arg0)` | `0x02074344` | Efface les 30 tas de saleté de la liste arg0 (octet « présent » de chaque paire) à l'entrée d'une salle, quand le bit 0x100 de State demande la remise en état de l'hôtel. | sûr |
| `u16 Ick_Count(s32 arg0)` | `0x02074368` | Renvoie le nombre de tas de saleté présents dans tout l'hôtel, 30 au plus. | sûr |
| `void Ick_Add(Pair *a, s32 id, s32 n)` | `0x020743a0` | Ajoute arg2 tas de saleté dans la salle arg1 ; si le joueur y est, crée aussi l'objet 0x101 à un endroit au hasard. | sûr |
| `void Ick_RemoveOneFromCurrentRoom(u8 *arg0)` | `0x02074538` | Retire de la liste un tas de saleté de la salle où se trouve le joueur, après son nettoyage. | sûr |
| `void Ick_Init(u8 *arg0)` | `0x020745a0` | Vide la liste des 30 tas de saleté pour une nouvelle partie. | sûr |
| `void Bills_RepossessObject(u8 *arg0)` | `0x02075788` | Factures impayées : retire un meuble au hasard d'une chambre construite et envoie le message 0x49E (objet saisi) ; note la date en +4. | sûr |
| `s32 Bills_ComputeAmount(void)` | `0x020759e4` | Calcule la facture : valeur des salles construites / 10 + prix des meubles / 200, moins 5 % par point de State+0x5C. | sûr |
| `void Bills_MarkPaid(void *arg0)` | `0x02075b2c` | Après paiement : remet à 0 le montant (+8) et le nombre de semaines dues (+0xC), et note l'heure du paiement (+0). | sûr |
| `void Bills_Update(s32 *arg0)` | `0x02075b54` | Ajoute une facture chaque samedi à 11 h, 2 au plus ; au-delà, fait saisir un meuble par semaine. Actif seulement avec le drapeau 0x13. | sûr |
| `void Bills_Init(void *arg0)` | `0x02075d2c` | Prépare les factures d'une nouvelle partie : heure de départ, aucun montant et +0xC à -1 (pas encore commencé). | sûr |
| `void Room_GetScoreRate(s32 *arg0, s32 mode)` | `0x02077aac` | Écrit dans *arg0 la part du prix de la nuit due au score de l'hôtel, multipliée selon la chambre : 0x1D x2,1, 0x0F x2,2, 0x12 x2,3, 8 x2,4, 0x14 x2,5. | sûr |
| `s32 Room_GetBasePrice(s32 arg0)` | `0x02077c88` | Renvoie le prix de base par type de chambre : 0x1D 400, 0x0F 600, 0x12 700, 8 800, 0x14 (penthouse) 1000, sinon 0. | sûr |
| `s32 Npc_FindGuestRoom(s32 arg0, s32 arg1)` | `0x02077db4` | Cherche le PNJ arg1 parmi les cinq chambres louées (arg0+0x9E4, 8 octets chacune) et renvoie son entrée {salle, PNJ, nuits}, ou 0. | sûr |
| `s32 Npc_IsHotelGuest(s32 arg0, s32 arg1)` | `0x02077e08` | Renvoie 1 si le PNJ arg1 occupe une des cinq chambres louées et se trouve dans l'état 5 (client installé). | sûr |
| `u8 Npc_GetRoomOccupant(O *o, s32 id)` | `0x02077e4c` | Renvoie le PNJ qui occupe la salle arg1, 0x3F si personne ; pour le penthouse (0x14), missions 1 à 3 donnent les PNJ 6, 4 et 14. | sûr |
| `s32 Npc_IsRoomVacant(u8 *arg0, s32 arg1)` | `0x02077ef4` | Renvoie 1 si la chambre arg1 est libre ; le penthouse (0x14) est occupé d'office pendant les missions 1 à 3. | sûr |
| `void Npc_SetNextArrival(void *arg0, s32 arg1)` | `0x02077f9c` | Choisit le prochain PNJ qui viendra à l'accueil (+0x9E0, 0x3F = au hasard) ; appelée après un envoi de publicité réussi du menu spam. | sûr |
| `void Npc_SimulateAbsence(O *o, const Stamp *last, const Stamp *now)` | `0x02077fa4` | Rattrape le temps passé hors jeu entre arg1 et arg2 : départs de clients et nouvelles de l'accueil (+0xD0C, 12 octets chacune, textes 0x9E6 à 0xA0F) ; un recul de l'horloge donne le texte 0x9EF. | sûr |
| `void Npc_UpdateFurnitureDemands(W *w)` | `0x0207b654` | Vérifie les chambres louées : sans canapé, lit, toilettes, douche, lavabo ou frigo, le client réclame (textes 0xA12 à 0xA17) ; sinon valide la demande 0xA19 quand le meuble est posé. | sûr |
| `void Npc_ShowAbsenceNews(u8 *base)` | `0x0207bb64` | Affiche une par une les nouvelles d'absence (+0xD0C) en conversation ; pour un tricheur d'horloge (0x9EF), lance la vidéo et une invasion d'aliens dans neuf salles. | sûr |
| `u8 Npc_PickRandomGuest(W *w, s32 self)` | `0x0207bf4c` | Choisit au hasard un client installé (état 5) autre que le PNJ arg1 ; renvoie son id ou 0x3F. | sûr |
| `void Npc_UpdateArrivals(O *o)` | `0x0207ee48` | Fait arriver un client à l'accueil (salle 0x0D, état 1) s'il y a une place et moins de deux en attente ; il patiente 8 heures. Suit +0x9E0 et le score demandé par le PNJ. | sûr |
| `void Npc_CheckIn(O *o, s32 idx, s32 kind)` | `0x0207f2e8` | Installe le PNJ arg1, en attente, dans la chambre arg2 : état 5, séjour de 1 à 3 nuits, compteur de clients State+0x84 augmenté, puis départ vers une sortie. | sûr |
| `void Npc_CheckOut(O *o, s32 idx)` | `0x0207f63c` | Encaisse le séjour du PNJ arg1 (état 2) selon l'humeur : prix x nuits, moitié s'il est en colère, pourboire sinon ; dit un texte 0x9D7 et suivants, puis libère la chambre. | sûr |
| `void Npc_RemoveGuest(O *o, s32 idx, s32 pay)` | `0x0207fa64` | Libère la chambre louée numéro arg1 (0 à 4) et envoie le client vers une sortie ; arg2 non nul = il paie, la moitié s'il est en colère. | sûr |
| `s32 Npc_GetRoomBill(O *o, s32 idx)` | `0x0207fcfc` | Calcule le prix de la chambre louée arg1 : base du type, score de l'hôtel et valeur des meubles selon les nuits ; +5 % quand l'aspiration vaut 0. | sûr |
| `void Npc_RemoveGuestById(s32 arg0, s32 arg1, s32 arg2)` | `0x0207feb4` | Fait quitter l'hôtel au client dont l'id de PNJ est arg1 ; arg2 non nul = il paie son séjour. | sûr |
| `void Npc_UpdateDepartures(O *o)` | `0x0207ff00` | Quand le séjour d'un client est fini, l'envoie payer à l'accueil (état 2, salle 0x0D) jusqu'à 18 h ; s'il n'est pas encaissé à temps, il part tout seul en payant. | sûr |
| `void Npc_GetStayEndTime(s32 *arg0, void *arg1)` | `0x020826e4` | Copie dans *arg0 la date de fin d'attente ou de séjour (+0x20, en secondes) de la fiche de PNJ arg1. | sûr |
| `M2C_UNK **CInteractableFurnace_Dtor(M2C_UNK **arg0)` | `0x02092afc` | Destructeur complet de l'interaction pour la fournaise nucléaire (CInteractableFurnace) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableFurnace_DeletingDtor(M2C_UNK **arg0)` | `0x02092b20` | Destructeur de l'interaction pour la fournaise nucléaire (CInteractableFurnace) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableFurnace_DoAction(Obj *o, s32 i)` | `0x02092b4c` | Fournaise nucléaire : 0x37 ajoute une barre, 0x38 remplit à 6 (State +0x44C0, stock State +0x24), 0x39 recharge le détecteur au prix d'une barre. | sûr, original |
| `S14 *CInteractableFurnace_GetDefinition(void)` | `0x02092c4c` | Renvoie la définition gFurnaceDefinition (0x02134014) en y fixant le nom selon les barres présentes : texte 0x7A8 + State +0x44C0 (0 à 6). | sûr, original |
| `void CInteractableFurnace_UpdateActions(u8 *arg0)` | `0x02092c7c` | Reconstruit les actions de la fournaise : ajouter ou remplir, « Furnace is full! » ou « No fuel rods », et charger le détecteur de métaux si plus d'une barre (charge State +0x41DC). | sûr |
| `void *CInteractableFurnace_Ctor(void *arg0, s32 arg1)` | `0x02092f14` | Crée la fournaise nucléaire (objet 0x1F) et calcule ses actions selon les barres et le détecteur. | sûr, original |
| `M2C_UNK **CInteractableIck_Dtor(M2C_UNK **arg0)` | `0x02092f60` | Destructeur complet de l'interaction pour une flaque de saleté (CInteractableIck) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableIck_DeletingDtor(M2C_UNK **arg0)` | `0x02092f84` | Destructeur de l'interaction pour une flaque de saleté (CInteractableIck) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableIck_DoAction(u8 *arg0, s32 arg1)` | `0x02092fb0` | Action 0x53 « Clean Up » : efface la saleté de la pièce dans State +0x45E4, fait frotter le joueur avec l'éponge (objet 0x120) puis supprime la flaque. | sûr, original |
| `void CInteractableIck_Ctor(void *arg0, s32 arg1)` | `0x02093200` | Crée la flaque de saleté « Ick Pile » (objet 0x101) avec l'action nettoyer (0x53). | sûr, original |
| `void *CInteractableTrash_DeletingDtor(void *arg0)` | `0x02099bd4` | Destructeur de l'interaction pour des débris (CInteractableTrash) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `void *CInteractableTrash_Dtor(void *arg0)` | `0x02099c24` | Destructeur complet de l'interaction pour des débris (CInteractableTrash) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `s32 CInteractableTrash_DoAction(void *arg0)` | `0x02099c6c` | Débris d'un objet cassé : l'action « Dispose » envoie le message 0xA, qui lance le nettoyage. | sûr, original |
| `void *CInteractableTrash_Ctor(void *arg0, M2C_UNK arg1, s32 arg2)` | `0x02099ce4` | Crée des débris (objets 6 à 0xB) avec « Dispose » (0x13) ; ils ne peuvent pas être posés depuis les poches. | sûr, original |

### ov001

Vidéos et construction, 2 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CBuildMenu_BuildRoomList(void *arg0)` | `0x02149b8c` | Remplit la liste +0x4C (nombre +0x40) des salles achetables ; drapeau 9 actif : seulement la salle 4 (casino) tant qu'elle manque ; les autres exigent le drapeau 0x13. | sûr |
| `void CBuildMenu_UpdateConfirm(Obj *o)` | `0x02149e3c` | Page de confirmation : si oui, retire le prix de l'argent et lance la construction, terminée 0x7080 secondes de jeu plus tard moins un bonus ; salle 4 immédiate. | sûr |

### ov004

Accueil de l’hôtel, 6 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CCheckInMenu_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur simple du registre de l'hôtel CCheckInMenu : remet la table virtuelle de CMenu sans libérer la mémoire. | sûr, original |
| `u8 *CCheckInMenu_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur avec suppression du registre de l'hôtel CCheckInMenu : remet la table virtuelle de CMenu puis libère la mémoire. | sûr, original |
| `void CCheckInMenu_Stop(void *arg0)` | `0x02149b8c` | Ferme le registre : détruit les sprites, rend les commandes au joueur sauf si le menu 0x2C va s'ouvrir, et relâche le client en attente. | sûr, original |
| `void CCheckInMenu_DrawText(u8 *arg0, s32 *arg1)` | `0x02149c54` | Écrit les textes du registre : nom du client ou titre et score de l'hôtel, puis les cinq chambres, dont la couleur change selon leur disponibilité. | sûr |
| `void CCheckInMenu_Update(O *o)` | `0x02149f3c` | Gère le registre : en mode accueil (+0x26 = 0), attribue la chambre libre touchée au client et ouvre une conversation ; sinon ouvre la fiche de chambre. | sûr, original |
| `void CCheckInMenu_Start(u8 *arg0)` | `0x0214a318` | Ouvre le registre de l'hôtel : fond 0x86F, client et joueur se font face, puis icône libre, indisponible ou portrait de l'occupant pour cinq chambres. | sûr, original |

### ov012

Ov012, 7 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CRoomInfoMenu_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur complet du menu d'informations d'une chambre : remet seulement les tables virtuelles, sans libérer la mémoire. | sûr, original |
| `u8 *CRoomInfoMenu_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur du menu d'informations d'une chambre avec suppression : remet la table de base puis libère la mémoire. | sûr, original |
| `void CRoomInfoMenu_Stop(void)` | `0x02149b8c` | Ferme le menu d'informations d'une chambre : réinitialise les décors et détruit tous les acteurs de l'écran courant. | sûr, original |
| `void CRoomInfoMenu_ShowHelp(u8 *arg0, s32 arg1)` | `0x02149bc4` | Affiche par-dessus la fiche une bulle d'aide contenant le texte arg1 ; ne redessine rien si une bulle est déjà ouverte (+0x35). | sûr |
| `void CRoomInfoMenu_DrawInfo(O *o)` | `0x02149d74` | Écrit la fiche de la chambre +0x30 : nom, client, humeur, départ, puis prix de base, objets x 20, bonus du score et total (x 1,05 environ avec l'aspiration Fortune). | sûr |
| `void CRoomInfoMenu_Update(u8 *arg0)` | `0x0214a2a8` | Gère la fiche de chambre : touche A ou bouton en bas à droite pour revenir au menu 0x29, toucher d'une ligne pour son aide (textes 0xA22 à 0xA2B). | sûr, original |
| `void CRoomInfoMenu_Start(u8 *arg0)` | `0x0214a684` | Ouvre la fiche de la chambre +0x30 : cherche le client logé (0x2D si aucun), affiche son portrait et le décor 0x142B, puis écrit les informations. | sûr, original |
