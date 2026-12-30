# Sans fil local

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

`WH_...` est la couche simple au-dessus du sans-fil de Nintendo (`WM_...`) ; `WirelessSession_Update` (`0x020c44c4`) échange un paquet par image entre les consoles, pour les cartes de pirates, Moogoo Monkey et les échanges. Une somme de contrôle repère les parties qui divergent.

### Pour un mod

- **À deux, les deux jeux doivent être identiques.** Un mod qui change les règles, le hasard ou l'argent doit être installé des deux côtés, ou rester inactif en partie sans fil.
- **Suis-je l'hôte ?** `WH_IsHost` (`0x020cc000`) ; mon numéro : `WH_GetCurrentAid` (`0x020c48e4`). État de la liaison : `WH_GetSystemState` (`0x020c7244`) (1 repos, 4 connecté, 5 partage de données).

## Toutes les fonctions

119 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 119 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CPirateCards_ApplyHostCommand(Self *a)` | `0x02002a14` | Côté client sans fil (+0x2F4 = 2) : applique à la main adverse la commande reçue, 1 piocher, 2 jouer, 3 défausser, 4 échanger deux cartes, 6 quitter. | probable |
| `void CPirateCards_ApplyClientCommand(Self *a)` | `0x02003078` | Côté hôte sans fil (+0x2F4 = 1) : applique à la main +0x188 la commande du joueur 1, 1 piocher, 2 jouer, 3 défausser, 4 échanger, 6 quitter. | sûr |
| `void CCommunicationErrorMenu_Dtor(M2C_UNK **arg0)` | `0x02055148` | Destructeur de l'écran d'erreur sans fil : remet les tables virtuelles, sans libérer la mémoire de l'objet. | sûr, original |
| `M2C_UNK **CCommunicationErrorMenu_DeletingDtor(M2C_UNK **arg0)` | `0x02055164` | Destructeur de l'écran d'erreur sans fil : remet les tables virtuelles, puis libère la mémoire de l'objet. | sûr, original |
| `void CCommunicationErrorMenu_Stop(void)` | `0x02055194` | Ne fait rien à la fermeture de l'écran d'erreur de communication ; la liaison a déjà été coupée par le constructeur. | sûr, original |
| `u32 CCommunicationErrorMenu_Update(void)` | `0x02055198` | Attend un toucher du stylet, puis ouvre l'écran titre (menu 0x18) et le menu 0 sur l'autre écran, et remet les fonds à zéro. | sûr, original |
| `void CCommunicationErrorMenu_Start(u8 *arg0)` | `0x0205522c` | Affiche l'erreur de communication : texte dont l'id est en +0x24, puis « Touch the Touch Screen to continue » (0xA1C), sur l'image 0x21FA. | sûr, original |
| `void *CCommunicationErrorMenu_Ctor(void *arg0, s32 arg1, M2C_UNK arg2, s32 arg3)` | `0x020553fc` | Construit le menu 0x2D d'erreur sans fil et ferme la session en cours ; arg1 = id du texte d'erreur à afficher (+0x24). | sûr, original |
| `void WirelessExtra_Ctor(void *arg0)` | `0x020c3fdc` | Met à zéro un bloc de 19 octets du paquet sans fil (3 octets puis 16) ; contenu exact inconnu. | à vérifier |
| `void WirelessChecksum_Dtor(void)` | `0x020c4008` | Destructeur vide d'une valeur de contrôle sur 16 bits ; ne fait rien. | sûr |
| `void String_Copy(s32 arg0, M2C_UNK arg1)` | `0x020c400c` | Copie la chaîne arg1 (octets) dans arg0, zéro final compris ; sert surtout aux noms des joueurs. | sûr |
| `void WirelessChecksum_FromRandom(s16 *arg0)` | `0x020c4044` | Écrit dans arg0 les 16 bits bas du dernier nombre aléatoire (gRandomLast (0x0213d790)), pour vérifier que les consoles restent synchronisées. | sûr |
| `s32 WirelessChecksum_Equals(u16 *arg0, u16 *arg1)` | `0x020c4058` | Renvoie 1 si les deux valeurs de contrôle de 16 bits sont égales, sinon 0. | sûr |
| `s32 WirelessPlayers_GetHighestAid(void *arg0)` | `0x020c4070` | Renvoie le numéro du joueur connecté le plus élevé d'après le masque de bits +8 ; 0 = l'hôte est seul. | sûr |
| `void WirelessPacket_SetCommand(void *arg0, s32 arg1, s16 arg2)` | `0x020c409c` | Écrit la commande arg1 (+4) et la graine aléatoire arg2 (+0) à envoyer : 3, 4, 5 lancent un jeu, 6 annule, 13 = recherche. | sûr |
| `s32 WirelessSession_Exchange(Sync *s)` | `0x020c40a8` | Envoie le paquet du joueur (0x44 octets) et reçoit ceux des 4 consoles ; renvoie 1 si la liaison tombe, 2 si les parties sont désynchronisées, sinon 0. | sûr |
| `int WirelessPlayers_IsConnected(struct UnkStruct_020bec40 *p, int bit)` | `0x020c4330` | Renvoie 1 si le joueur numéro arg1 est présent dans le masque de connexion +8. | sûr |
| `s32 WirelessSession_GetRecord(s32 arg0, s32 arg1)` | `0x020c4348` | Renvoie le paquet reçu du joueur arg1 (session +0x220, 0x44 octets chacun) ; valeur négative = cette console. | sûr |
| `void WirelessSession_Reset(u8 *arg0)` | `0x020c4374` | Efface les paquets envoyés et reçus, les validités et le compteur, puis calcule une valeur de départ avec l'heure de la console. | sûr |
| `void *WirelessSession_Ctor(void *arg0)` | `0x020c4410` | Construit la session multijoueur locale (0x490 octets) : paquets vides, vérification inactive, valeur de départ tirée de l'horloge. | sûr |
| `s32 WirelessSession_Update(void)` | `0x020c44c4` | Appelée à chaque image par main : prépare nom, masque et contrôle du joueur, échange les paquets ; renvoie 1 si un joueur est parti, 2 si désynchronisé. | sûr |
| `void Wireless_SetTimeout(s32 arg0)` | `0x020c45e0` | Fixe le nombre maximal de tours d'attente des opérations sans fil (gWhTimeout (0x02140184)), si arg0 est positif ; le jeu met 10000. | sûr |
| `s32 WH_End(void)` | `0x020c45f4` | Arrête complètement le module sans fil (WM_End) et attend la fin de l'opération ; renvoie 1 si réussi. | sûr, bibliothèque |
| `void WH_StateOutEnd(u8 *arg0)` | `0x020c46fc` | Rappel de fin d'arrêt du sans fil : note une erreur éventuelle et signale l'étape terminée (gWhStep (0x02140190) = 9). | sûr, bibliothèque |
| `void HostList_AddOrRefresh(const Data *p)` | `0x020c4798` | Ajoute à la liste gHostList (0x021401c4) un hôte trouvé (description de 0xC0 octets) ou prolonge à 90 images un hôte déjà connu. | sûr |
| `s32 Wireless_CloseEntry(M2C_UNK arg0)` | `0x020c48b8` | Demande au sans fil de ne plus accepter de nouveaux joueurs (WM_SetEntry à 0) ; renvoie 1 si la demande est partie. | sûr |
| `u16 WH_GetCurrentAid(void)` | `0x020c48e4` | Renvoie le numéro de cette console dans la partie sans fil (u16 en 0x0214016c) : 0 pour l'hôte, 1 et plus pour les invités. | sûr, bibliothèque |
| `s32 WH_ChildConnect(s32 arg0, void *arg1, s32 arg2)` | `0x020c48f4` | Connecte la console comme client à l'hôte décrit par arg1, en mode arg0 (1, 3 ou 5), et attend le résultat ; renvoie 1 si réussi. | sûr, bibliothèque |
| `void WH_StateOutStartChild(ParentEv *arg0)` | `0x020c4b50` | Rappel de connexion du client : gère connexion réussie, partie complète, entrée fermée et déconnexion, puis démarre l'échange de données. | sûr, bibliothèque |
| `void WH_StateOutStartChildMP(u8 *arg0)` | `0x020c4fe4` | Rappel de démarrage des échanges côté client : lance le partage de données (mode 5) ou des touches (mode 3). | sûr, bibliothèque |
| `void WH_StateOutStartChildKeyShare(void *arg0)` | `0x020c5338` | Rappel de démarrage du partage de touches côté client : note l'erreur ou signale l'étape terminée. | sûr, bibliothèque |
| `s32 WH_StartScan(u16 *arg0, u16 arg1)` | `0x020c53dc` | Commence la recherche d'hôtes sans fil : arg0 = adresse recherchée, arg1 = canal (0 = tous) ; les hôtes trouvés vont dans la liste du salon. | sûr, bibliothèque |
| `void WH_StateOutStartScan(Ev *arg0)` | `0x020c5674` | Rappel de recherche : garde seulement les hôtes ayant l'identifiant du jeu (0x800025) et l'entrée ouverte, puis relance la recherche sur le canal suivant. | sûr, bibliothèque |
| `void WH_StateOutEndScan(u8 *arg0)` | `0x020c5b60` | Rappel de fin de recherche : note l'erreur éventuelle ou remet le sans fil au repos. | sûr, bibliothèque |
| `s32 WH_StartMeasureChannel(void)` | `0x020c5c50` | Commence la mesure d'occupation des canaux autorisés, pour choisir le moins chargé avant d'héberger ; renvoie 0 en cas d'erreur. | sûr, bibliothèque |
| `void WH_StateOutMeasureChannel(void *arg0)` | `0x020c5f2c` | Rappel de mesure : garde le canal le moins occupé, passe au suivant et met l'état 7 quand tous sont mesurés. | sûr, bibliothèque |
| `s32 WH_ParentConnect(s32 mode, u16 arg1, u16 arg2, u16 arg3, u8 arg4)` | `0x020c6268` | Héberge une partie : arg0 = mode (4 = partage de données), arg1 = identifiant de groupe, arg2 = canal, arg3 = clients maximum ; diffuse le nom du profil. | sûr, bibliothèque |
| `void WH_StateOutSetParentParam(void *arg0)` | `0x020c652c` | Rappel après réglage des paramètres d'hôte : démarre l'hôte, qui devient le joueur 0. | sûr, bibliothèque |
| `void WH_StateOutStartParent(Msg *msg)` | `0x020c6710` | Rappel de l'hôte : ajoute ou retire les clients du masque de connexion et démarre les échanges de données. | sûr, bibliothèque |
| `void WH_StateOutStartParentMP(u8 *arg0)` | `0x020c6aa0` | Rappel de démarrage des échanges côté hôte : lance le partage de données (mode 4) ou des touches (mode 2). | sûr, bibliothèque |
| `void WH_StateOutStartParentKeyShare(u8 *arg0)` | `0x020c6e40` | Rappel de démarrage du partage de touches côté hôte : note l'erreur éventuelle et signale l'étape terminée. | sûr, bibliothèque |
| `u16 WH_GetMeasureChannel(void)` | `0x020c6edc` | Remet le sans fil au repos après la mesure et renvoie le numéro du canal le moins occupé. | sûr, bibliothèque |
| `s32 WH_EndScan(void)` | `0x020c6f40` | Arrête la recherche d'hôtes en cours et attend la fin ; renvoie 1 si réussi ou si aucune recherche n'était active. | sûr, bibliothèque |
| `u16 WH_GetBitmap(void)` | `0x020c70cc` | Renvoie le masque de bits des joueurs connectés (bit 0 = hôte). | sûr, bibliothèque |
| `void WH_SetError(s32 arg0)` | `0x020c70dc` | Enregistre le code d'erreur sans fil arg0, sauf si le module est déjà en état d'erreur (9). | sûr, bibliothèque |
| `void WH_GetSharedDataAdr(M2C_UNK arg0)` | `0x020c70fc` | Renvoie l'adresse des données partagées reçues du joueur numéro arg0, ou 0 si elles sont absentes. | sûr, bibliothèque |
| `s32 WH_StepDataSharing(void *arg0)` | `0x020c711c` | Envoie les données partagées arg0 et reçoit celles des autres joueurs ; renvoie 1 si l'échange avance, 0 si rien n'est prêt ou en cas d'erreur. | sûr, bibliothèque |
| `void WH_ChangeSysState(s32 arg0)` | `0x020c71f4` | Change l'état du module sans fil (gWhSysState (0x0214019c)) et écrit l'ancien et le nouveau nom dans la trace de débogage. | sûr, bibliothèque |
| `s32 WH_GetSystemState(void)` | `0x020c7244` | Renvoie l'état du module sans fil : 1 repos, 2 recherche, 3 occupé, 4 connecté, 5 partage de données, 6 partage de touches, 7 canal mesuré, 9 erreur. | sûr, bibliothèque |
| `s32 WH_Finalize(void)` | `0x020c7254` | Termine la communication selon l'état et le mode (recherche, client, hôte, partage) pour revenir au repos ; vide aussi la liste des hôtes. | sûr, bibliothèque |
| `s32 WH_StateInEndParent(void)` | `0x020c7848` | Arrête l'hôte sans fil et attend la fin de l'opération ; renvoie 1 si réussi. | sûr, bibliothèque |
| `void WH_StateOutEndParent(u8 *arg0)` | `0x020c7980` | Rappel de fin d'hébergement : remet le module au repos et vide le masque de connexion, ou note l'erreur. | sûr, bibliothèque |
| `void WH_StateOutEndParentMP(void *arg0)` | `0x020c7a80` | Rappel de fin des échanges côté hôte : note l'erreur ou signale l'étape terminée (0x15). | sûr, bibliothèque |
| `s32 Wireless_WaitForStep(u32 arg0)` | `0x020c7b24` | Attend que l'étape sans fil atteigne la valeur arg0 ; renvoie 0 en cas d'erreur ou de délai dépassé. | sûr |
| `s32 WH_StateInEndChild(void)` | `0x020c7bb4` | Déconnecte le client de l'hôte et attend la fin ; renvoie 1 si réussi ou si la console était déjà déconnectée. | sûr, bibliothèque |
| `void WH_StateOutEndChild(u8 *arg0)` | `0x020c7dd0` | Rappel de déconnexion du client : remet le module au repos ou note l'erreur. | sûr, bibliothèque |
| `void WH_StateOutEndChildMP(u8 *arg0)` | `0x020c7ec4` | Rappel de fin des échanges côté client : note l'erreur ou signale l'étape terminée (0xF). | sûr, bibliothèque |
| `void WH_StateOutEndParentKeyShare(u8 *arg0)` | `0x020c7f68` | Rappel de fin du partage de touches côté hôte : arrête ensuite les échanges puis l'hôte. | sûr, bibliothèque |
| `s32 WH_Reset(void)` | `0x020c8164` | Réinitialise le module sans fil, vide la liste des hôtes et attend la fin ; utilisé quand un arrêt normal échoue. | sûr, bibliothèque |
| `void WH_StateOutReset(u8 *arg0)` | `0x020c8350` | Rappel de réinitialisation : libère le nom diffusé par l'hôte et remet le module au repos, ou en erreur. | sûr, bibliothèque |
| `void WH_GetLinkLevel(void)` | `0x020c8490` | Renvoie la qualité de réception sans fil, utilisée par l'icône de signal du salon et des jeux à plusieurs. | sûr, bibliothèque |
| `s32 WH_Initialize(void)` | `0x020c849c` | Alloue les tampons d'envoi et de réception, initialise le sans fil, l'active et l'allume ; renvoie 1 si réussi. | sûr, bibliothèque |
| `s32 WH_StateInPowerOn(void)` | `0x020c86c4` | Allume le matériel sans fil et attend la fin de l'opération ; renvoie 1 si réussi. | sûr, original |
| `void WH_StateOutPowerOn(u8 *arg0)` | `0x020c8808` | Rappel d'allumage du matériel sans fil : met le module au repos ou note l'erreur. | sûr, original |
| `s32 WH_StateInEnable(void)` | `0x020c88ec` | Active le matériel sans fil et attend la fin de l'opération ; renvoie 1 si réussi. | sûr, original |
| `void WH_StateOutEnable(void *arg0)` | `0x020c8a4c` | Rappel d'activation du matériel sans fil : signale l'étape terminée (0x30) ou note l'erreur. | sûr, original |
| `void Wireless_PrintErrorCode(u32 arg0)` | `0x020c8af0` | Écrit dans la trace de débogage le nom du code d'erreur sans fil arg0 (0 à 15) ; sans effet visible dans le jeu final. | sûr |
| `void Wireless_DebugPrintf(const char *fmt, ...)` | `0x020c8cec` | Trace de débogage du sans fil, vidée dans le jeu final : prend un format et des arguments mais n'affiche rien. | sûr |
| `void CWirelessLobby_Dtor(M2C_UNK **arg0)` | `0x020c91ac` | Destructeur du salon sans fil ; ne fait que remettre les tables virtuelles. | sûr, original |
| `M2C_UNK **CWirelessLobby_DeletingDtor(M2C_UNK **arg0)` | `0x020c91c8` | Détruit le salon sans fil et libère sa mémoire. | sûr, original |
| `void CWirelessLobby_CreateClientSprites(u8 *o)` | `0x020c91f8` | Crée les icônes de la salle d'attente du client ; une ligne de joueur de plus pour les cartes Moogoo Monkey. | sûr |
| `void CWirelessLobby_CreateHostListSprites(Obj *o)` | `0x020c9444` | Crée les 4 lignes d'icônes de la liste des parties trouvées, à x = 207 et y = 32, 64, 96, 128. | sûr |
| `void CWirelessLobby_CreateHostSprites(Obj *o)` | `0x020c9694` | Crée les icônes de la salle d'attente de l'hôte : bouton de départ et un client, ou deux pour les cartes Moogoo Monkey (mode 2). | sûr |
| `void CWirelessLobby_CreateModeSprites(Obj *o)` | `0x020c99d0` | Crée les 4 lignes d'icônes du choix : héberger échange, Moogoo Monkey ou Keelhaulin', et rejoindre une partie. | sûr |
| `void WirelessSession_Close(void)` | `0x020c9ec0` | Arrête la communication sans fil, réessaie jusqu'à réussir, puis libère la session (State +0x479C) si elle existe. | sûr |
| `u8 CWirelessLobby_DrawPlayerNames(u8 *arg0)` | `0x020c9f40` | Réaffiche les noms des joueurs connectés quand le masque change et renvoie leur nombre (aussi gardé dans data_021424c8). | sûr |
| `void CWirelessLobby_StartClient(void *arg0)` | `0x020ca0f4` | Ouvre la salle d'attente du client : titre selon le jeu de l'hôte (textes 0x807 à 0x809) et icônes. | sûr |
| `void CWirelessLobby_UpdateClient(u8 *arg0)` | `0x020ca190` | Attend la commande de l'hôte : 3 cartes Keelhaulin', 4 Moogoo Monkey, 5 échange, 6 annulation ; applique la graine aléatoire reçue. Bouton retour : quitte. | sûr |
| `void CWirelessLobby_StartHostList(void *arg0)` | `0x020ca5bc` | Ouvre la liste des parties : affiche le titre 0x7F8, lance la recherche d'hôtes et crée les icônes. | sûr |
| `void CWirelessLobby_UpdateHostList(Menu *m)` | `0x020ca618` | Affiche jusqu'à 4 hôtes trouvés, retire ceux disparus depuis 90 images et connecte la console à celui touché ; texte 0xA21 en cas d'échec. | sûr |
| `void CWirelessLobby_UpdateHost(u8 *arg0)` | `0x020cac74` | Salle d'attente de l'hôte : dès 2 joueurs, le bouton de départ envoie la commande 3, 4 ou 5 avec une graine aléatoire ; le retour envoie 6. | sûr |
| `void CWirelessLobby_UpdateModeSelect(u8 *arg0)` | `0x020cb238` | Gère le choix du salon : héberger l'un des 3 jeux (mesure du canal puis création de la partie), rejoindre, ou revenir en arrière. | sûr |
| `void CWirelessLobby_OpenSession(void *arg0)` | `0x020cb7b8` | Crée la session sans fil si besoin (identifiant de jeu 0x800025, délai 10000), la remet à zéro et initialise l'état du salon. | sûr |
| `s32 CWirelessLobby_VirtualSlot5(void)` | `0x020cb8a4` | Méthode virtuelle numéro 5 du salon sans fil : renvoie toujours 0 ; rôle exact inconnu. | à vérifier, original |
| `void CWirelessLobby_Stop(void)` | `0x020cb8ac` | Ferme le salon sans fil en détruisant tous les acteurs (icônes) de l'écran courant ; la session reste ouverte. | sûr, original |
| `void CWirelessLobby_Update(u8 *arg0)` | `0x020cb8d4` | Met à jour l'icône de réception toutes les 20 images, puis l'étape +0x24 : 0 choix, 1 à 3 hôte, 4 liste des parties, 5 client. | sûr, original |
| `void CWirelessLobby_Start(u8 *a)` | `0x020cba00` | Affiche l'étape +0x24 du salon : textes du choix (0x800 à 0x802, 0x7EC), attente de l'hôte (0x804 à 0x806), liste ou client, plus l'icône de réception et le bouton retour. | sûr, original |
| `void *CWirelessLobby_Ctor(void *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020cbf30` | Construit le salon sans fil (menu 0x1E) : arg1 = étape de départ (+0x24), arg2 nul = tout remettre à zéro à l'ouverture (+0x31), arg3 gardé en +0x38. | sûr, original |
| `void Wireless_SetSharedSeed(s16 arg0)` | `0x020cbfc4` | Garde la graine aléatoire commune aux consoles (u16 gWirelessSharedSeed (0x021424cc)) ; le jeu de cartes l'augmente de 1 à chaque nouvelle donne. | probable |
| `s32 Wireless_GetLobbyStatus(void)` | `0x020cbfd4` | Renvoie gWirelessLobbyStatus (0x021424d0) si une session sans fil existe, sinon 0 ; lu à chaque image par main. Rôle exact inconnu, la valeur est remise à 0 par le salon. | à vérifier |
| `s32 WH_IsHost(void)` | `0x020cc000` | Renvoie 1 si cette console est l'hôte de la partie sans fil (numéro 0), sinon 0. | sûr |
| `u16 Wireless_GetSharedSeed(void)` | `0x020cc024` | Renvoie la graine aléatoire commune aux consoles (u16 gWirelessSharedSeed (0x021424cc)), utilisée pour mélanger les cartes de la même façon des deux côtés. | probable |
| `void CWirelessLobby_DebugPrintf(const char *fmt, ...)` | `0x020cc034` | Trace de débogage du salon sans fil, vidée dans le jeu final : prend un format et des arguments mais n'affiche rien. | sûr |
| `s32 CWirelessLobby_EraseHostEntry(void *arg0, s32 arg1)` | `0x020cc040` | Retire l'hôte arg1 du tableau des parties trouvées arg0 (0xC4 octets par hôte, nombre en +4) en décalant les suivants ; renvoie la même adresse. | sûr |
| `void CTradingGame_Dtor(void *arg0)` | `0x020cc0ac` | Destructeur de l'écran d'échange sans fil : remet les tables virtuelles, sans libérer la mémoire de l'objet. | sûr, original |
| `void *CTradingGame_DeletingDtor(void *arg0)` | `0x020cc0d4` | Destructeur de l'écran d'échange sans fil : remet les tables virtuelles, puis libère la mémoire de l'objet. | sûr, original |
| `void CTradingGame_OnPageWritten(void)` | `0x020cc110` | Appelée à la fin d'une écriture sur la carte : pour une musique, écrit ensuite la page 3 (sons), puis ferme le message ; en cas d'erreur, met +0xCC et envoie la commande 5. | sûr |
| `s32 CTradingGame_TransferChunk(u8 *arg0)` | `0x020cc1f8` | Envoie ou reçoit un morceau de 16 octets au plus d'un échange (arg0 : +4 sens, +0xC position, +0x10 fin) dans le paquet sans fil ; renvoie 0 quand tout est envoyé. | sûr |
| `void CTradingGame_UpdateReceive(void *arg0)` | `0x020cc360` | Étape 5 : réserve 0x302 octets pour un tableau (commande 9) ou 0x4400 pour une musique (10), reçoit les morceaux, puis à la commande 11 ouvre l'étape de rangement. | sûr |
| `void CTradingGame_UpdateSavePainting(u8 *a)` | `0x020cc54c` | Étape 6 : choix d'une des 6 places où ranger le tableau reçu, avec aperçu (menu 0x2B) ; le bouton écraser enregistre la page de type 1, avec le message 0x97B. | sûr |
| `void CTradingGame_OnPopupResult(void *arg0)` | `0x020ccab4` | Quand le message « sauvegarde » est affiché, écrit sur la carte l'objet reçu (+0xC4) à la place +0xC0 : page de type 2 pour une musique, 1 pour un tableau. | sûr, original |
| `void CTradingGame_UpdateSaveSong(u8 *o)` | `0x020ccb48` | Étape 7 : choix d'une des 3 places où ranger la musique reçue, avec écoute ; le bouton écraser enregistre les pages de types 2 et 3. | sûr |
| `void CTradingGame_UpdateSendSong(void *arg0)` | `0x020cd050` | Étape 4 : envoie la musique (0x4400 octets) par morceaux de 16 octets, puis la commande 11 ; passe à l'étape 8 quand l'hôte confirme. | sûr |
| `void CTradingGame_UpdateChoosePainting(u8 *o)` | `0x020cd168` | Étape 2 : choix d'un des 6 tableaux du joueur, avec aperçu ; le bouton envoyer met la commande 9 dans le paquet et mène à l'étape 3. | sûr |
| `void CTradingGame_UpdateChooseSong(Obj *o)` | `0x020cd510` | Étape 1 : choix d'une des 3 musiques du joueur, avec écoute ; le bouton envoyer met la commande 10 dans le paquet et mène à l'étape 4. | sûr |
| `void CTradingGame_UpdateChooseType(u8 *arg0)` | `0x020cd814` | Étape 0 : choix entre musique (commande 8, étape 1) et tableau (commande 7, étape 2) à donner à l'autre joueur. | sûr |
| `void CTradingGame_StartWaitForPartner(u8 *a)` | `0x020cda54` | Affiche l'étape 8 : icône d'attente et texte « Waiting for » (0x80C) avec le nom du joueur, une fois l'envoi terminé. | sûr |
| `void CTradingGame_StartReceive(u8 *a)` | `0x020cdc00` | Affiche l'étape 5 : icône d'attente et texte « Waiting for » (0x80C) avec le nom du joueur, avant de recevoir l'objet échangé. | sûr |
| `void CTradingGame_StartSendPainting(u8 *a)` | `0x020cddac` | Affiche l'étape 3 : lit sur la carte le tableau numéro +0xC0 (page de type 1) et prépare l'envoi de ses 0x302 octets, avec le texte « Sending... » (0x80B). | sûr |
| `void CTradingGame_StartSendSong(u8 *a)` | `0x020cdfd8` | Affiche l'étape 4 : lit sur la carte la musique numéro +0xC0 (pages de types 2 et 3) et prépare l'envoi de ses 0x4400 octets, avec le texte 0x80B. | sûr |
| `void CTradingGame_StartSaveSong(Obj *o)` | `0x020ce240` | Affiche l'étape 7 : les 3 musiques déjà enregistrées avec leur nom, la musique reçue et le bouton « Overwrite » (0x80F). | sûr |
| `void CTradingGame_StartChooseSong(Obj *o)` | `0x020ce890` | Affiche l'étape 1 : les 3 musiques du joueur avec leur nom (16 premiers octets de la page) et le bouton « Send » (0x80A). | sûr |
| `void CTradingGame_StartSavePainting(Obj *o)` | `0x020ced38` | Affiche l'étape 6 : les 6 places de tableaux du joueur, le tableau reçu (0x810, avec le nom de l'auteur) et le bouton « Overwrite » (0x80F). | sûr |
| `void CTradingGame_StartChoosePainting(Obj *o)` | `0x020cf434` | Affiche l'étape 2 : les 6 places de tableaux du joueur et le bouton « Send » (0x80A), et réserve 0x4400 octets de lecture en +0xC4. | sûr |
| `void CTradingGame_StartChooseType(u8 *o)` | `0x020cf958` | Affiche l'étape 0 : deux boutons, « Music » (0x7FF) et « Art » (0x7FE), pour choisir ce que l'on donne. | sûr |
| `void CTradingGame_Stop(u8 *arg0)` | `0x020cfcec` | Ferme l'étape d'échange : détruit les icônes de l'écran et libère les tampons +0xC4 et +0xC8 selon l'étape +0x28. | sûr, original |
| `void CTradingGame_Update(u8 *arg0)` | `0x020cfd7c` | Met à jour l'étape +0x28 de l'échange (0 à 8), l'icône de réception, le message d'erreur de carte 0x97E et le bouton quitter, qui ferme la session. | sûr, original |
| `void CTradingGame_Start(u8 *a)` | `0x020d00fc` | Prépare l'écran d'échange (fond 0x21F3, tuiles de message), affiche l'étape +0x28, puis crée l'icône de réception (+0x2C) et le bouton quitter (+0x30, +0x34). | sûr, original |
| `void *CTradingGame_Ctor(void *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020d04e4` | Construit l'échange de tableaux et musiques (menu 0x30) : arg1 = étape (+0x28), arg2 = place choisie (+0xC0), arg3 = données reçues (+0xC4). | sûr, original |
