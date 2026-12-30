# Scripts des salles

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Chaque salle a un fichier de scripts : groupes d'acteurs, scripts, trajets de caméra. `ScriptSet_RunScript` (`0x02052800`) lance un script ; un `CScriptController` exécute ses commandes. Les 82 commandes sont dans la table `0x0211e4f0` et s'appellent `Script_Op...` : la première valeur est le contexte, la seconde l'adresse des paramètres.

### Pour un mod

- **Commandes utiles** : `Script_OpGoToRoom` (`0x0204231c`) (0x0F), `Script_OpAddMoney` (`0x02041720`) (0x20), `Script_OpPlayMusic` (`0x0204276c`) (0x05).
- **Suivre un script** : accrochez une ou plusieurs commandes et notez leurs paramètres (des u16).
- **À l'arrivée dans une salle** : `RoomScripts_RunStartScripts` (`0x02052d34`) et `RoomScripts_SpawnStartGroups` (`0x02052ea0`).

```lua
-- voir les scripts qui donnent ou prennent de l'argent
nds.hook(0x02041720, function(contexte, params, r2, r3, original)
	local montant = nds.read16(params)
	nds.log("script : argent", montant)
	return original(contexte, params, r2, r3)
end)
```

## Toutes les fonctions

125 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 125 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `M2C_UNK **CActorScriptVarMonitor_Dtor(M2C_UNK **arg0)` | `0x02015720` | Destructeur complet de CActorScriptVarMonitor, l'acteur invisible qui attend une condition pour lancer un script. | sûr, original |
| `M2C_UNK **CActorScriptVarMonitor_DeletingDtor(M2C_UNK **arg0)` | `0x02015744` | Destructeur de CActorScriptVarMonitor avec suppression de sa mémoire (0x20 octets). | sûr, original |
| `void CActorScriptVarMonitor_Update(void *arg0)` | `0x02015770` | Surveille une condition selon le mode +0x18 (1 drapeau, 2 délai, 3 conversation), puis arrête le script +0x19 et lance celui en +0x1A. | sûr, original |
| `void CActorScriptVarMonitor_SetConversation(void *arg0, s32 arg1, s32 arg2)` | `0x020158e0` | Passe le moniteur en mode 3 : ouvrira la conversation (menu 0xE) avec les deux paramètres rangés en +0x10 et +0x14. | sûr |
| `void CActorScriptVarMonitor_SetTimer(void *arg0, s16 arg1)` | `0x020158f4` | Passe le moniteur en mode 2 : déclenche après le nombre d'images arg1, rangé en +0x1C. | sûr |
| `void CActorScriptVarMonitor_WaitForFlag(void *arg0, s16 arg1)` | `0x02015904` | Passe le moniteur en mode 1 : déclenche quand le drapeau de State numéro arg1 (+0x1C) devient vrai. | sûr |
| `void *CActorScriptVarMonitor_Ctor(void *arg0, s8 arg1, s8 arg2, s8 arg3)` | `0x02015914` | Constructeur du moniteur : arg1 = script à arrêter (+0x19), arg2 = script à lancer (+0x1A), arg3 = se détruire ensuite (+0x1B). | sûr, original |
| `s32 CRunScriptControllerParams_Dtor(s32 arg0)` | `0x0201c6cc` | Destructeur des paramètres de CRunScriptController : appelle seulement le destructeur de base et renvoie l’adresse reçue. | sûr |
| `M2C_UNK **CScriptController_Dtor(M2C_UNK **arg0)` | `0x02027de0` | Destructeur du contrôleur qui place un acteur sous la conduite d’un script (type 0x18) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CScriptController_DeletingDtor(u8 **arg0)` | `0x02027e10` | Destructeur avec suppression du contrôleur qui place un acteur sous la conduite d’un script (type 0x18) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CScriptController_GetParams(s32 arg0)` | `0x02027e48` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui place un acteur sous la conduite d’un script (type 0x18). | sûr, original |
| `void CScriptController_OnActivate(u8 *arg0)` | `0x02027e50` | Selon le mode +0x3A : 1 marche vers le point, 2 se tourne vers lui puis lance un script, 3 joue l’animation de base 1 en boucle. | sûr, original |
| `s32 CScriptController_OnMessage(s32 unused, s32 arg1)` | `0x02028028` | Renvoie 1 aux messages 3 et 0x3E, pour les intercepter pendant le script, et 0 aux autres. | sûr, original |
| `void CScriptController_Update(Self *arg0)` | `0x02028050` | En mode 1, lance le script de fin (+0x3B) une fois le trajet terminé ; en mode 3, relance l’animation de base quand elle finit. | sûr, original |
| `void CScriptController_SetParams(u8 *obj, u8 *params)` | `0x02028168` | Règle le contrôleur qui place un acteur sous la conduite d’un script (type 0x18) : copie position (+0x10), valeur +0x1C, mode (+0x22 : 1 aller, 2 regarder, 3 jouer l’animation) et script de fin (+0x23), puis s’envoie le message 0x3E. | sûr, original |
| `void *CScriptController_Ctor(void *arg0, void *arg1)` | `0x020281e0` | Constructeur du contrôleur qui place un acteur sous la conduite d’un script (type 0x18) : mode 0 et animation de marche 3 par défaut. | sûr, original |
| `void *CScriptControllerParams_Ctor(void *arg0)` | `0x02028278` | Constructeur des paramètres de CScriptController : position nulle (+0x10), animation 3 (+0x20), mode (+0x22) et script de fin (+0x23) à 0. | sûr |
| `M2C_UNK **CRunScriptController_Dtor(M2C_UNK **arg0)` | `0x02028924` | Destructeur du contrôleur qui lance un script de la salle (type 0x30) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CRunScriptController_DeletingDtor(u8 **arg0)` | `0x02028954` | Destructeur avec suppression du contrôleur qui lance un script de la salle (type 0x30) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CRunScriptController_GetParams(s32 arg0)` | `0x0202898c` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui lance un script de la salle (type 0x30). | sûr, original |
| `s32 CRunScriptController_OnMessage(void)` | `0x02028994` | Ignore tous les messages et renvoie toujours 0. | sûr, original |
| `void CRunScriptController_Update(void *arg0)` | `0x0202899c` | Fait apparaître le groupe d’acteurs +0x28, puis exécute le script +0x29 de la salle courante, et se termine. | sûr, original |
| `void CRunScriptController_SetParams(s32 arg0, s32 arg1)` | `0x020289e0` | Règle le contrôleur qui lance un script de la salle (type 0x30) : copie le groupe d’acteurs à faire apparaître (+0x10) et le script à exécuter (+0x11). | sûr, original |
| `void *CRunScriptController_Ctor(u8 *arg0, u8 *arg1)` | `0x02028a14` | Constructeur du contrôleur qui lance un script de la salle (type 0x30) : groupe et script à 0 par défaut. | sûr, original |
| `void *CRunScriptControllerParams_Ctor(void *arg0)` | `0x02028a90` | Constructeur des paramètres de CRunScriptController : groupe (+0x10) et script (+0x11) à 0. | sûr |
| `void Script_OpSetNpcInteractive(s32 arg0, u8 *params)` | `0x0203f96c` | Commande de script 0x4C : active ou désactive (p1) l'interaction du PNJ p0 dans la salle, octet +0x1C de son interaction. | sûr |
| `void Script_OpPlayAttachedObjectSequence(u8 *o, u8 *p)` | `0x0203fa50` | Commande de script 0x51 : enchaîne sur un acteur des animations et l'objet attaché 0x11B, script p2 au début ; rôle exact inconnu. | à vérifier |
| `void Script_OpRestartMusic(s32 arg0, u8 *arg1)` | `0x0203fc48` | Commande de script 0x50 : lance la musique p0 (moins de 0x2A), même si elle joue déjà. | probable |
| `void Script_OpSnapActorToObject(u8 *arg0, u8 *arg1)` | `0x0203fc58` | Commande de script 0x4F : place un acteur à la position et rotation de l'objet 0x24 de la salle, puis joue l'animation 0x28 de cet objet. | sûr |
| `void Script_OpSetActorAttachment(void *arg0, void *arg1)` | `0x0203fdec` | Commande de script 0x4E : supprime l'objet tenu à l'emplacement p4 de l'acteur (p0,p1) et, si p2 = 0, y crée l'objet p3. | sûr |
| `void Script_OpAdvanceActorState211(Unk0203fef8 *obj, u8 *params)` | `0x0203fef8` | Commande de script 0x4D : fait changer l'état +0x211 de l'acteur (p0,p1), animation 0x87 depuis l'état 0 ; rôle exact inconnu. | à vérifier |
| `void Script_OpRunSpecialEvent(void *self, u8 *msg)` | `0x0203ff50` | Commande de script 0x4B : cas spéciaux ; 0x11 affiche les plaques trouvées sur l'objet p1, 0x1E crée l'objet du mois de la console, 0x15 crée un objet selon le héros. | probable |
| `void Script_OpBuildRoom(s32 arg0, u8 *arg1)` | `0x02040554` | Commande de script 0x4A : marque la salle p0 comme construite dans l'hôtel (bits State+0x4410) et déclenche le drapeau associé. | sûr |
| `void Script_OpSetState21D8(s32 arg0, u8 *arg1)` | `0x02040580` | Commande de script 0x49 : écrit le booléen p0 en State+0x21D8 ; il participe au test d'ouverture des conversations. | à vérifier |
| `void Script_OpSetRoomBuiltFlag(s32 arg0, void *arg1)` | `0x020405a8` | Commande de script 0x48 : associe à la salle p0 le drapeau p1, qui sera activé quand elle sera construite. | sûr |
| `void Script_OpUnlockRoom(s32 arg0, u8 *arg1)` | `0x020405d8` | Commande de script 0x47 : active le bit de la salle p0 en State+0x4408, probablement salle disponible à la construction. | probable |
| `void Script_OpIfHasItem(Obj *obj, E *e)` | `0x02040604` | Commande de script 0x46 : si l'objet p0 est dans les poches, lance groupe p1 et script p2, sinon p3 et p4. | sûr |
| `s32 Script_OpShowPopup(s32 arg0, u8 *arg1)` | `0x02040698` | Commande de script 0x45 : affiche le message p0 de la table gScriptPopupTexts (0x0211e8c0) (couples d'id de texte), p1 script à la fermeture, p2 affichage différé. | sûr |
| `void Script_OpSetStateFlag4(void)` | `0x02040724` | Commande de script 0x44 : active le bit 4 des drapeaux généraux State+0 ; rôle exact inconnu. | à vérifier |
| `void Script_OpIfNextMissionReady(void *arg0, void *arg1)` | `0x02040774` | Commande de script 0x42 : si le délai de la mission suivante est écoulé, lance groupe p1 et script p2, sinon p3 et p4. | probable |
| `void Script_OpSetNpcGiftRequest(s32 arg0, void *arg1)` | `0x020407e0` | Commande de script 0x41 : enregistre pour le PNJ p0 l'objet attendu p1 et la valeur p2 (deux emplacements, State+0x3028). | probable |
| `void Script_OpQueueEntry47A0(void *arg0, u8 *arg1)` | `0x02040820` | Commande de script 0x40 : ajoute en State+0x47A0 (deux places) un id parmi 0x8A, 0x8B, 0x8D, 0x139 selon p0 ; rôle exact inconnu. | à vérifier |
| `void Script_OpSubtractCollectible(s32 arg0, void *arg1)` | `0x020408d4` | Commande de script 0x3F : retire p1 au compteur d'objets ramassés p0 (octets en State+0x24). | sûr |
| `void Script_OpIfCollectibleAtLeast(void *arg0, void *arg1)` | `0x020408fc` | Commande de script 0x3E : si le compteur d'objets ramassés p0 vaut au moins p1, lance groupe p2 et script p3, sinon p4 et p5. | sûr |
| `void Script_OpSwitchState2F9C(void *arg0, void *arg1)` | `0x02040964` | Commande de script 0x3D : lance l'un des dix couples groupe/script selon la valeur 0 à 9 de State+0x2F9C. | sûr |
| `void Script_OpSetNpcFlag1(s32 arg0, u8 *arg1)` | `0x02040a60` | Commande de script 0x3C : active le bit 1 du champ +0x14 de la fiche du PNJ p0 (table State+0x21DC). | probable |
| `void Script_OpIfTimeBetween(u8 *o, u8 *k)` | `0x02040a94` | Commande de script 0x3B : si l'heure est entre p0:p1 et p2:p3, lance groupe p4 et script p5, sinon p6 et p7. | sûr |
| `void Script_OpAddRoomFire(s32 arg0, u8 *arg1)` | `0x02040b4c` | Commande de script 0x3A : ajoute une flamme (10 au plus) au compteur de la salle p0 en State+0x4624 et y fait apparaître l'objet 0x104 si elle est courante. | sûr |
| `void Script_OpRemovePocketItem(s32 arg0, u8 *arg1)` | `0x02040b74` | Commande de script 0x39 : retire l'objet p0 des poches s'il s'y trouve. | sûr |
| `void Script_OpGivePocketItem(void *arg0, void *arg1)` | `0x02040bc4` | Commande de script 0x38 : donne l'objet p0 puis lance le script p1 ; si les six poches sont pleines, lance le script p2. | sûr |
| `void Script_OpPlayCameraPath(u8 *arg0, u8 *arg1)` | `0x02040c1c` | Commande de script 0x37 : fait suivre à la caméra le trajet p2 de la salle pendant p0 (u16), en visant l'acteur (p3,p4). | sûr |
| `void Script_OpSetNpcState(s32 arg0, void *arg1)` | `0x02040d0c` | Commande de script 0x36 : écrit p1 dans le champ d'état +0x10 de la fiche du PNJ p0 (table State+0x21DC). | probable |
| `void Script_OpResetCounter(void)` | `0x02040d34` | Commande de script 0x35 : remet à zéro le compteur de script State+0x2F9B. | sûr |
| `void Script_OpIfCounterAtLeast(void *arg0, void *arg1)` | `0x02040d50` | Commande de script 0x34 : si le compteur State+0x2F9B vaut au moins p0, lance groupe p1 et script p2, sinon p3 et p4. | sûr |
| `void Script_OpIncrementCounter(void)` | `0x02040db4` | Commande de script 0x33 : ajoute un au compteur de script State+0x2F9B. | sûr |
| `void Script_OpRunRandomScript(S *s, volatile u8 *tbl)` | `0x02040dd4` | Commande de script 0x32 : lance au hasard l'un des cinq scripts p0 à p4, les zéros étant ignorés. | sûr |
| `void Script_OpIfFlagsCombined(void *arg0, void *arg1)` | `0x02040e50` | Commande de script 0x31 : combine les drapeaux p0 et p2 selon p1 (0 et, 1 ou, 2 aucun, 3 différents) puis lance p3/p4 ou p5/p6. | sûr |
| `void Script_OpIfGoalActive(void *arg0, void *arg1)` | `0x02040f10` | Commande de script 0x30 : si l'objectif p0 est débloqué mais pas terminé, lance groupe p1 et script p2, sinon p3 et p4. | sûr |
| `void Script_OpIfGoalCompleted(void *arg0, void *arg1)` | `0x02040fa0` | Commande de script 0x2F : si l'objectif p0 est terminé, lance groupe p1 et script p2, sinon p3 et p4. | sûr |
| `void Script_OpIfGoalUnlocked(void *arg0, void *arg1)` | `0x02041010` | Commande de script 0x2E : si l'objectif p0 est débloqué, lance groupe p1 et script p2, sinon p3 et p4. | sûr |
| `void Script_OpIfRoomBuilt(void *arg0, void *arg1)` | `0x02041080` | Commande de script 0x2D : si la salle p0 est construite, lance groupe p1 et script p2, sinon p3 et p4. | sûr |
| `void Script_OpIfStateByte5BAtLeast(void *arg0, void *arg1)` | `0x020410e4` | Commande de script 0x2C : si l'octet State+0x5B+p2 vaut au moins le u16 p0, lance groupe p3 et script p4, sinon p5 et p6. | à vérifier |
| `void Script_OpIfHotelScoreAtLeast(void *arg0, void *arg1)` | `0x0204114c` | Commande de script 0x2B : si le score de l'hôtel atteint le u16 p0, lance groupe p2 et script p3, sinon p4 et p5. | sûr |
| `void Script_OpQueueConversation(s32 unused, u8 *arg1)` | `0x020411bc` | Commande de script 0x2A : ouvre la conversation p0 (menu 14) avec p1, p2, ou attend par un moniteur que le jeu soit prêt ; p0 = 3 ouvre une note. | sûr |
| `void Script_OpFocusCameraOnActor(u8 *arg0, u8 *arg1)` | `0x02041308` | Commande de script 0x29 : place la caméra à (42, 50, -42) de l'acteur (p2,p3) et la fait suivre cet acteur. | sûr |
| `void Script_OpNop28(void)` | `0x02041364` | Commande de script 0x28 : emplacement vide de la table, ne fait rien. | sûr |
| `void Script_OpNop27(void)` | `0x02041368` | Commande de script 0x27 : emplacement vide de la table, ne fait rien. | sûr |
| `void Script_OpShakeCamera(s32 arg0, void *arg1)` | `0x0204136c` | Commande de script 0x26 : secoue la caméra pendant p0 secondes (60 images chacune) avec l'amplitude p2 et joue le son 9. | sûr |
| `void Script_OpSetNpcRequest(s32 arg0, void *arg1)` | `0x020413b0` | Commande de script 0x25 : enregistre pour le PNJ p2 la valeur p0 (s16) et p3 (trois places, State+0x301C) et ajoute l'action 7 à son interaction. | à vérifier |
| `void Script_OpAddRoomDust(void)` | `0x020414d4` | Commande de script 0x24 : ajoute 5 tas de saleté (9 au plus) à la salle courante, compteurs en State+0x4538. | sûr |
| `void Script_OpActorLookAtActor(u8 *o, u8 *k)` | `0x0204150c` | Commande de script 0x23 : tourne l'acteur (p0,p1) vers l'acteur (p2,p3), puis lance le script p4. | sûr |
| `void Script_OpCompleteGoal(s32 arg0, void *arg1)` | `0x020416c0` | Commande de script 0x22 : marque l'objectif p0 comme terminé ; p1 = script lancé à la fermeture du message. | sûr |
| `void Script_OpUnlockGoal(s32 arg0, void *arg1)` | `0x020416f0` | Commande de script 0x21 : débloque l'objectif p0, affiche le texte 0x990 et garde p1 comme script de fermeture. | sûr |
| `void Script_OpAddMoney(u32 param_1, s16 *param_2)` | `0x02041720` | Commande de script 0x20 : ajoute p0 (s16 signé) à l'argent State+0x2F60, borné de 0 à 999999, et cumule gains +4 ou dépenses +8. | sûr |
| `void Script_OpSetActorScriptMode3(u8 *o, u8 *k)` | `0x02041808` | Commande de script 0x1E : remplace le contrôleur de script (0x18) de l'acteur (p0,p1) par le mode 3 ; rôle exact inconnu. | à vérifier |
| `void Script_OpReleaseNpc(void *arg0, void *arg1)` | `0x020418b4` | Commande de script 0x1D : retire le contrôleur de script de l'acteur (p0,p1) et rend un PNJ à son contrôleur normal (5). | sûr |
| `void Script_OpSetNpcMood(u8 *arg0, u8 *arg1)` | `0x0204198c` | Commande de script 0x1C : donne la valeur p2 au champ +0x1A (humeur) de la fiche du PNJ (p0,p1). | probable |
| `void Script_OpMoveActorTo(void *arg0, u8 *arg1)` | `0x02041a08` | Commande de script 0x1B : fait marcher l'acteur (p6,p7) jusqu'à la position s16 p0, puis lance le script p8 ; p9 = animation (0x3F course). | sûr |
| `void Script_OpResetCameraBehindPlayer(void)` | `0x02041bd8` | Commande de script 0x1F : recentre la caméra sur le joueur selon son orientation (état de caméra 9). | probable |
| `void Script_OpPanCameraToActor(u8 *arg0, u8 *arg1)` | `0x02041db8` | Commande de script 0x1A : déplace la caméra vers l'acteur (p4,p5) en 30 images, puis utilise p6. | sûr |
| `void Script_OpSetNpcConversation(s32 unused0, u8 *arg1)` | `0x02041e38` | Commande de script 0x19 : attribue au PNJ p0 la conversation p1 (0xD8 = aucune) avec p2 à p4, table State+0x2FA4, et met à jour son action. | sûr |
| `void Script_OpNop18(void)` | `0x02041fa0` | Commande de script 0x18 : emplacement vide de la table, ne fait rien. | sûr |
| `void Script_OpOpenConversation(void *unused0, u8 *arg1)` | `0x02041fa4` | Commande de script 0x17 : ouvre la conversation p0 (menu 14) avec p1 et p2 ; les ids 3, 0x23 et 0xA6 ouvrent une note (menu 33). | sûr |
| `void Script_OpStartGroupAndScript(void *arg0, void *arg1)` | `0x020420a4` | Commande de script 0x16 : fait apparaître le groupe p0 puis lance le script p1. | sûr |
| `void Script_OpIfFlag(void *arg0, void *arg1)` | `0x020420e0` | Commande de script 0x15 : si le drapeau de jeu p0 est actif, lance groupe p1 et script p2, sinon p3 et p4. | sûr |
| `void Script_OpSetFlag(s32 arg0, void *arg1)` | `0x02042144` | Commande de script 0x14 : donne la valeur p1 au drapeau de jeu p0 (State+0x4814). | sûr |
| `void Script_OpNop13(void)` | `0x02042168` | Commande de script 0x13 : emplacement vide de la table, ne fait rien. | sûr |
| `void Script_OpSetPlayerControl(s32 arg0, u8 *arg1)` | `0x0204216c` | Commande de script 0x12 : p0 = 0 bloque le joueur (bits 0x40 et 0x80 de State, déplacements arrêtés), 1 lui rend le contrôle. | sûr |
| `void Script_OpNop11(void)` | `0x020422cc` | Commande de script 0x11 : emplacement vide de la table, ne fait rien. | sûr |
| `void Script_OpOpenMenu(s32 unused, u8 *arg1)` | `0x020422d0` | Commande de script 0x10 : ouvre le menu p0 avec les paramètres p1 et p2, écran du bas sauf pour la carte de jeu (menu 2). | sûr |
| `void Script_OpGoToRoom(void *arg0, u8 *arg1)` | `0x0204231c` | Commande de script 0x0F : change de salle, p0 = salle et p1 = entrée, en rouvrant CMap (menu 2) et la console du joueur (menu 12). | sûr |
| `void Script_OpPlayAnimation(u8 *arg0, u8 *arg1)` | `0x0204237c` | Commande de script 0x0E : joue l'animation p2 de l'acteur (p0,p1) ; p3, p4 et p5 règlent sa lecture. | sûr |
| `void Script_OpPlaceActor(u8 *arg0, u8 *arg1)` | `0x0204241c` | Commande de script 0x0D : place l'acteur (p6,p7) à la position s16 p0, avec l'angle p8 (1 à 4), et l'inscrit dans la salle. | sûr |
| `void Script_OpSetActorAngle(u8 *arg0, u8 *arg1)` | `0x020425c4` | Commande de script 0x0C : tourne l'acteur (p0,p1) ; p2 vaut 1 = 45°, 2 = 90°, 3 = 180°, 4 = 270°. | sûr |
| `void Script_OpRemoveGroup(void *arg0, u8 *arg1)` | `0x020426d4` | Commande de script 0x0A : retire les acteurs du groupe p0 ; la boucle du jeu semble épargner le dernier du groupe. | sûr |
| `void Script_OpNop0B(void)` | `0x020426ec` | Commande de script 0x0B : emplacement vide de la table, ne fait rien. | sûr |
| `void Script_OpCreateVarMonitor(s32 arg0, void *arg1)` | `0x020426f0` | Commande de script 0x09 : crée un CActorScriptVarMonitor de type 2 avec la valeur u16 p0 et les paramètres p2, p3. | probable |
| `void Script_OpSetSoundVolume(s32 arg0, u8 *arg1)` | `0x0204273c` | Commande de script 0x08 : règle à p0 le volume des effets sonores. | probable |
| `void Script_OpSetMusicVolume(s32 arg0, u8 *arg1)` | `0x0204274c` | Commande de script 0x07 : règle à p0 le volume de la musique. | probable |
| `void Script_OpPlaySound(s32 arg0, u8 *arg1)` | `0x0204275c` | Commande de script 0x06 : joue l'effet sonore de numéro p0. | sûr |
| `void Script_OpPlayMusic(s32 arg0, u8 *arg1)` | `0x0204276c` | Commande de script 0x05 : lance la musique p0 (moins de 0x2A) si elle ne joue pas déjà. | sûr |
| `void Script_OpResumeMusic(void)` | `0x0204277c` | Commande de script 0x04 : reprend la musique mise en pause, sans paramètre. | probable |
| `void Script_OpPauseMusic(void)` | `0x02042788` | Commande de script 0x03 : met la musique en pause, sans paramètre. | probable |
| `void Script_OpSetGroupState(A *a, Cmd *cmd)` | `0x02042794` | Commande de script 0x02 : pour chaque acteur du groupe p0, p1 = 0 supprime, 1 règle le bit 1, 2 règle le bit 4 de ses drapeaux selon p2. | sûr |
| `void Script_OpSetActorState(void *arg0, void *arg1)` | `0x02042890` | Commande de script 0x01 : pour l'acteur (p0,p1), p2 = 0 supprime, 1 règle le bit 1, 2 règle le bit 4 des drapeaux selon p3. | sûr |
| `void Script_OpRemoveActor(void *arg0, void *arg1)` | `0x0204297c` | Commande de script 0x00 : retire l'acteur de rang p1 du groupe p0. | sûr |
| `void Script_RunCommand(u32 arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x0204299c` | Exécute la commande de script arg0 (0 à 0x51) de la table gScriptOps (0x0211e4f0) avec le contexte arg1 et les paramètres arg2. | sûr |
| `s32 ScriptGroup_GetActor(s32 *arg0, s32 arg1)` | `0x020523dc` | Renvoie l'acteur de rang arg1 (à partir de 1, 0 = aucun) du groupe d'apparition arg0. | sûr |
| `void ScriptGroup_Load(Hdr *arg0, u8 *arg1, s16 arg2, u8 *arg3)` | `0x020523fc` | Prépare le groupe d'apparition arg0, numéro arg2, depuis les données de salle arg3 : une fiche par acteur à créer. | sûr |
| `void ScriptSet_RemoveGroup(Unk0205251c *obj, s32 index)` | `0x0205251c` | Marque à supprimer (drapeaux 0x82) les acteurs du groupe arg1 ; le dernier du groupe semble épargné par la boucle. | probable |
| `void ScriptSet_RemoveActor(u8 *arg0, u32 arg1, s32 arg2)` | `0x020525a4` | Marque à supprimer (drapeaux 0x82) l'acteur de rang arg2 du groupe arg1 et vide sa place. | sûr |
| `void ScriptSet_SpawnGroup(u8 *arg0, u32 arg1)` | `0x020525f0` | Fait apparaître les acteurs du groupe arg1 (à partir de 1) d'un jeu de scripts ; le premier appel lance toujours le groupe 1. | sûr |
| `void ScriptSet_LoadScripts(Obj *o, u8 *a1, u8 *a2)` | `0x02052720` | Lit la table des scripts d'une salle : pour chacun, liste des numéros de commande et bloc de paramètres. | sûr |
| `void ScriptSet_RunScript(T *t, u32 idx)` | `0x02052800` | Exécute toutes les commandes du script arg1 (à partir de 1) ; la taille des paramètres vient de gScriptOpSizes (0x021229ac). | sûr |
| `void ScriptSet_Load(Obj *o, Heap *h, Src *s)` | `0x020528c0` | Lit un jeu de scripts de salle arg2 : groupes d'apparition, scripts, trajets de caméra et autres tables, dans le tampon arg1. | sûr |
| `void Script_GetAngleFromCode(s32 *arg0, u32 arg1)` | `0x02052c08` | Convertit un code d'angle en radians dans *arg0 : arg1 vaut 1 = 45°, 2 = 90°, 3 = 180°, 4 = 270°. | sûr |
| `void RoomScripts_RunStartScripts(u8 *arg0)` | `0x02052d34` | À l'arrivée dans une salle, exécute le premier script du jeu commun puis celui du jeu de la mission. | sûr |
| `void RoomScripts_SpawnStartGroups(u8 *arg0)` | `0x02052ea0` | À l'arrivée dans une salle, fait apparaître le premier groupe du jeu commun puis celui du jeu de la mission. | sûr |
| `void CScene_SpawnGroup(void *arg0)` | `0x0208485c` | Fait apparaître le groupe d'éléments arg1 du jeu de scripts courant de la salle. | sûr |
| `void CScene_RunScript(void *arg0)` | `0x02084874` | Lance le script arg1 du jeu de scripts courant de la salle. | sûr |
| `s32 CScene_GetScripts(void *arg0)` | `0x0208488c` | Renvoie le fichier de scripts de la salle (RoomScripts, +0x3C). | sûr |
| `u16 Room_GetScriptFile(s32 arg0)` | `0x0208826c` | Renvoie l'id rom.bin du fichier de scripts de la salle arg0 (u16 +4 de la table gRoomModelTable (0x021332e0)). | sûr |
| `void ZoneTrigger_Run(u8 *arg0)` | `0x0209b74c` | Quand le joueur entre dans un déclencheur : fait apparaître le groupe +0x1D et lance le script +0x1E de la pièce ; une seule fois (+0x1F) si +0x1C vaut 0. | sûr |
| `void ZoneTrigger_SetScript(void *arg0, s8 arg1, s8 arg2, s8 arg3)` | `0x0209b7bc` | Règle un déclencheur : arg1 mode (+0x1C, 0 = une seule fois), arg2 groupe d'acteurs (+0x1D), arg3 script à lancer (+0x1E). | sûr |
| `void *ZoneTrigger_Ctor(void *arg0)` | `0x0209b7cc` | Constructeur d'une zone de type 0x13, déclencheur de script : demi-taille 1.0, mode 2 (répété), groupe et script 0. | sûr |
