# Conversations

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

`Npc_StartConversation` (`0x02082b4c`) ouvre la conversation attribuée à un personnage ; le menu `CTextConversationMenu` affiche les lignes une par une (`CTextConversationMenu_ShowNextLine` (`0x02149cd0`)). La table `0x0211f16c` donne, pour chaque conversation, sa liste de lignes : u16 texte, u8 personnage qui parle.

### Pour un mod

- **Changer qui dit quoi** : modifiez les textes (voir [Textes](text.md)).
- **Donner une conversation à un personnage** : `Npc_SetConversation` (`0x02082cf0`) ; 0xD8 = aucune.
- **Passer plus vite** : `CTextConversationMenu_Update` (`0x0214a1d8`) attend le stylet entre deux lignes.

## Toutes les fonctions

26 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [ov015](#ov015).

### main

Module principal, toujours chargé, 18 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `s32 CGuisseppiController_StartConversation(u8 *arg0, u8 *arg1)` | `0x0201ee38` | Ouvre la conversation du PNJ avec le personnage arg1, les immobilise face à face et bloque les commandes du joueur (message 0x13). | sûr |
| `s32 CNPCConverseController_GetParams(s32 arg0)` | `0x02027900` | Renvoie l’adresse des paramètres (+0x18) du contrôleur de bavardage entre deux PNJ (type 0x17). | sûr, original |
| `s32 CNPCConverseController_OnMessage(void *arg0, s32 arg1)` | `0x02027908` | Le message 4 termine le bavardage et retire la bulle affichée au-dessus du PNJ (+0x214). | sûr, original |
| `void CNPCConverseController_Update(u8 *arg0)` | `0x02027964` | Tourne le PNJ vers son interlocuteur, affiche une bulle, joue une voix une fois sur deux et l’une des quatre suites d’animations de parole. | sûr, original |
| `void CNPCConverseController_SetParams(s32 arg0, s32 arg1)` | `0x02027c70` | Règle le contrôleur de bavardage entre deux PNJ (type 0x17) : copie l’acteur interlocuteur (+0x10) dans le contrôleur (+0x28). | sûr, original |
| `void *CNPCConverseController_Ctor(void *arg0, void *arg1)` | `0x02027c9c` | Constructeur du contrôleur de bavardage entre deux PNJ (type 0x17) : aucun interlocuteur par défaut. | sûr, original |
| `void *CNPCConverseController_DeletingDtor(void *arg0)` | `0x02027d04` | Destructeur avec suppression : retire la bulle encore affichée (+0x214), puis libère la mémoire du contrôleur. | sûr, original |
| `void *CNPCConverseController_Dtor(void *arg0)` | `0x02027d60` | Destructeur : retire la bulle encore affichée au-dessus du PNJ (+0x214) puis détruit le contrôleur de base. | sûr, original |
| `void *CNPCConverseControllerParams_Ctor(void *arg0)` | `0x02027db4` | Constructeur des paramètres de CNPCConverseController : interlocuteur nul (+0x10). | sûr |
| `s32 State_CanStartConversation(u8 *arg0)` | `0x0206422c` | Renvoie 1 si une conversation peut s'ouvrir : manette (menu 12) affichée, aucun message, fondu ni menu en attente, et joueur sous contrôle normal (contrôleur 7). | sûr |
| `void *Npc_GetSocialVoice(u8 *arg0, s32 x, s32 y)` | `0x020826f0` | Renvoie la voix {son, délai} du PNJ arg0 pour l'action sociale arg1 et le moment arg2, table gNpcSocialVoices (0x02121948) ; tous parlent comme Pepper Pete le 19 septembre. | sûr |
| `u32 Npc_StartConversation(s32 arg0, s32 arg1)` | `0x02082b4c` | Ouvre la conversation attribuée au PNJ arg1 (menu 14), puis l'efface sauf si elle est marquée répétable (bit 6 de l'octet +3). | sûr |
| `void Npc_ClearConversation(M2C_UNK arg0, M2C_UNK arg1)` | `0x02082cc0` | Retire la conversation attribuée au PNJ arg1, en lui donnant l'id vide 0xD8. | sûr |
| `void Npc_SetConversation(E4 *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4, u8 arg5, u8 arg6)` | `0x02082cf0` | Attribue au PNJ arg1 la conversation arg2 (0xD8 = effacer) parmi 30 places de 4 octets ; arg3 = second id (0x58 = aucun), arg4 = option, arg5 = répétable, arg6 = bit 7. | sûr |
| `s32 Npc_IsConversationRepeatable(E4 *arg0, s32 arg1)` | `0x02082e68` | Renvoie le bit 6 de la conversation du PNJ arg1 : elle reste disponible après avoir été jouée ; 0 si aucune. | probable |
| `u8 Npc_GetConversation(E4 *arg0, s32 arg1)` | `0x02082ea0` | Renvoie l'id de la conversation attribuée au PNJ arg1, ou 0xD8 s'il n'en a pas. | sûr |
| `void Npc_ClearAllConversations(u8 *arg0)` | `0x02082ed8` | Vide les 30 conversations (PNJ 0x3F, id 0xD8), les 3 demandes et les 2 cadeaux attendus. | sûr |
| `s32 Npc_ConversationTableCtor(s32 arg0)` | `0x02082f5c` | Constructeur de la table des conversations de PNJ (State+0x2FA4) : la vide et la renvoie. | sûr |

### ov015

Ov015, 8 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CTextConversationMenu_Dtor(M2C_UNK **arg0)` | `0x02149b40` | Destructeur complet du menu de conversation : remet seulement les tables virtuelles, sans libérer la mémoire. | sûr, original |
| `u8 *CTextConversationMenu_DeletingDtor(u8 *obj)` | `0x02149b5c` | Destructeur du menu de conversation avec suppression : remet la table virtuelle de base puis libère la mémoire. | sûr, original |
| `void CTextConversationMenu_TakeMetalBars(u8 *arg0)` | `0x02149b8c` | Conversation 0x43 seulement : avec 3 barres de métal en poche (objets 0x12D cuivre, 0x12E argent, 0x12F or), les prend et passe à la 0x45, sinon à la 0x44. | sûr |
| `s32 CTextConversationMenu_ShowNextLine(u8 *arg0)` | `0x02149cd0` | Affiche la réplique suivante (+0x36) avec nom et portrait de celui qui parle ; à la fin, lance groupe et script, active le drapeau +0x38 et renvoie 1. | sûr |
| `void CTextConversationMenu_Stop(u8 *arg0)` | `0x0214a174` | Ferme la conversation : détruit le bouton +0x2C et le portrait +0x30 s'ils existent, puis réinitialise les décors. | sûr, original |
| `void CTextConversationMenu_Update(u8 *arg0)` | `0x0214a1d8` | Passe à la réplique suivante avec la touche A ou le bouton ; à la fin, rend les commandes, libère le personnage et revient au menu 0xC. | sûr, original |
| `void CTextConversationMenu_Start(u8 *arg0)` | `0x0214a3c4` | Ouvre la conversation, en face à face ou au téléphone (+0x3F) : décor, portrait, bouton suivant, puis première réplique. | sûr, original |
| `Self *CTextConversationMenu_Ctor(Self *self, Actor *actor, s32 a, s32 b)` | `0x0214a694` | Constructeur du menu 14 : arg1 = acteur bloqué, arg2 = numéro de conversation, groupe et script, arg3 = drapeau final, personnage et options (bit 0 = téléphone). | sûr, original |
