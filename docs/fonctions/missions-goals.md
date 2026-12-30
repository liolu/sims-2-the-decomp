# Objectifs et missions

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

L'histoire suit cinq missions et leurs objectifs, à State+0x2F78 : premier octet = mission, puis un octet par objectif (bit 1 débloqué, bit 2 terminé). `Goal_Unlock` (`0x02077824`), `Goal_Complete` (`0x02077678`), `Goal_IsCompleted` (`0x02077a2c`). Les **drapeaux** de l'histoire sont des bits : `State_GetFlag` (`0x02064644`) et `State_SetFlag` (`0x0206466c`) (0 à 0x57). Les demandes des clients (10 au plus) passent par `Npc_AddQuest` (`0x02079d58`) et `Npc_Complete...Quest`.

### Pour un mod

- **Terminer un objectif** : `Goal_Complete` (`0x02077678`), avec State+0x2F78 et son numéro. C'est définitif dans la sauvegarde : gardez une copie.
- **Récompenses** : elles sont dans les fonctions `Npc_Complete...Quest` (150 pour un sauvetage, 300 pour les aliens).
- **Événements au hasard** : `Npc_StartGoonRaid` (`0x02078cb0`) lance une attaque de bande.
- **Observer l'histoire** : accrochez `State_SetFlag` (`0x0206466c`) et notez le numéro.

## Toutes les fonctions

116 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 116 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `M2C_UNK **CDestroySatDishController_Dtor(M2C_UNK **arg0)` | `0x020364ec` | Destructeur complet du contrôleur de destruction de la parabole : détruit ses paramètres (+0x18) et la base CController, sans libérer la mémoire. | sûr, original |
| `u8 **CDestroySatDishController_DeletingDtor(u8 **arg0)` | `0x0203651c` | Destructeur du contrôleur de destruction de la parabole avec suppression : détruit ses paramètres et la base CController, puis libère la mémoire. | sûr, original |
| `s32 CDestroySatDishController_GetParams(s32 arg0)` | `0x02036554` | Renvoie l'adresse des paramètres du contrôleur de destruction de la parabole, rangés en +0x18. | sûr, original |
| `s32 CDestroySatDishController_OnMessage(u8 *arg0, s32 arg1)` | `0x0203655c` | Message 0x3A : attache au joueur géant l'effet d'étourdissement (objet 0x111, animation 200), attend 60 images puis le retire. | sûr, original |
| `void CDestroySatDishController_Update(Obj *o)` | `0x02036630` | Scène de la potion de croissance : le joueur boit (objet 0x106), grandit jusqu'à 2.0, va à la parabole (+0x28) et la détruit, rapetisse, puis lève le drapeau de State 0x2D. | sûr, original |
| `void CDestroySatDishController_SetParams(s32 arg0, s32 arg1)` | `0x02036b60` | Copie les paramètres communs et garde en +0x28 l'acteur de l'antenne parabolique à détruire (paramètre +0x10). | sûr, original |
| `void *CDestroySatDishController_Ctor(void *arg0, void *arg1)` | `0x02036b8c` | Constructeur du contrôleur 63 (destruction de la parabole) : type 0x3F, étape de la scène +0x2C à 0. | sûr |
| `void *CDestroySatDishControllerParams_Ctor(void *arg0)` | `0x02036bfc` | Prépare les paramètres du contrôleur 63 ; la cible +0x10 est nulle, la potion de croissance y met ensuite la parabole (objet 0x28). | sûr |
| `void NpcTask_AddFurnishRoom(u32 arg0, s32 arg1)` | `0x0205f408` | Crée la mission « la chambre louée a besoin d'un objet » (id 0xA19, objectif 0x850, une heure) pour le client arg0 ; arg1 = objet demandé. En cas d'échec, appel 0xA18 et départ. | sûr |
| `void NpcTask_AddAlienGoons(s16 arg0)` | `0x0205f52c` | Crée la mission de rue « arrêter l'invasion d'aliens » (id 0x90B, objectif 0x84F, une heure) dans la salle arg0, menée par le PNJ 0x20 Burple. | sûr |
| `void NpcTask_AddRobotGoons(s16 arg0)` | `0x0205f62c` | Crée la mission de rue « arrêter l'invasion de robots » (id 0x90B, objectif 0x84E, une heure) dans la salle arg0, menée par le PNJ 0x24 PAL-8000. | sûr |
| `void NpcTask_AddJimmyGoons(s16 arg0)` | `0x0205f72c` | Crée la mission de rue « arrêter Jimmy the Neck et ses amis » (id 0x90B, objectif 0x84D, une heure) dans la salle arg0, PNJ 0x18. | sûr |
| `void NpcTask_AddCrimeSpreeBob(s16 arg0)` | `0x0205f82c` | Crée la mission de rue « arrêter Crime Spree Bob » (id 0x90B, objectif 0x84C, une heure) dans la salle arg0, PNJ 0x1C ; renfort toutes les 10 minutes. | sûr |
| `void GuestEvent_FreezerSavedByOtherLoopy(void)` | `0x0205f92c` | Appel d'un client dérangé (texte 0x900) : un autre client l'a sorti du congélateur ; annule toutes ses missions en cours. | sûr |
| `void GuestEvent_FreezerSavedByOtherSad(void)` | `0x0205f938` | Appel d'un client triste (texte 0x8FF) : un autre client l'a sorti du congélateur ; annule toutes ses missions en cours. | sûr |
| `void GuestEvent_FreezerSavedByOtherFlirty(void)` | `0x0205f944` | Appel d'un client amoureux (texte 0x8FE) : un autre client l'a sorti du congélateur ; annule toutes ses missions en cours. | sûr |
| `void GuestEvent_FreezerSavedByOtherAngry(void)` | `0x0205f950` | Appel d'un client en colère (texte 0x8FD) : un autre client l'a sorti du congélateur ; annule toutes ses missions en cours. | sûr |
| `void GuestEvent_FreezerSavedByOtherHappy(void)` | `0x0205f95c` | Appel d'un client joyeux (texte 0x8FC) : un autre client l'a sorti du congélateur ; annule toutes ses missions en cours. | sûr |
| `void GuestEvent_GuestItemTheftFlirty(void)` | `0x0205fcb0` | Appel d'un client amoureux (texte 0x8ED) : lance la recherche de l'objet volé au client ; ne fait qu'appeler GuestEvent_StartGuestItemTheft. | sûr |
| `void GuestEvent_ItemRequestFlirty(void)` | `0x0205fd70` | Appel d'un client amoureux (texte 0x8EA) : demande un objet à livrer ; ne fait qu'appeler GuestEvent_StartItemRequest. | sûr |
| `void GuestEvent_VerminFlirty(void)` | `0x0205fd7c` | Appel d'un client amoureux (texte 0x8E9) : remplit l'hôtel de vermine ; ne fait qu'appeler GuestEvent_StartVermin. | sûr |
| `void GuestEvent_FreezerRescueFlirty(void)` | `0x0205fda4` | Appel d'un client amoureux (texte 0x8E5) : l'enferme dans le congélateur (salle 10) ; ne fait qu'appeler GuestEvent_StartFreezerRescue. | sûr |
| `void GuestEvent_LostPhoneFlirty(void)` | `0x0205fdb0` | Appel d'un client amoureux (texte 0x8E4) : lance la recherche de son téléphone perdu ; ne fait qu'appeler GuestEvent_StartLostPhone. | sûr |
| `void GuestEvent_GhostFlirty(void)` | `0x0205fde0` | Appel d'un client amoureux (texte 0x8E0) : fait hanter la chambre du client ; ne fait qu'appeler GuestEvent_StartGhost. | sûr |
| `void GuestEvent_AlienInvasionFlirty(void)` | `0x0205fdec` | Appel d'un client amoureux (texte 0x8DF) : lance l'invasion d'aliens en ville ; ne fait qu'appeler GuestEvent_StartAlienInvasion. | sûr |
| `void GuestEvent_GuestItemTheftLoopy(void)` | `0x0205fe2c` | Appel d'un client dérangé (texte 0x8CB) : lance la recherche de l'objet volé au client ; ne fait qu'appeler GuestEvent_StartGuestItemTheft. | sûr |
| `void GuestEvent_ItemRequestLoopy(void)` | `0x0205feec` | Appel d'un client dérangé (texte 0x8C8) : demande un objet à livrer ; ne fait qu'appeler GuestEvent_StartItemRequest. | sûr |
| `void GuestEvent_VerminLoopy(void)` | `0x0205fef8` | Appel d'un client dérangé (texte 0x8C7) : remplit l'hôtel de vermine ; ne fait qu'appeler GuestEvent_StartVermin. | sûr |
| `void GuestEvent_FreezerRescueLoopy(void)` | `0x0205ff20` | Appel d'un client dérangé (texte 0x8C3) : l'enferme dans le congélateur (salle 10) ; ne fait qu'appeler GuestEvent_StartFreezerRescue. | sûr |
| `void GuestEvent_LostPhoneLoopy(void)` | `0x0205ff2c` | Appel d'un client dérangé (texte 0x8C2) : lance la recherche de son téléphone perdu ; ne fait qu'appeler GuestEvent_StartLostPhone. | sûr |
| `void GuestEvent_GhostLoopy(void)` | `0x0205ff5c` | Appel d'un client dérangé (texte 0x8BE) : fait hanter la chambre du client ; ne fait qu'appeler GuestEvent_StartGhost. | sûr |
| `void GuestEvent_AlienInvasionLoopy(void)` | `0x0205ff68` | Appel d'un client dérangé (texte 0x8BD) : lance l'invasion d'aliens en ville ; ne fait qu'appeler GuestEvent_StartAlienInvasion. | sûr |
| `void GuestEvent_GuestItemTheftAngry(void)` | `0x0205ffa8` | Appel d'un client en colère (texte 0x8AD) : lance la recherche de l'objet volé au client ; ne fait qu'appeler GuestEvent_StartGuestItemTheft. | sûr |
| `void GuestEvent_ItemRequestAngry(void)` | `0x02060068` | Appel d'un client en colère (texte 0x8AA) : demande un objet à livrer ; ne fait qu'appeler GuestEvent_StartItemRequest. | sûr |
| `void GuestEvent_VerminAngry(void)` | `0x02060074` | Appel d'un client en colère (texte 0x8A9) : remplit l'hôtel de vermine ; ne fait qu'appeler GuestEvent_StartVermin. | sûr |
| `void GuestEvent_FreezerRescueAngry(void)` | `0x0206009c` | Appel d'un client en colère (texte 0x8A5) : l'enferme dans le congélateur (salle 10) ; ne fait qu'appeler GuestEvent_StartFreezerRescue. | sûr |
| `void GuestEvent_LostPhoneAngry(void)` | `0x020600a8` | Appel d'un client en colère (texte 0x8A4) : lance la recherche de son téléphone perdu ; ne fait qu'appeler GuestEvent_StartLostPhone. | sûr |
| `void GuestEvent_GhostAngry(void)` | `0x020600d8` | Appel d'un client en colère (texte 0x8A0) : fait hanter la chambre du client ; ne fait qu'appeler GuestEvent_StartGhost. | sûr |
| `void GuestEvent_AlienInvasionAngry(void)` | `0x020600e4` | Appel d'un client en colère (texte 0x89F) : lance l'invasion d'aliens en ville ; ne fait qu'appeler GuestEvent_StartAlienInvasion. | sûr |
| `void GuestEvent_GuestItemTheftSad(void)` | `0x02060124` | Appel d'un client triste (texte 0x88F) : lance la recherche de l'objet volé au client ; ne fait qu'appeler GuestEvent_StartGuestItemTheft. | sûr |
| `void GuestEvent_ItemRequestSad(void)` | `0x020601e4` | Appel d'un client triste (texte 0x88C) : demande un objet à livrer ; ne fait qu'appeler GuestEvent_StartItemRequest. | sûr |
| `void GuestEvent_VerminSad(void)` | `0x020601f0` | Appel d'un client triste (texte 0x88B) : remplit l'hôtel de vermine ; ne fait qu'appeler GuestEvent_StartVermin. | sûr |
| `void GuestEvent_FreezerRescueSad(void)` | `0x02060218` | Appel d'un client triste (texte 0x887) : l'enferme dans le congélateur (salle 10) ; ne fait qu'appeler GuestEvent_StartFreezerRescue. | sûr |
| `void GuestEvent_LostPhoneSad(void)` | `0x02060224` | Appel d'un client triste (texte 0x886) : lance la recherche de son téléphone perdu ; ne fait qu'appeler GuestEvent_StartLostPhone. | sûr |
| `void GuestEvent_GhostSad(void)` | `0x02060254` | Appel d'un client triste (texte 0x882) : fait hanter la chambre du client ; ne fait qu'appeler GuestEvent_StartGhost. | sûr |
| `void GuestEvent_AlienInvasionSad(void)` | `0x02060260` | Appel d'un client triste (texte 0x881) : lance l'invasion d'aliens en ville ; ne fait qu'appeler GuestEvent_StartAlienInvasion. | sûr |
| `void GuestEvent_StartRoomItemTheft(u32 arg0, s32 arg1)` | `0x020602a0` | Événement « on a volé un objet de ma chambre » (toutes humeurs) : mission 0x871 d'une heure (objectif 0x84B) pour le client arg0, objet arg1 à retrouver et replacer. | sûr |
| `void GuestEvent_StartGuestItemTheft(u32 arg0, s32 arg1)` | `0x02060410` | Événement « on m'a volé l'objet que j'avais apporté » : mission 0x870 d'une heure (objectif 0x84A) pour le client arg0, objet arg1 à retrouver au désert (salle 9) ou en ville (5). | sûr |
| `void GuestEvent_StartItemRequest(u32 arg0, u32 arg1)` | `0x02060d4c` | Événement « apportez-moi un objet » : mission 0x86D d'une heure (objectif 0x849) dans la chambre du client arg0 ; arg1 = objet demandé, appel 0x922 en cas d'échec. | sûr |
| `void GuestEvent_StartVermin(s32 arg0)` | `0x02060ea0` | Événement « l'hôtel est plein de vermine » : ajoute 5 tas dans les salles 13, 2, 27, 17 et 3, et crée la mission 0x86C d'une heure (objectif 0x847, 25 à nettoyer). | sûr |
| `void GuestEvent_FreezerRescueHappy(void)` | `0x0206145c` | Appel d'un client joyeux (texte 0x868) : l'enferme dans le congélateur (salle 10) ; ne fait qu'appeler GuestEvent_StartFreezerRescue. | sûr |
| `void GuestEvent_StartLostPhone(u32 arg0)` | `0x02061468` | Événement « j'ai perdu mon téléphone » : mission 0x867 d'une heure (objectif 0x848) pour le client arg0, téléphone en ville (salle 5) ou au désert (9). | sûr |
| `void GuestEvent_StartGhost(s16 arg0)` | `0x02061834` | Événement « l'hôtel est hanté » : mission 0x863 de 24 heures (objectif 0x846) dans la chambre du client arg0, message 0x920 à la fin. | sûr |
| `void GuestEvent_StartAlienInvasion(u32 arg0)` | `0x02061978` | Événement « des aliens en ville » : mission 0x862 d'une heure (objectif 0x83F) contre 4 aliens dans la salle 5 (Town Square), message 0x923 en cas d'échec. | sûr |
| `void NpcTask_AddAlienVisitors(s16 a0)` | `0x02061aac` | Crée une mission d'une heure avec 4 aliens dans la salle arg0 (id 0x851, PNJ 0x20 Burple, renfort prévu après 5 heures), sans objectif affiché ; lancée dans neuf salles après la vidéo Movies/Alien. | probable |
| `void NpcTask_CancelForNpc(s32 arg0)` | `0x02061be0` | Désactive toutes les missions actives du PNJ arg0 parmi les 10 de State+0x2BE8 (0x4C octets, PNJ en +0x30, actif en +0x35). | sûr |
| `void GuestEvent_StartFreezerRescue(s32 arg0)` | `0x02061df8` | Événement « je suis enfermé dans le congélateur » : mission 0x868 d'une heure (objectif 0x843), place le client arg0 dans la salle 10, message 0x91B en cas d'échec. | sûr |
| `void GuestEvent_LostInDesertRescueLoopy(s32 arg0)` | `0x020623dc` | Appel d'un client dérangé (texte 0x8B8) : il est perdu au désert ; mission 0x8B8 d'une heure (objectif 0x845), place le client à la salle 9, message 0x91F en cas d'échec. | sûr |
| `void GuestEvent_AlienAbductionLoopy(s32 arg0)` | `0x02062624` | Appel d'un client dérangé (texte 0x8B5) : des aliens l'ont enlevé ; mission 0x8B5 d'une heure (objectif 0x841) au désert (salle 9) contre 4 aliens, message 0x91C en cas d'échec. | sûr |
| `void GuestEvent_JailedAngry(s16 arg0)` | `0x0206279c` | Appel d'un client en colère (texte 0x89C) : il est en prison ; mission 0x89C d'une heure (objectif 0x844), place le client à la prison (salle 14), message 0x91E en cas d'échec. | sûr |
| `void GuestEvent_KidnappedSad(u32 arg0)` | `0x02062d78` | Appel d'un client triste (texte 0x87C) : Jimmy the Neck l'a enlevé ; mission 0x87C d'une heure (objectif 0x842) à la Reactor Room (salle 11), message 0x91D en cas d'échec. | sûr |
| `void GuestEvent_AlienAbductionSad(u32 arg0)` | `0x02062fa4` | Appel d'un client triste (texte 0x877) : des aliens l'enlèvent ; mission 0x877 d'une heure (objectif 0x841) au désert (salle 9) contre 4 aliens, message 0x91C en cas d'échec. | sûr |
| `void GuestEvent_HungryHappy(u32 arg0)` | `0x02063370` | Appel d'un client joyeux (texte 0x85A) : il a faim ; crée la mission 0x85A de 15 minutes (objectif 0x840) dans sa chambre, message 0x91A en cas d'échec. | sûr |
| `void GuestEvent_DesertTreasureHappy(u32 arg0)` | `0x020634b8` | Appel d'un client joyeux (texte 0x859) : un trésor est enterré au désert ; crée la mission 0x859 de 6 heures (objectif 0x83E), message 0x919 si le temps passe. | sûr |
| `s32 State_GetFlag(s32 arg0, s32 arg1)` | `0x02064644` | Renvoie 1 si le drapeau d'histoire arg1 (0 à 0x57) est mis dans les bits de State+0x4814, sinon 0 ; arg0 = State. | sûr |
| `void State_SetFlag(s32 arg0, s32 arg1, s32 arg2)` | `0x0206466c` | Met (arg2 non nul) ou efface le drapeau d'histoire arg1 dans les bits de State+0x4814 ; arg0 = State. Sauvegardé sur 11 octets. | sûr |
| `s32 Goal_GetPenthouseOccupantNpc(u8 *arg0)` | `0x02077614` | Donne le PNJ lié à la mission *arg0 : 0 et autres = 5 (Bigfoot), 1 = 6 (Frankie Fusilli), 2 = 4 (Ava Cadavra), 3 et 4 = 14 (Optimum Alfred) ; sert au message d'occupation du penthouse. | probable |
| `s32 Goal_GetTextId(s32 arg0, s32 arg1)` | `0x02077668` | Renvoie l'id du texte de l'objectif arg1 : 0x65B + arg1 (0x65B = « Check out the HOTEL... »). | sûr |
| `void Goal_Complete(u8 *arg0, s32 arg1, s8 arg2)` | `0x02077678` | Termine l'objectif arg1 (bit 2) et affiche le texte 0x991 ; si toute la mission est finie, texte 0x992 et passage à la mission suivante. arg2 = script lancé à la fermeture. | sûr |
| `void Goal_Unlock(u8 *arg0, s32 arg1, s32 arg2)` | `0x02077824` | Débloque l'objectif arg1 (bit 1), joue le son 0x15A et affiche le texte 0x990 ; arg2 = script lancé à la fermeture. Sans effet à la mission 4. | sûr |
| `s32 Goal_IsNextReady(u8 *arg0)` | `0x020778ac` | Renvoie 1 si le délai avant l'objectif suivant est écoulé : compare le temps passé depuis +0x28 au délai en secondes de la table gMissionDelays (0x0211fb70). | probable |
| `s32 Goal_IsMissionComplete(u8 *arg0)` | `0x02077978` | Renvoie 1 si tous les objectifs de la mission courante sont débloqués et terminés, d'après la table gMissions (0x0211fb68) (0x114 octets par mission : nombre, premier objectif). | sûr |
| `s32 Goal_IsCompleted(s32 arg0, s32 arg1)` | `0x02077a2c` | Renvoie 1 si l'objectif arg1 est terminé (bit 2 de l'octet arg0+1+arg1, arg0 = State+0x2F78). | sûr |
| `s32 Goal_IsUnlocked(s32 arg0, s32 arg1)` | `0x02077a48` | Renvoie 1 si l'objectif arg1 est débloqué (bit 1 de l'octet arg0+1+arg1, arg0 = State+0x2F78). | sûr |
| `void Goal_Reset(void *arg0)` | `0x02077a64` | Remet les missions à zéro pour une nouvelle partie : mission 0, 0x22 objectifs effacés et compteurs +0x23 et +0x24 nuls. | sûr |
| `void Goal_Ctor(void *arg0)` | `0x02077a94` | Constructeur de l'état des missions : mission 0, compteur +0x23 nul et date du dernier objectif (+0x28) à la valeur vide 0x80000000. | sûr |
| `void Npc_AddQuest(u8 *arg0, u8 *arg1)` | `0x02079d58` | Copie la demande arg1 (0x4C octets) dans la première des dix places libres en arg0+0xA0C, l'active, la numérote (+0x40) et marque la liste modifiée (+0xD08). | sûr |
| `void Npc_CompleteAlienQuest(u8 *arg0)` | `0x0207c134` | Termine les demandes de type 3 (aliens) de la salle courante quand il n'en reste plus : libère le PNJ, texte 0x965 ou 0x966, gain de 300. | sûr |
| `void Npc_CompleteRescueQuest(O *o)` | `0x0207c370` | Termine un sauvetage (type 2) dans la salle courante : PNJ perdu dans le désert (0x8B8) ou enfermé au congélateur (0x868) ; gain de 150, amitié +5, remerciement. | sûr |
| `void Npc_CompleteJailQuest(O *o)` | `0x0207c7d4` | Termine la demande de prison (type 4) dans la salle courante : le PNJ remercie, sort par la porte, texte 0x968, amitié +5 et humeur 5. | sûr |
| `void Npc_CountGoonDefeated(u8 *arg0, s32 arg1)` | `0x0207cc64` | Retire un ennemi à l'attaque (type 7) de la bande arg1 dans la salle courante ; au dernier, gain de 450 et texte 0x965 (aliens, arg1 = 0x20) ou 0x971. | sûr |
| `void Npc_CountKidnapperDefeated(u8 *arg0)` | `0x0207cdf0` | Retire un ravisseur à la demande de type 4 de la salle ; au dernier, libère l'ami (texte 0x967), amitié +5 et remerciement 0x932. | sûr |
| `void Npc_CountAlienDefeated(s32 arg0)` | `0x0207d100` | Retire un alien aux demandes de type 3 de la salle courante ; à zéro, appelle la fin de la demande. | sûr |
| `void Npc_CheckStolenItemFound(u8 *arg0, s32 arg1)` | `0x0207d194` | Quand l'objet arg1 entre dans les poches, termine la demande d'objet volé (0x871) correspondante : texte 0x970 et gain de 50. | sûr |
| `s32 Npc_DeliverQuestItem(O *o, s32 who, s32 x)` | `0x0207d2cc` | Donne l'objet arg2 au PNJ arg1 pour ses demandes : nourriture 0x132 à 0x148 (type 1), téléphone 0xFD (5) ou objet précis (6) ; gain de 50, amitié +5. Renvoie 1 si accepté. | sûr |
| `void Npc_UpdateQuestTimers(O *o)` | `0x0207d998` | Fait expirer les demandes dont le délai +0 est passé : message d'échec 0x964 à 0x972, une chance sur deux d'amitié -2 et de colère ; une attaque 0x90B non traitée grossit toutes les 10 minutes (maximum 4). | sûr |
| `void Npc_SpawnQuestActors(O *o, s32 id)` | `0x02080674` | Crée dans la salle arg1 les acteurs des dix demandes : victimes et ravisseurs, aliens, fantôme, herbes folles (0x105), bandes ennemies, téléphone perdu (0xFD) ou objet volé. | sûr |
| `void *Npc_FindQuest(u8 *arg0, u32 arg1, s32 arg2)` | `0x02081f00` | Cherche une demande active d'id de texte arg1 et de PNJ arg2 (-1 = tous) ; renvoie sa fiche de 0x4C octets ou 0. | sûr |
| `s32 Npc_HasQuest(Func02081f88Obj *arg0, s32 arg1, s32 arg2)` | `0x02081f88` | Renvoie 1 si une demande d'id de texte arg1 est active pour le PNJ arg2 (-1 = n'importe lequel). | sûr |
| `void Npc_CountVerminCaught(W *w, s32 id, u32 sub)` | `0x02082008` | Diminue le compteur de la demande arg1 du PNJ arg2 (-1 = tous) ; à zéro, gain de 150 et texte 0x96B (vermine chassée). | sûr |
| `void Npc_CompleteQuestById(s32 arg0, s32 arg1, s32 arg2)` | `0x02082158` | Termine la première demande active d'id arg1 et affiche le texte de réussite arg2 (-1 = aucun). | sûr |
| `void Player_CountDustCleaned(void *arg0)` | `0x02083cb4` | Pendant la première mission, compte les tas de poussière aspirés (+0x39) et active le drapeau de jeu 5 au cinquième. | sûr |
| `void World_MarkMissionRodTaken(Mgr *m, Obj *o)` | `0x02087cdc` | Active le drapeau de la barre nucléaire située à la position de l'objet arg1, pour qu'elle ne réapparaisse plus. | sûr |
| `M2C_UNK **CInteractableCowthulu_Dtor(M2C_UNK **arg0)` | `0x02090718` | Destructeur complet de l'interaction pour la « Prime Heifer » (CInteractableCowthulu) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableCowthulu_DeletingDtor(M2C_UNK **arg0)` | `0x0209073c` | Destructeur de l'interaction pour la « Prime Heifer » (CInteractableCowthulu) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableCowthulu_DoAction(void *arg0)` | `0x02090768` | Marque la « Prime Heifer » : bloque les commandes du joueur et envoie le message 0xA à l'objet. | sûr, original |
| `void *CInteractableCowthulu_Ctor(void *arg0, s32 arg1)` | `0x020907f4` | Crée l'interaction de la « Prime Heifer » (objet 0x21) ; action marquer (0x1F) seulement si l'objectif 0x1A est débloqué et le fer (0x26) en poche. | sûr, original |
| `M2C_UNK **CInteractableGoon_Dtor(M2C_UNK **arg0)` | `0x02093290` | Destructeur complet de l'interaction pour un malfrat (CInteractableGoon) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableGoon_DeletingDtor(M2C_UNK **arg0)` | `0x020932b4` | Destructeur de l'interaction pour un malfrat (CInteractableGoon) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableGoon_DoAction(Handler *h, s32 idx)` | `0x020932e0` | Action 0x4F « Payoff » : paie 1500 $ au malfrat, règle la demande d'enlèvement 0x87C, puis le malfrat quitte la pièce vers une sortie au hasard. | sûr, original |
| `void CInteractableGoon_GetActionText(s32 arg0, s32 arg1)` | `0x02093588` | Renvoie le texte de l'action du malfrat, avec 1500 comme montant pour « Payoff » (0x4F). | sûr, original |
| `void *CInteractableGoon_Ctor(void *arg0, void *arg1)` | `0x020935c8` | Crée l'interaction du malfrat : « Payoff » (0x4F) seulement avec une demande 0x87C active, dans la salle du réacteur (0xB), et avec au moins 1500 $. | sûr, original |
| `void CPocketableGrowthPotion_Dtor(M2C_UNK **arg0)` | `0x02093768` | Destructeur complet de la potion de croissance (CPocketableGrowthPotion) : remet la table virtuelle IPocketable, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CPocketableGrowthPotion_DeletingDtor(M2C_UNK **arg0)` | `0x02093784` | Destructeur de la potion de croissance (CPocketableGrowthPotion), avec libération de sa mémoire. | sûr, original |
| `void CPocketableGrowthPotion_UseFromPocket(void)` | `0x020937b4` | Utilise la potion de croissance : la retire des poches, bloque les commandes et lance sur le joueur le contrôleur 0x3F, qui détruit l'antenne parabolique (objet 0x28). | sûr, original |
| `s32 CPocketableGrowthPotion_CanUseFromPocket(void)` | `0x020938a0` | La potion de croissance n'est utilisable que dans la pièce 0x13, la terrasse « Sun Deck ». | sûr, original |
| `void *CPocketableGrowthPotion_Ctor(void *arg0)` | `0x020938c0` | Crée la potion de croissance (objet 0x51) comme objet de poche utilisable. | sûr, original |
| `M2C_UNK **CInteractablePileOfMoney_Dtor(M2C_UNK **arg0)` | `0x02096308` | Destructeur complet de l'interaction pour la palette d'argent (CInteractablePileOfMoney) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractablePileOfMoney_DeletingDtor(M2C_UNK **arg0)` | `0x0209632c` | Destructeur de l'interaction pour la palette d'argent (CInteractablePileOfMoney) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractablePileOfMoney_DoAction(u8 *arg0)` | `0x02096358` | Prend 100 $ sur la palette du coffre avec une animation ; 10 % de risque, plus un risque accru si le dernier vol date de moins de 24 h, de mettre le drapeau 0x55 (probablement l'alarme). | sûr, original |
| `void CInteractablePileOfMoney_GetActionText(M2C_UNK arg0, M2C_UNK arg1)` | `0x020965ac` | Renvoie « Take $100 » : place 100 dans le texte de l'action de base. | sûr, original |
| `void CInteractablePileOfMoney_Ctor(void *arg0, s32 arg1)` | `0x020965dc` | Crée la palette d'argent (objet 0x2F) avec l'action « Take $@1 » (0x17). | sûr, original |
| `M2C_UNK **CInteractablePyramid_Dtor(M2C_UNK **arg0)` | `0x02096960` | Destructeur complet de l'interaction pour la pyramide (CInteractablePyramid) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractablePyramid_DeletingDtor(M2C_UNK **arg0)` | `0x02096984` | Destructeur de l'interaction pour la pyramide (CInteractablePyramid) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractablePyramid_DoAction(void *arg0)` | `0x020969b0` | Examine la pyramide : met le drapeau 0x21 de State, ajoute un élément sur la carte du désert (State +0x31C8) et retire l'action. | sûr, original |
| `void *CInteractablePyramid_Ctor(void *arg0, s32 arg1)` | `0x02096a00` | Crée la pyramide (objet 0x25) avec « Examine » (0x1C) tant que le drapeau 0x21 n'est pas mis. | sûr, original |
