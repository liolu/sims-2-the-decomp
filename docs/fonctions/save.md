# Sauvegarde

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

`State_Save` (`0x020646a4`) écrit toute la partie dans un tampon de 0xAA0 octets, morceau par morceau (`..._WriteSave`), et `State_Load` (`0x020648b0`) la relit (`..._ReadSave`). La mémoire de la cartouche est découpée en pages par `Card_...` : partie, tableaux, musiques, sons, chacune avec une somme de contrôle.

### Pour un mod

- **Modifier la partie au chargement** : accrochez `State_Load` (`0x020648b0`), appelez `original`, puis changez les champs de State.
- **Partie neuve** : `State_Reset` (`0x02064f18`) fixe l'argent de départ (2000), les salles déjà construites et les drapeaux.
- N'écrivez pas vous-même dans la mémoire de la cartouche : les sommes de contrôle seraient fausses, et `Card_CleanCorruptPages` (`0x0204e048`) **efface les pages abîmées** au démarrage. Travaillez sur une copie de votre sauvegarde.

## Toutes les fonctions

80 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [ov008](#ov008).

### main

Module principal, toujours chargé, 58 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `u8 Card_IsLastAccessOk(void)` | `0x0203b3e0` | Renvoie 1 si le dernier accès asynchrone à la mémoire de sauvegarde a réussi (octet gCardAccess (0x02139414)+0xC). | sûr |
| `void Card_OnWriteProbeDone(void)` | `0x0203b3f0` | Rappel après la lecture d'essai d'un octet : si elle a réussi, lance l'écriture vérifiée demandée, sinon appelle le rappel de fin. | sûr |
| `void Card_OnAccessDone(void)` | `0x0203b50c` | Rappel de fin d'accès à la sauvegarde : note le succès, déverrouille la carte puis appelle la fonction utilisateur enregistrée. | sûr |
| `void Card_WriteAsync(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x0203b594` | Écrit en asynchrone arg1 octets de arg2 à l'adresse de sauvegarde arg0, puis appelle arg3(arg4) ; teste d'abord la carte. | sûr |
| `void Card_ReadAsync(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x0203b628` | Lit en asynchrone arg1 octets de la sauvegarde à l'adresse arg0 vers arg2, puis appelle arg3(arg4). | sûr |
| `u8 Card_Write(s32 arg0, s32 arg1, s32 arg2)` | `0x0203b6b0` | Écrit de façon bloquante arg1 octets de arg2 à l'adresse de sauvegarde arg0, son suspendu ; renvoie 0 en cas d'échec. | sûr |
| `u8 Card_Read(s32 arg0, s32 arg1, s32 arg2)` | `0x0203b7b8` | Lit de façon bloquante arg1 octets de la sauvegarde à l'adresse arg0 vers arg2, son suspendu ; renvoie 0 en cas d'échec. | sûr |
| `s32 Card_InitBackup(void)` | `0x0203b8b4` | Initialise la carte, déclare une mémoire de sauvegarde de type 0x1202 (flash 2 Mbit) et renvoie 1 si une lecture d'essai réussit. | sûr |
| `void Save_WriteBytes(void *src, u32 size)` | `0x0204d298` | Ajoute arg1 octets de arg0 dans le tampon de sauvegarde, au curseur courant (gLoadSave (0x0213d7b0)+0xA8). | sûr |
| `void Save_ClearBuffer(void)` | `0x0204d314` | Efface le tampon de sauvegarde et remet son curseur au début avant une écriture. | sûr |
| `void Save_ReadBytes(void *arg0, s32 arg1)` | `0x0204d3a8` | Copie dans arg0 les arg1 octets suivants du tampon de sauvegarde et avance le curseur. | sûr |
| `void Save_RewindBuffer(void)` | `0x0204d3fc` | Remet au début le curseur et la position en bits du tampon de sauvegarde, avant une lecture. | sûr |
| `void Save_Init(void)` | `0x0204d44c` | Alloue le tampon de sauvegarde, lit les en-têtes des trois parties (0x30 octets) et retient la plus récente. | sûr |
| `void Card_CopyPageStep(s32 arg0)` | `0x0204d550` | Copie une page de sauvegarde vers une page libre par blocs de 0x400 octets, en alternant lecture et écriture asynchrones. | sûr |
| `void Card_CopyNextPage(s32 arg0)` | `0x0204d7d4` | Passe à la page suivante d'une copie d'emplacement et termine en appelant le rappel quand toutes les pages sont copiées. | sûr |
| `void Card_OnFirstBlockWritten(s32 arg0)` | `0x0204da58` | Rappel après l'écriture du début d'une page : écrit le reste (gCardWriteTail (0x0213d87c)) s'il y en a, sinon appelle le rappel final. | sûr |
| `u16 Card_ComputeChecksum(u8 *arg0, s32 arg1)` | `0x0204dae8` | Calcule la somme de contrôle 16 bits de arg1 octets de la sauvegarde à l'adresse arg0. | sûr |
| `void Card_RefreshPageTable(u8 *arg0, s32 idx)` | `0x0204db94` | Pour le type de page arg1, retrouve la dernière page valide de chaque emplacement, la page libre suivante et le plus grand numéro de série. | sûr |
| `void Card_ReadPageHeaders(u32 unused, s32 idx)` | `0x0204ddcc` | Lit et vérifie l'en-tête de 0x14 octets de chaque page du type arg1 (magie, version, série, sommes). | sûr |
| `s32 Card_IsPageDataUnchanged(s32 arg0, s32 type, s32 row, s32 col, u16 *data)` | `0x0204df34` | Renvoie 1 si la somme des données arg4 est celle de la page type arg1, emplacement arg2, partie arg3. | sûr |
| `void Card_CopySlotAsync(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x0204dfcc` | Copie toutes les pages de type arg1 de l'emplacement arg2 vers arg3, puis appelle arg4 ; une source absente est marquée supprimée. | probable |
| `void Card_CleanCorruptPages(s32 arg0)` | `0x0204e048` | Au démarrage, vérifie les données des quatre types de pages et efface l'en-tête des pages dont la somme est fausse. | sûr |
| `s32 Card_GetPageSize(s32 a0, s32 idx, s32 flag)` | `0x0204e1fc` | Renvoie la taille d'une page du type arg1 ; arg2 non nul retire les 0x14 octets d'en-tête. | sûr |
| `s32 Card_HasPage(s32 unused, s32 arg1, s32 arg2, s32 arg3)` | `0x0204e230` | Renvoie 1 si la page type arg1, emplacement arg2, partie arg3 existe et n'est pas marquée supprimée. | sûr |
| `void Card_DeletePage(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x0204e278` | Supprime la page type arg1, emplacement arg2, partie arg3 en écrivant un en-tête marqué supprimé ; arg4 = rappel asynchrone. | sûr |
| `void Card_WritePage(s32 arg0, s32 arg1, u8 arg2, u8 arg3, u16 *arg4, s32 arg5)` | `0x0204e3dc` | Écrit les données arg4 dans une page libre du type arg1 (0 « dat », 1 « ptg », 2 « mus », 3 « snd »), emplacement arg2, partie arg3, rappel arg5. | sûr |
| `void Card_ReadPagePart(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)` | `0x0204e5ec` | Lit arg5 octets à la position arg6 de la page (type arg1, emplacement arg2, partie arg3) vers arg4 ; arg7 = rappel asynchrone. | sûr |
| `void Card_ReadPage(s32 arg0, s32 type, s32 row, s32 col, s32 arg4, s32 async)` | `0x0204e688` | Lit toutes les données de la page (type arg1, emplacement arg2, partie arg3) vers arg4 ; arg5 = rappel asynchrone. | sûr |
| `void *Card_InitPages(void *arg0)` | `0x0204e728` | Construit la gestion des pages de sauvegarde (gCardPages (0x0213d868)) : alloue les tables des quatre types et lit tous les en-têtes. | sûr |
| `void State_Save(u8 *arg0)` | `0x020646a4` | Écrit toute la partie dans le tampon de sauvegarde : salle (+0x50) et position (+0x44), en-tête de 0x30 octets, puis chaque bloc de State, terminé par 0x075BCD15. | sûr |
| `void State_Load(Game *g)` | `0x020648b0` | Relit toute la partie depuis le tampon de sauvegarde, règle les volumes, rouvre la salle State+0x50 et rattrape le temps écoulé depuis la dernière sauvegarde. | sûr |
| `void State_WriteSaveHeader(u8 *o, Rec *r)` | `0x02064d0c` | Remplit et écrit l'en-tête arg1 (0x30 octets) : volumes, bits de concept art +0xC, date de création +0x10, dernière date +0x14, argent +0x18, nom +0x1C, salle +0x2C. | sûr |
| `void State_Reset(Game *g)` | `0x02064f18` | Remet State à zéro pour une nouvelle partie : 2000 simoleons, 14 salles construites, 15 salles ouvertes à la construction, drapeaux effacés, horloge lue, ni saleté ni feu. | sûr |
| `void State_StartUp(s32 arg0)` | `0x02065538` | Au démarrage du jeu, remet State à zéro puis lit l'horloge de la console dans State+0x47F0 (3 essais). | sûr |
| `Game *State_Ctor(Game *g)` | `0x02065ae0` | Construit l'état du jeu et l'enregistre dans gState (0x0213e434) : vide tous les blocs, donne le Sim par défaut 0x39 et crée les outils aspirateur, pistolet à eau et détecteur. | sûr |
| `void Ick_ReadSave(M2C_UNK arg0)` | `0x02073fbc` | Relit depuis la sauvegarde la liste des tas de saleté (0x3C octets, State+0x45E4). | sûr |
| `void Ick_WriteSave(M2C_UNK arg0)` | `0x02073fcc` | Écrit dans la sauvegarde la liste des tas de saleté (0x3C octets, State+0x45E4). | sûr |
| `void Money_ReadSave(s32 arg0)` | `0x02074684` | Relit depuis la sauvegarde les totaux d'argent gagné (+4) et dépensé (+8) de State+0x2F60. | sûr |
| `void Money_WriteSave(s32 arg0)` | `0x020746ac` | Écrit dans la sauvegarde les totaux d'argent gagné (+4) et dépensé (+8) de State+0x2F60. | sûr |
| `void Sanity_ReadSave(M2C_UNK arg0)` | `0x020746d4` | Relit depuis la sauvegarde l'état de santé mentale du joueur (0x78 octets, State+0x2164). | sûr |
| `void Sanity_WriteSave(M2C_UNK arg0)` | `0x020746e4` | Écrit dans la sauvegarde l'état de santé mentale du joueur (0x78 octets, State+0x2164). | sûr |
| `void Bills_ReadSave(M2C_UNK arg0)` | `0x02075b0c` | Relit depuis la sauvegarde l'état des factures (0x14 octets, State+0x41E4). | sûr |
| `void Bills_WriteSave(M2C_UNK arg0)` | `0x02075b1c` | Écrit dans la sauvegarde l'état des factures (0x14 octets, State+0x41E4). | sûr |
| `void Goal_ReadSave(M2C_UNK arg0)` | `0x020775f4` | Lit dans la sauvegarde les 0x2C octets de l'état des missions (State+0x2F78). | sûr |
| `void Goal_WriteSave(M2C_UNK arg0)` | `0x02077604` | Écrit dans la sauvegarde les 0x2C octets de l'état des missions (State+0x2F78). | sûr |
| `void Npc_WriteSave(u8 *arg0)` | `0x02078570` | Écrit dans la sauvegarde l'humeur, l'amitié, le lieu et l'état des 57 PNJ, puis les 5 chambres louées et les 10 demandes de 0x4C octets. | sûr |
| `void Npc_ReadSave(void *arg0)` | `0x02078698` | Relit de la sauvegarde les 57 fiches de PNJ, les chambres louées et les demandes ; un visiteur (état 10) repasse à l'état 0. | sûr |
| `void Npc_ReadConversationSave(s32 arg0)` | `0x02082c60` | Relit de la sauvegarde les 30 conversations (0x78 octets), les 3 demandes et les 2 cadeaux attendus (State+0x2FA4). | sûr |
| `void Npc_WriteConversationSave(s32 arg0)` | `0x02082c90` | Écrit dans la sauvegarde les 30 conversations, les 3 demandes et les 2 cadeaux attendus (State+0x2FA4). | sûr |
| `void Player_ReadSave(s32 arg0)` | `0x0208365c` | Relit de la sauvegarde les données du joueur (State+0x18) : poches, objets ramassés, plaques, compétences, aspiration et compteurs. | sûr |
| `void Player_WriteSave(s32 arg0)` | `0x0208376c` | Écrit dans la sauvegarde les données du joueur (State+0x18), dans le même ordre que la lecture. | sûr |
| `void Weather_ReadSave(void)` | `0x02089df4` | Lecture de la météo dans la sauvegarde : fonction vide, rien n'est enregistré. | sûr |
| `void Weather_WriteSave(void)` | `0x02089df8` | Écriture de la météo dans la sauvegarde : fonction vide, rien n'est enregistré. | sûr |
| `void Treasure_ReadCharge(s32 arg0)` | `0x020a3b14` | Relit de la sauvegarde les 4 octets +0x1014 de la carte des trésors (State+0x41DC), réserve que le détecteur de métaux consomme. | probable |
| `void Treasure_WriteCharge(s32 arg0)` | `0x020a3b30` | Écrit dans la sauvegarde les 4 octets +0x1014 de la carte des trésors (State+0x41DC), réserve que le détecteur de métaux consomme. | probable |
| `void CMusicSaveMenu_OnCardWritten(void)` | `0x020acb14` | Rappel d'écriture sur la carte : après la page « mus », écrit la page « snd » (+0x138), puis termine le message de sauvegarde à la seconde fois. | sûr |
| `void CMusicSaveMenu_OnPopupResult(void *arg0)` | `0x020acd24` | Quand le message « Sauvegarde » est affiché, écrit la chanson dans la page « mus » (type 2) de l'emplacement +0x28, avec rappel pour la suite. | sûr, original |
| `void CMusicSaveMenu_SaveToSlot(u8 *arg0, u8 arg1)` | `0x020acd78` | Enregistre sous le nom tapé dans l'emplacement arg1 (0 à 2) : chanson sur la carte et nom en State+0x46AC, ou sonnerie de 0x40 octets en State+0x46DC. | sûr |

### ov008

Sauvegardes, 22 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void *CWirelessLoadMenu_Dtor(void *arg0)` | `0x02149b40` | Destructeur du menu de chargement pour le jeu sans fil : détruit tous les sprites de l'écran courant et remet la table de CMenu. | sûr, original |
| `void *CWirelessLoadMenu_DeletingDtor(void *arg0)` | `0x02149bb0` | Destructeur avec suppression du menu de chargement pour le jeu sans fil : détruit les sprites de l'écran courant et libère la mémoire. | sûr, original |
| `void *CLoadMenu_Dtor(void *arg0)` | `0x02149c28` | Destructeur du menu de chargement CLoadMenu : détruit tous les sprites de l'écran courant et remet la table de CMenu. | sûr, original |
| `void *CLoadMenu_DeletingDtor(void *arg0)` | `0x02149c98` | Destructeur avec suppression du menu de chargement CLoadMenu : détruit les sprites de l'écran courant puis libère la mémoire. | sûr, original |
| `void *CSaveMenu_Dtor(void *arg0)` | `0x02149d10` | Destructeur du menu de sauvegarde CSaveMenu : détruit tous les sprites de l'écran courant et remet la table de CMenu. | sûr, original |
| `void *CSaveMenu_DeletingDtor(void *arg0)` | `0x02149d80` | Destructeur avec suppression du menu de sauvegarde CSaveMenu : détruit les sprites de l'écran courant puis libère la mémoire. | sûr, original |
| `void *ILoadSaveMenu_Dtor(void *arg0)` | `0x02149df8` | Destructeur de la base commune des menus charger et sauvegarder : détruit tous les sprites de l'écran courant. | sûr, original |
| `void *ILoadSaveMenu_DeletingDtor(void *arg0)` | `0x02149e50` | Destructeur avec suppression de la base commune des menus charger et sauvegarder : détruit les sprites puis libère la mémoire. | sûr, original |
| `void ILoadSaveMenu_WriteNextPage(void)` | `0x02149eb0` | Rappel de fin d'écriture : copie les autres pages de l'ancien emplacement, ou écrit et efface les six tableaux modifiés (0x302 octets), puis ferme le message. | sûr |
| `void CLoadMenu_ReadNextPage(void)` | `0x0214a0d4` | Rappel de fin de lecture : vérifie la page de jeu puis lit un à un les six tableaux peints (gPaintings (0x0213e710), 0x302 octets) ; signale une erreur si besoin. | sûr |
| `void CSaveMenu_OnSlotSelected(u8 *arg0, s32 arg1)` | `0x0214a230` | Appelée quand le joueur choisit l'emplacement arg1 : demande confirmation (texte 0x977) s'il contient déjà une partie, sinon lance la sauvegarde. | sûr, original |
| `void CSaveMenu_Start(u8 *arg0)` | `0x0214a2ac` | Ouvre le menu de sauvegarde commun puis rend visibles les trois boutons d'emplacement, même ceux qui sont vides. | sûr, original |
| `void CWirelessLoadMenu_OnSlotSelected(void *a0, s32 arg1)` | `0x0214a2e4` | Appelée quand le joueur choisit l'emplacement arg1 : le note en gLoadSave (0x0213d7b0)+0xA4 et ouvre le salon sans fil (menu 30). | sûr, original |
| `void CLoadMenu_StartCardAccess(void)` | `0x0214a34c` | Lance la lecture asynchrone de la page de jeu (type 0) de l'emplacement choisi, avec CLoadMenu_ReadNextPage comme rappel. | sûr, original |
| `void CLoadMenu_OnSlotSelected(s32 arg0, s32 arg1)` | `0x0214a398` | Appelée quand le joueur choisit l'emplacement arg1 : affiche le message de chargement (0x97B, 0x979) et prépare la lecture de la carte. | sûr, original |
| `void ILoadSaveMenu_StartCardAccess(void *arg0)` | `0x0214a428` | Lance l'écriture asynchrone de la page de jeu (type 0) dans l'emplacement +0x70, avec ILoadSaveMenu_WriteNextPage comme rappel. | sûr, original |
| `void ILoadSaveMenu_BeginSave(u8 *arg0)` | `0x0214a478` | Commence la sauvegarde dans l'emplacement +0x70 : message 0x97B, copie de secours du résumé (0x30 octets), écriture de l'état du jeu dans le tampon. | sûr |
| `void ILoadSaveMenu_DrawSlot(u8 *arg0, s32 arg1)` | `0x0214a634` | Écrit la ligne de l'emplacement arg1 : numéro, nom du Sim, argent, salle et date, ou le texte 0xB s'il est vide. | sûr |
| `void ILoadSaveMenu_OnDone(void)` | `0x0214a820` | Fonction vide partagée par tous les menus charger et sauvegarder ; emplacement virtuel 6, rôle exact inconnu. | probable, original |
| `void ILoadSaveMenu_Stop(void)` | `0x0214a824` | Ferme le menu charger ou sauvegarder en réinitialisant toutes les couches de fond de l'écran courant. | sûr, original |
| `void ILoadSaveMenu_Update(u8 *arg0)` | `0x0214a830` | Gère les trois emplacements et la réponse des messages : lance la partie, revient au jeu, confirme l'écrasement ou affiche les erreurs 0x97D et 0x97E. | sûr, original |
| `void ILoadSaveMenu_Start(u8 *arg0)` | `0x0214ab6c` | Ouvre le menu charger ou sauvegarder : fond 0x11E4, titre (0xA ou 0xC), trois boutons d'emplacement avec leur ligne et bouton de sortie. | sûr, original |
