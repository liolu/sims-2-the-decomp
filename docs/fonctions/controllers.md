# Contrôleurs

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Un **contrôleur** est un comportement posé sur un acteur : marcher vers un point, jouer une animation, s'asseoir, attaquer. Il y en a 75 sortes ; `CControllerManager_CreateController` (`0x01ff9ad0`) les fabrique d'après leur numéro. `Actor_PushController` (`0x020117e8`) empile (le dernier posé passe en premier), `Actor_AddController` (`0x020117d8`) ajoute en parallèle, `Actor_SendMessage` (`0x020117f8`) leur parle.

### Pour un mod

- **Lire une suite d'actions** : les scènes empilent leurs contrôleurs à l'envers ; lisez le code de bas en haut.
- **Savoir ce que fait le joueur** : `CControllerManager_GetTopType` (`0x020187ec`) rend le numéro du contrôleur actif. 7 = le joueur a la main.
- **Champs** : +4 acteur, +8 paramètres, +0x10 numéro, +0x12 bit 0 = à détruire, +0x13 terminé.
- Messages utiles au joueur : 0x0C duel social, 0x0D utiliser un objet, 0x11 pistolet à eau, 0x13 bloquer les commandes, 0x21 point de compétence, 0x4B ouvrir la carte.

## Toutes les fonctions

166 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [itcm](#itcm).

### main

Module principal, toujours chargé, 143 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CModelAnimActor_EnableControllers(void *arg0, s8 arg1)` | `0x020117d0` | Active ou coupe l'exécution des contrôleurs de l'acteur (+0x20C). | sûr |
| `void Actor_AddController(s32 arg0)` | `0x020117d8` | Ajoute un contrôleur à côté du contrôleur courant de l'acteur, au moyen du gestionnaire en +0xE0. | sûr |
| `void Actor_PushController(s32 arg0)` | `0x020117e8` | Empile un contrôleur sous le contrôleur courant de l'acteur (+0xE0) ; l'ancien est suspendu jusqu'à la fin du nouveau. | sûr |
| `void Actor_SendMessage(s32 arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3)` | `0x020117f8` | Envoie un message et son argument à tous les contrôleurs de l'acteur par le lien en +0x128 (drapeaux complétés par 3). | sûr |
| `s32 ControllerParams_GetCallback(void *arg0)` | `0x0201863c` | Renvoie le champ +8 de l'objet reçu, probablement le rappel des paramètres de contrôleur ; aucun appelant connu. | à vérifier |
| `void CController_SaveCurrentAnim(void *arg0)` | `0x02018644` | Mémorise l'animation courante de l'acteur (+0x1FE) dans le premier champ des paramètres du contrôleur. | sûr |
| `s32 CController_OnMessage(void)` | `0x0201865c` | Réaction par défaut à un message, commune à de nombreux contrôleurs : ne fait rien et renvoie 0. | sûr, original |
| `void CController_OnDeactivate(void)` | `0x02018664` | Fonction vide appelée à la désactivation, commune à tous les contrôleurs qui ne la redéfinissent pas. | sûr, original |
| `void CController_OnActivate(void)` | `0x02018668` | Fonction vide appelée à l'activation, commune à tous les contrôleurs qui ne la redéfinissent pas. | sûr, original |
| `void *CController_BaseDtor(void *arg0)` | `0x0201866c` | Destructeur de base de CController : appelle le rappel de fin des paramètres (+8) avec sa donnée (+4), puis les détruit. | sûr, original |
| `void *CController_DeletingDtor(void *arg0)` | `0x020186ac` | Destructeur de CController avec suppression : appelle le rappel de fin puis libère la mémoire du contrôleur. | sûr, original |
| `void *CController_Dtor(void *arg0)` | `0x020186f4` | Destructeur complet de CController : appelle le rappel de fin des paramètres, sans libérer la mémoire. | sûr, original |
| `void CController_Ctor(void *arg0, void *arg1, s32 arg2)` | `0x02018734` | Constructeur de CController : acteur en +4, paramètres en +8, parent en +0xC, type en +0x10, ni actif ni fini. | sûr, original |
| `s32 ListNode_GetChild(void *arg0)` | `0x0201877c` | Renvoie le premier enfant (+0xC) d'un nœud de l'arbre des contrôleurs. | sûr |
| `s32 ListNode_GetPrev(void *arg0)` | `0x02018784` | Renvoie le frère précédent (+4) d'un nœud de l'arbre des contrôleurs. | sûr |
| `s32 ListNode_GetParent(void *arg0)` | `0x0201878c` | Renvoie le parent (+0x10) d'un nœud de l'arbre des contrôleurs. | sûr |
| `s32 ListNode_GetNext(void *arg0)` | `0x02018794` | Renvoie le frère suivant (+8) d'un nœud de l'arbre des contrôleurs. | sûr |
| `u8 CController_GetFlags(void *arg0)` | `0x0201879c` | Renvoie les drapeaux du contrôleur (+0x12) ; le bit 0 signifie à tuer. | sûr |
| `s32 ListNode_GetData(s32 *arg0)` | `0x020187a4` | Renvoie le contrôleur rangé dans un nœud de l'arbre (+0). | sûr |
| `void CController_AddFlags(void *arg0, s32 arg1)` | `0x020187ac` | Ajoute des drapeaux au contrôleur (+0x12) ; le bit 0 demande sa destruction à la prochaine purge. | sûr |
| `s32 CControllerManager_GetParamsOfType(void)` | `0x020187bc` | Cherche un contrôleur par type et renvoie ses paramètres par GetParams, ou 0 s'il est absent. | sûr |
| `u16 CControllerManager_GetTopType(void *arg0)` | `0x020187ec` | Renvoie le type (+0x10) du contrôleur courant, celui du nœud en +8 du gestionnaire. | sûr |
| `void *CControllerManager_AddController(void *arg0, s32 a1, s32 a2, s32 arg3)` | `0x02018804` | Crée un contrôleur du type demandé et l'insère à côté du contrôleur courant, sans suspendre ce dernier. | sûr |
| `void *CControllerManager_PushController(void *arg0, M2C_UNK arg1, s32 arg2, s32 arg3)` | `0x02018888` | Désactive la branche courante puis insère un nouveau contrôleur en dessous ; l'ancien reprendra à la fin du nouveau. | sûr |
| `M2C_UNK **CControllerManager_DeletingDtor(M2C_UNK **arg0)` | `0x02018a10` | Destructeur de CControllerManager avec suppression : vide l'arbre puis libère la mémoire. | sûr, original |
| `M2C_UNK **CControllerManager_Dtor(M2C_UNK **arg0)` | `0x02018a3c` | Destructeur complet de CControllerManager : remet la table virtuelle et détruit l'arbre des contrôleurs. | sûr, original |
| `void *CControllerManager_Ctor(void *arg0)` | `0x02018a60` | Constructeur de CControllerManager : arbre vide, aucun acteur propriétaire (+0x4C) et lien de messages +0x48 pointant sur lui-même. | sûr, original |
| `void ControllerParams_SetType(Func02018aa0Obj *arg0, s32 arg1)` | `0x02018aa0` | Fixe le type de contrôleur (+0xC) que ces paramètres serviront à créer. | sûr |
| `void ControllerParams_Copy(void *arg0, void *arg1)` | `0x02018aa8` | Copie un jeu de paramètres de contrôleur : animation, donnée utilisateur, rappel de fin et type. | sûr |
| `void ControllerParams_Dtor(void)` | `0x02018acc` | Destructeur vide des paramètres de contrôleur : ne fait rien. | sûr |
| `void ControllerParams_Ctor(Func02018ad0Obj *arg0)` | `0x02018ad0` | Constructeur des paramètres de contrôleur : donnée (+4), rappel de fin (+8) et type (+0xC) mis à zéro. | sûr |
| `void ControllerLink_Set(s32 *arg0, s32 arg1)` | `0x02018af0` | Relie le lien de messages (acteur +0x128) à son gestionnaire de contrôleurs. | sûr |
| `void CControllerManager_SendMessage(VA **arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x02018af8` | Envoie un message aux contrôleurs par OnMessage : drapeau 1 = à tous, 2 = depuis la tête ; une réponse 2 arrête l'envoi. | sûr |
| `void ControllerLink_Clear(s32 *arg0)` | `0x02018bd8` | Efface le lien vers le gestionnaire de contrôleurs, ce qui coupe l'envoi de messages. | sûr |
| `M2C_UNK **CFollowController_Dtor(M2C_UNK **arg0)` | `0x02018be4` | Destructeur du contrôleur qui fait suivre un autre acteur (type 2) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CFollowController_DeletingDtor(u8 **arg0)` | `0x02018c14` | Destructeur avec suppression du contrôleur qui fait suivre un autre acteur (type 2) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CFollowController_GetParams(s32 arg0)` | `0x02018c4c` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui fait suivre un autre acteur (type 2). | sûr, original |
| `void CFollowController_Update(Act *o)` | `0x02018c54` | Garde l’acteur près de sa cible (+0x28) : marche vers elle (contrôleur 6) au-delà de la distance +0x2C, sinon passe en attente (contrôleur 1). | sûr, original |
| `s32 CMoveToControllerParams_Dtor(s32 arg0)` | `0x020190b0` | Destructeur des paramètres de CMoveToController : appelle seulement le destructeur de base et renvoie l’adresse reçue. | sûr |
| `void CFollowController_SetParams(void *arg0, void *arg1)` | `0x020190c8` | Règle le contrôleur qui fait suivre un autre acteur (type 2) : copie l’acteur suivi (+0x10) et la distance à garder (+0x14) dans le contrôleur. | sûr, original |
| `u8 *CFollowController_Ctor(u8 *arg0, u8 *arg1)` | `0x02019100` | Constructeur du contrôleur qui fait suivre un autre acteur (type 2) : distance de suivi 10.0 par défaut, aucun acteur suivi. | sûr, original |
| `M2C_UNK **CIdleController_Dtor(M2C_UNK **arg0)` | `0x02019194` | Destructeur du contrôleur d’attente avec petits gestes au hasard (type 1) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CIdleController_DeletingDtor(u8 **arg0)` | `0x020191c4` | Destructeur avec suppression du contrôleur d’attente avec petits gestes au hasard (type 1) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CIdleController_GetParams(s32 arg0)` | `0x020191fc` | Renvoie l’adresse des paramètres (+0x18) du contrôleur d’attente avec petits gestes au hasard (type 1). | sûr, original |
| `void CIdleController_Update(u8 *arg0)` | `0x02019204` | Répète l’animation d’attente ; quand le compteur +0x2C atteint 0, joue un geste au hasard puis recharge le compteur avec +0x30. | sûr, original |
| `void CIdleController_SetParams(s32 arg0, s32 arg1)` | `0x020193dc` | Règle le contrôleur d’attente avec petits gestes au hasard (type 1) : copie animations selon le personnage (+0x10), actif (+0x11), boucles restantes (+0x14) et intervalle entre deux gestes (+0x18). | sûr, original |
| `void *CIdleController_Ctor(void *arg0, void *arg1)` | `0x02019420` | Constructeur du contrôleur d’attente avec petits gestes au hasard (type 1) : actif, animations selon le personnage, un geste toutes les 9 boucles. | sûr, original |
| `void *CIdleControllerParams_Ctor(void *arg0)` | `0x02019498` | Constructeur des paramètres de CIdleController : actif (+0x11), animations selon le personnage (+0x10) et 9 boucles entre deux gestes (+0x14, +0x18). | sûr |
| `M2C_UNK **CKillController_Dtor(M2C_UNK **arg0)` | `0x020194d8` | Destructeur du contrôleur qui supprime un acteur (type 0x1E) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CKillController_DeletingDtor(u8 **arg0)` | `0x02019508` | Destructeur avec suppression du contrôleur qui supprime un acteur (type 0x1E) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CKillController_GetParams(s32 arg0)` | `0x02019540` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui supprime un acteur (type 0x1E). | sûr, original |
| `void CKillController_Update(u8 *obj)` | `0x02019548` | Marque l’acteur visé (+0x28, sinon le sien) à supprimer (drapeaux 0x82) et, si +0x2C, le retire de la table de la pièce State +0x41F8. | sûr, original |
| `void CKillController_SetParams(s32 arg0, s32 arg1)` | `0x020195e4` | Règle le contrôleur qui supprime un acteur (type 0x1E) : copie l’acteur à supprimer (+0x10, 0 = soi-même) et l’indicateur de retrait de la table de la pièce (+0x14). | sûr, original |
| `void *CKillController_Ctor(void *arg0, void *arg1)` | `0x02019618` | Constructeur du contrôleur qui supprime un acteur (type 0x1E) : par défaut supprime son propre acteur sans toucher à la table de la pièce. | sûr, original |
| `void *CKillControllerParams_Ctor(void *arg0)` | `0x02019684` | Constructeur des paramètres de CKillController : acteur visé nul (+0x10, donc soi-même) et pas de retrait de la table de la pièce (+0x14). | sûr |
| `M2C_UNK **CLookAtController_Dtor(M2C_UNK **arg0)` | `0x020196b4` | Destructeur du contrôleur qui tourne sans cesse l’acteur vers un autre (type 4) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CLookAtController_DeletingDtor(u8 **arg0)` | `0x020196e4` | Destructeur avec suppression du contrôleur qui tourne sans cesse l’acteur vers un autre (type 4) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CLookAtController_GetParams(s32 arg0)` | `0x0201971c` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui tourne sans cesse l’acteur vers un autre (type 4). | sûr, original |
| `void CLookAtController_Update(void *arg0)` | `0x02019724` | Tourne à chaque image l’acteur vers la cible +0x28 ; ne finit jamais seul et ne fait rien sans cible. | sûr, original |
| `void CLookAtController_SetParams(s32 arg0, s32 arg1)` | `0x02019758` | Règle le contrôleur qui tourne sans cesse l’acteur vers un autre (type 4) : copie l’acteur à regarder (+0x10) dans le contrôleur (+0x28). | sûr, original |
| `void *CLookAtController_Ctor(void *arg0, void *arg1)` | `0x02019784` | Constructeur du contrôleur qui tourne sans cesse l’acteur vers un autre (type 4) : aucune cible au départ. | sûr, original |
| `void *CLookAtControllerParams_Ctor(void *arg0)` | `0x020197ec` | Constructeur des paramètres de CLookAtController : type 4 et acteur à regarder nul (+0x10). | sûr |
| `M2C_UNK **CGradualLookAtController_Dtor(M2C_UNK **arg0)` | `0x02019818` | Destructeur du contrôleur qui tourne peu à peu l’acteur vers une cible (type 0x10) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CGradualLookAtController_DeletingDtor(u8 **arg0)` | `0x02019848` | Destructeur avec suppression du contrôleur qui tourne peu à peu l’acteur vers une cible (type 0x10) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CGradualLookAtController_GetParams(s32 arg0)` | `0x02019880` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui tourne peu à peu l’acteur vers une cible (type 0x10). | sûr, original |
| `void CGradualLookAtController_Update(Self *self)` | `0x02019888` | Tourne l’acteur sur l’axe Y de +0x38 radian par image vers la position ou l’acteur visé, puis revient à l’animation 0 et se termine. | sûr, original |
| `void CGradualLookAtController_SetParams(u8 *arg0, u8 *arg1)` | `0x02019ba0` | Règle le contrôleur qui tourne peu à peu l’acteur vers une cible (type 0x10) : copie position visée (+0x10), animation (+0x1C), pas de rotation (+0x20), sens inversé (+0x24), acteur visé (+0x28) et acteur tourné (+0x2C). | sûr, original |
| `void *CGradualLookAtController_Ctor(u8 *arg0, u8 *arg1)` | `0x02019c1c` | Constructeur du contrôleur qui tourne peu à peu l’acteur vers une cible (type 0x10) : pas de 0.1 radian et animation 7 par défaut ; tourne son propre acteur si aucun n’est donné. | sûr, original |
| `void *CGradualLookAtControllerParams_Ctor(void *arg0)` | `0x02019cdc` | Constructeur des paramètres de CGradualLookAtController : animation 7 (+0x1C), pas de 0.1 radian par image (+0x20), aucune cible (+0x28). | sûr |
| `M2C_UNK **CMoveToController_Dtor(M2C_UNK **arg0)` | `0x02019d48` | Destructeur du contrôleur de déplacement en ligne droite vers un point (type 6) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CMoveToController_DeletingDtor(u8 **arg0)` | `0x02019d78` | Destructeur avec suppression du contrôleur de déplacement en ligne droite vers un point (type 6) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CMoveToController_GetParams(s32 arg0)` | `0x02019db0` | Renvoie l’adresse des paramètres (+0x18) du contrôleur de déplacement en ligne droite vers un point (type 6). | sûr, original |
| `void CMoveToController_OnActivate(u8 *arg0)` | `0x02019db8` | Tourne l’acteur vers le point visé, calcule la vitesse et le nombre d’images du trajet (+0x50), puis lance l’animation de marche. | sûr, original |
| `void CMoveToController_Update(Act *o)` | `0x0201a050` | Applique la vitesse jusqu’à l’arrivée, puis arrête l’acteur et envoie le message 0 ; si +0x42 est posé, le téléporte directement au point. | sûr, original |
| `void CMoveToController_SetParams(u8 *arg0, u8 *arg1)` | `0x0201a3b4` | Règle le contrôleur de déplacement en ligne droite vers un point (type 6) : copie point visé (+0x10), distance d’arrêt (+0x1C), vitesse (+0x20), animation (+0x28) et téléportation (+0x2A). | sûr, original |
| `void *CMoveToController_Ctor(void *arg0, void *arg1)` | `0x0201a434` | Constructeur du contrôleur de déplacement en ligne droite vers un point (type 6) : vitesse nulle au départ, puis lecture des paramètres reçus. | sûr, original |
| `void *CMoveToControllerParams_Ctor(void *arg0)` | `0x0201a49c` | Constructeur des paramètres de CMoveToController : distance d’arrêt 10.0 (+0x1C), vitesse 0.3 (+0x20), animation par défaut 0x135 (+0x28), sans téléportation (+0x2A). | sûr |
| `M2C_UNK **CRandomWalkController_Dtor(M2C_UNK **arg0)` | `0x0201a544` | Destructeur du contrôleur de promenade au hasard (type 0xA) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CRandomWalkController_DeletingDtor(u8 **arg0)` | `0x0201a574` | Destructeur avec suppression du contrôleur de promenade au hasard (type 0xA) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CRandomWalkController_GetParams(s32 arg0)` | `0x0201a5ac` | Renvoie l’adresse des paramètres (+0x18) du contrôleur de promenade au hasard (type 0xA). | sûr, original |
| `void CRandomWalkController_Update(Act *o)` | `0x0201a5b4` | Alterne trajets au hasard et pauses de 15 à 115 images ; deux PNJ proches peuvent se mettre à bavarder (message 0x1E, une chance sur 200 environ). | sûr, original |
| `void CRandomWalkController_StartWalk(Act *o)` | `0x0201aad0` | Tire au hasard une direction et une distance autour de l’acteur, puis ajoute un CMoveToController (type 6) vers ce point. | sûr |
| `s32 CRandomWalkController_OnMessage(u8 *arg0, s32 arg1)` | `0x0201ae8c` | Au message 0 (fin de déplacement), fixe une pause de 15 à 115 images et ajoute un contrôleur d’attente ; renvoie toujours 0. | sûr, original |
| `void CRandomWalkController_SetParams(u8 *arg0, u8 *arg1)` | `0x0201af10` | Règle le contrôleur de promenade au hasard (type 0xA) : copie le point (+0x10), la distance d’arrêt (+0x1C), la vitesse (+0x20), les animations selon le personnage (+0x24) et les pauses (+0x25). | sûr, original |
| `void *CRandomWalkController_Ctor(void *arg0, void *arg1)` | `0x0201af88` | Constructeur du contrôleur de promenade au hasard (type 0xA) : mémorise la position de l’acteur (+0x54) pour détecter l’arrêt et démarre après une image. | sûr, original |
| `Obj *CRandomWalkControllerParams_Ctor(Obj *o)` | `0x0201b038` | Constructeur des paramètres de CRandomWalkController : distance d’arrêt 0 (+0x1C), vitesse 0.3 (+0x20), animations selon le personnage (+0x24) et pauses entre les trajets (+0x25). | sûr |
| `s32 CWaypointController_GetParams(s32 arg0)` | `0x0201b0d4` | Renvoie l’adresse des paramètres (+0x18) du contrôleur de trajet par points de passage avec contournement (type 0x1B). | sûr, original |
| `void CWaypointController_Steer(Act *o)` | `0x0201b0dc` | Calcule la vitesse de l’image : vise le prochain point, tourne peu à peu et glisse à 90° le long de l’acteur le plus proche en cas de choc. | sûr |
| `void CWaypointController_Update(Act *o)` | `0x0201be18` | Suit le chemin calculé jusqu’à la cible, lance le script +0x48 à l’arrivée et, si l’acteur est bloqué, le téléporte en fondu ou relance son comportement. | sûr, original |
| `void CWaypointController_SetParams(void *arg0, void *arg1)` | `0x0201c6e4` | Règle le contrôleur de trajet par points de passage avec contournement (type 0x1B) : copie destination (+0x10), acteur visé (+0x1C), acteur déplacé (+0x20), rayon d’arrivée (+0x24), vitesse (+0x28), animation (+0x2C) et options (+0x2E à +0x33). | sûr, original |
| `C *CWaypointController_Ctor(C *self, void *arg1)` | `0x0201c78c` | Constructeur du contrôleur de trajet par points de passage avec contournement (type 0x1B) : déplace son propre acteur si aucun n’est donné et lance l’animation de marche (0x135 = celle du personnage). | sûr, original |
| `void *CWaypointController_DeletingDtor(void *arg0)` | `0x0201c8e0` | Destructeur avec suppression : libère le chemin (+0x60), retire le fondu, rend l’acteur opaque (+0x210 = 0x1F) puis libère le contrôleur. | sûr, original |
| `void *CWaypointController_Dtor(void *arg0)` | `0x0201c978` | Destructeur : libère le chemin (+0x60), retire le fondu en cours sauf si +0x4B, et rend l’acteur opaque (+0x210 = 0x1F). | sûr, original |
| `Obj *CWaypointControllerParams_Ctor(Obj *o)` | `0x0201ca08` | Constructeur des paramètres de CWaypointController : rayon d’arrivée 5.0 (+0x24), vitesse 0.3 (+0x28), animation du personnage (+0x2C), détection de blocage active (+0x32). | sûr |
| `M2C_UNK **CActorFlagController_Dtor(M2C_UNK **arg0)` | `0x0201cad0` | Destructeur du contrôleur qui change les drapeaux d’un acteur (type 0x36) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CActorFlagController_DeletingDtor(u8 **arg0)` | `0x0201cb00` | Destructeur avec suppression du contrôleur qui change les drapeaux d’un acteur (type 0x36) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CActorFlagController_GetParams(s32 arg0)` | `0x0201cb38` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui change les drapeaux d’un acteur (type 0x36). | sûr, original |
| `void CActorFlagController_Update(void *arg0)` | `0x0201cb40` | Pose ou retire le masque +0x2C dans les drapeaux (+4) de l’acteur visé, selon +0x30, puis se termine aussitôt. | sûr, original |
| `void CActorFlagController_SetParams(s32 arg0, s32 arg1)` | `0x0201cb84` | Règle le contrôleur qui change les drapeaux d’un acteur (type 0x36) : copie l’acteur (+0x10), le masque de drapeaux (+0x14) et le sens (+0x18 : 1 = poser, 0 = retirer). | sûr, original |
| `void *CActorFlagController_Ctor(void *arg0, void *arg1)` | `0x0201cbc0` | Constructeur du contrôleur qui change les drapeaux d’un acteur (type 0x36) : par défaut pose un masque nul sur son propre acteur. | sûr, original |
| `void *CActorFlagControllerParams_Ctor(void *arg0)` | `0x0201cc34` | Constructeur des paramètres de CActorFlagController : acteur nul (+0x10), masque nul (+0x14), mode poser (+0x18 = 1). | sûr |
| `M2C_UNK **CAttachObjectController_Dtor(M2C_UNK **arg0)` | `0x0201d1b4` | Destructeur du contrôleur qui met des objets dans les mains d’un acteur (type 0x22) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CAttachObjectController_DeletingDtor(u8 **arg0)` | `0x0201d1e4` | Destructeur avec suppression du contrôleur qui met des objets dans les mains d’un acteur (type 0x22) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CAttachObjectController_GetParams(s32 arg0)` | `0x0201d21c` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui met des objets dans les mains d’un acteur (type 0x22). | sûr, original |
| `void CAttachObjectController_Update(Obj *o)` | `0x0201d224` | Supprime les objets tenus (acteur +0x1C et +0x20), crée ou attache les nouveaux, lance leur animation et parfois leur son, puis se termine. | sûr, original |
| `void CAttachObjectController_SetParams(void *arg0, void *arg1)` | `0x0201d450` | Règle le contrôleur qui met des objets dans les mains d’un acteur (type 0x22) : copie les deux ids d’objet (+0x10, u16), deux objets déjà créés (+0x14), l’animation (+0x1C), la boucle (+0x1E) et le porteur (+0x20). | sûr, original |
| `void *CAttachObjectController_Ctor(void *arg0, void *arg1)` | `0x0201d4bc` | Constructeur du contrôleur qui met des objets dans les mains d’un acteur (type 0x22) : aucun objet (0x14B) ni animation (0x135) ; le porteur est son propre acteur par défaut. | sûr, original |
| `u8 *CAttachObjectControllerParams_Ctor(u8 *arg0)` | `0x0201d56c` | Constructeur des paramètres de CAttachObjectController : deux ids 0x14B = aucun (+0x10), donc les mains sont vidées, et animation 0x135 = aucune (+0x1C). | sûr |
| `void ControllerParams_CopyCtor(void *arg0, void *arg1)` | `0x0201f164` | Constructeur de copie des paramètres de contrôleur de base : animation, octet +2, donnée (+4), rappel de fin (+8) et type (+0xC). | sûr |
| `M2C_UNK **CWaitForController_Dtor(M2C_UNK **arg0)` | `0x02026368` | Destructeur du contrôleur d’attente avec durée, touche ou message (types 8 et 9) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CWaitForController_DeletingDtor(u8 **arg0)` | `0x02026398` | Destructeur avec suppression du contrôleur d’attente avec durée, touche ou message (types 8 et 9) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CWaitForController_GetParams(s32 arg0)` | `0x020263d0` | Renvoie l’adresse des paramètres (+0x18) du contrôleur d’attente avec durée, touche ou message (types 8 et 9). | sûr, original |
| `s32 CWaitForController_OnMessage(void *arg0, s32 arg1)` | `0x020263d8` | Le message 2 met fin à l’attente, sauf pour le type 9 : arrête le regard fixe et envoie le message 5 avec la valeur 1. | sûr, original |
| `void CWaitForController_Update(u8 *arg0)` | `0x02026470` | Répète une animation d’attente et ses variantes, puis termine à la fin de la durée (+0x34) ou sur la touche +0x44 en envoyant le message 5. | sûr, original |
| `void CWaitForController_SetParams(s32 arg0)` | `0x02026890` | Règle le contrôleur d’attente avec durée, touche ou message (types 8 et 9) : délègue la copie des paramètres d’attente à CWaitForControllerParams_Copy. | sûr, original |
| `void *CWaitForController_Ctor(void *arg0, void *arg1, s32 arg2)` | `0x020268a0` | Constructeur du contrôleur d’attente : arg2 non nul donne le type 9, qui ignore le message 2, sinon le type 8. | sûr, original |
| `void *CWaitForControllerParams_Copy(void *arg0, void *arg1)` | `0x020268fc` | Copie un jeu complet de paramètres d’attente (0x48 octets) de arg1 vers arg0 : cible, durée, animations, touches et sons. | sûr |
| `void *CWaitForControllerParams_Ctor(void *arg0)` | `0x020269b4` | Constructeur des paramètres de CWaitForController : durée 100 images (+0x1C, 0 = sans fin), animation 0 (+0x30), variantes aucune (+0x32, +0x34), touche de sortie (+0x2C), sons -1 (+0x3C à +0x44). | sûr |
| `M2C_UNK **CMessageController_Dtor(M2C_UNK **arg0)` | `0x02027578` | Destructeur du contrôleur qui envoie un message à un acteur (type 0x21) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CMessageController_DeletingDtor(u8 **arg0)` | `0x020275a8` | Destructeur avec suppression du contrôleur qui envoie un message à un acteur (type 0x21) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CMessageController_GetParams(s32 arg0)` | `0x020275e0` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui envoie un message à un acteur (type 0x21). | sûr, original |
| `void CMessageController_Update(void *arg0)` | `0x020275e8` | Envoie le message +0x2C avec l’argument +0x30 à l’acteur +0x28, puis se termine aussitôt. | sûr, original |
| `void CMessageController_SetParams(s32 arg0, s32 arg1)` | `0x02027618` | Règle le contrôleur qui envoie un message à un acteur (type 0x21) : copie l’acteur destinataire (+0x10), le numéro de message (+0x14, u16) et son argument (+0x18). | sûr, original |
| `void *CMessageController_Ctor(void *arg0, void *arg1)` | `0x02027654` | Constructeur du contrôleur qui envoie un message à un acteur (type 0x21) : aucun destinataire et message 0x60 par défaut. | sûr, original |
| `void *CMessageControllerParams_Ctor(void *arg0)` | `0x020276c8` | Constructeur des paramètres de CMessageController : destinataire nul (+0x10), message 0x60 (+0x14) et argument nul (+0x18). | sûr |
| `M2C_UNK **CMoneyController_Dtor(M2C_UNK **arg0)` | `0x02027700` | Destructeur du contrôleur qui ajoute ou retire de l’argent (type 0x4A) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CMoneyController_DeletingDtor(u8 **arg0)` | `0x02027730` | Destructeur avec suppression du contrôleur qui ajoute ou retire de l’argent (type 0x4A) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CMoneyController_GetParams(s32 arg0)` | `0x02027768` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui ajoute ou retire de l’argent (type 0x4A). | sûr, original |
| `void CMoneyController_Update(u8 *arg0)` | `0x02027770` | Ajoute +0x28 à l’argent (State +0x2F60, de 0 à 999999) et aux totaux gagné (+0x2F64) ou dépensé (+0x2F68), puis se termine. | sûr, original |
| `void CMoneyController_SetParams(s32 arg0, s32 arg1)` | `0x02027840` | Règle le contrôleur qui ajoute ou retire de l’argent (type 0x4A) : copie le montant en simflouz (+0x10, négatif = dépense) dans le contrôleur (+0x28). | sûr, original |
| `void *CMoneyController_Ctor(void *arg0, void *arg1)` | `0x0202786c` | Constructeur du contrôleur qui ajoute ou retire de l’argent (type 0x4A) : montant nul par défaut. | sûr, original |
| `void *CMoneyControllerParams_Ctor(void *arg0)` | `0x020278d4` | Constructeur des paramètres de CMoneyController : montant nul (+0x10) ; une valeur négative compte comme dépense. | sûr |
| `M2C_UNK **CBlurController_Dtor(M2C_UNK **arg0)` | `0x0202a9c8` | Destructeur du contrôleur qui place un effet entre l’acteur visé et la caméra (type 0x45) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CBlurController_DeletingDtor(u8 **arg0)` | `0x0202a9f8` | Destructeur avec suppression du contrôleur qui place un effet entre l’acteur visé et la caméra (type 0x45) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `void CBlurController_SetParams(u8 *arg0, u8 *arg1)` | `0x0202ace0` | Copie les paramètres du flou : acteur cible (+0x10), décalage x, y, z (+0x14 à +0x1C) et distance vers la caméra (+0x20). | sûr, original |
| `void *CBlurControllerParams_Ctor(u8 *arg0)` | `0x0202ad94` | Prépare les paramètres du contrôleur 69 (flou) : aucune cible, décalage nul et distance vers la caméra de 6.0 (0x6000). | sûr |
| `s8 *Waypoint_FindShortestPath(Graph *g, s32 dst, s32 src)` | `0x0205347c` | Calcule par Dijkstra le chemin le plus court entre les points arg2 et arg1 du graphe arg0 (32 points, 6 voisins) ; renvoie la liste, -1 en fin. | sûr |
| `s8 *Waypoint_FindPath(Graph *g, const Vec3 *to, const Vec3 *from)` | `0x020536e4` | Cherche un chemin de from (arg2) à to (arg1) dans le graphe arg0 : ajoute deux points provisoires reliés aux 4 voisins visibles, puis Dijkstra. Renvoie la liste, ou 0 si la ligne droite est libre. | sûr |
| `void Waypoint_GetPosition(u8 *arg0, u32 arg1, s32 *arg2)` | `0x02053cac` | Copie dans arg2 la position (3 nombres à virgule fixe) du point numéro arg1 du graphe arg0 ; ne fait rien si le numéro dépasse le nombre de points (+0x80). | sûr |
| `void Waypoint_GetRadius(s32 *arg0, void *arg1, u32 arg2)` | `0x02053cf0` | Écrit dans arg0 la valeur +0xC du point arg2 du graphe arg1, probablement son rayon d'arrivée (0x1000 par défaut) ; -1,0 si le numéro est invalide. | probable |
| `void Waypoint_ResolveLinks(Graph *g)` | `0x02053d14` | Après le chargement d'une salle, relie chaque point à ses voisins : convertit les 4 ids (+0x42) en pointeurs (+0x10) et calcule la distance au carré (+0x28). | sûr |
| `s32 Waypoint_AddFromRecord(u8 *arg0, s32 unused, s32 arg2)` | `0x02053e38` | Ajoute au graphe de la salle (World+0x6C) un point décrit par arg0 : position s16 x, y, z, rayon en +8, ids des 4 voisins en +0xA ; arg2 = id du point. | sûr |
| `void Waypoint_Clear(u8 *arg0)` | `0x02053f74` | Libère tous les points de passage du graphe arg0 (32 pointeurs au plus) et remet leur nombre (+0x80) à zéro ; utilisée au changement de salle. | sûr |

### itcm

ITCM (mémoire rapide), toujours chargé, 23 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `u16 CControllerManager_CountSubtree(void *t, Node *n)` | `0x01ff8e0c` | Compte récursivement les nœuds d'une branche de l'arbre des contrôleurs à partir du nœud reçu (suivant en +8, enfant en +0xC) et renvoie le total sur 16 bits. | sûr |
| `void CControllerManager_CountNodes(void)` | `0x01ff90e8` | Renvoie le nombre total de contrôleurs de l'arbre en comptant depuis la tête (+4) du gestionnaire. | sûr, original |
| `s32 CControllerManager_UpdateController(u8 *arg0, VA *arg1)` | `0x01ff90f4` | Active le contrôleur si besoin, appelle Update, puis tue ses enfants et le désactive s'il est fini (+0x13) ou tué (+0x12 bit 0) ; renvoie 1 s'il vit encore. | sûr |
| `void *CControllerManager_FindSibling(void *arg0, void *arg1, int arg2, int arg3)` | `0x01ff921c` | Cherche à partir du nœud arg1 le prochain nœud dont le contrôleur a pour parent (+0xC) arg2 ; arg3 choisit le sens du parcours. | probable |
| `void CControllerManager_UpdateBranch(void *arg0, s32 *arg1)` | `0x01ff92a8` | Met à jour récursivement une branche de contrôleurs en partant du dernier frère, enfants compris. | sûr |
| `Node *CControllerManager_ClimbToNext(void *t, Node *root, Node *n)` | `0x01ff9394` | Remonte récursivement les parents d'un nœud jusqu'au prochain nœud non encore parcouru ; renvoie 0 une fois la racine atteinte. | probable |
| `Node *CControllerManager_NextNode(void *t, Node *root, Node *n, s32 key)` | `0x01ff9620` | Donne le nœud suivant de l'arbre des contrôleurs lors d'un parcours complet : enfant, frère, puis remontée vers les parents ; 0 à la fin. | sûr |
| `s32 CControllerManager_IsDescendant(void *arg0, N *n, N *t)` | `0x01ff96c8` | Suit les parents (+0xC) du contrôleur arg1 et renvoie vrai si le contrôleur arg2 figure parmi ses ancêtres. | sûr |
| `void *CControllerManager_FindNode(u8 *arg0, s32 arg1)` | `0x01ff9860` | Parcourt l'arbre et renvoie le nœud qui contient le contrôleur donné, ou 0 ; malgré son nom, c'est une simple recherche de nœud. | sûr, original |
| `void *CControllerManager_PurgeFrom(VB *arg0, s32 arg1, VB **arg2)` | `0x01ff98c0` | Parcourt récursivement une branche et retire puis détruit chaque contrôleur marqué à tuer (+0x12 bit 0), après avoir appelé OnDeactivate. | sûr |
| `void CControllerManager_PurgeKilled(u8 *arg0)` | `0x01ff9aa0` | Retire et détruit tous les contrôleurs marqués à tuer dans l'arbre entier, en partant de la tête (+4). | sûr |
| `void *CControllerManager_CreateController(void *arg0, u32 arg1, s32 arg2, s32 arg3)` | `0x01ff9ad0` | Fabrique de contrôleurs : arg1 = type de 0 à 75, alloue la classe correspondante (0x28 à 0xA4 octets) avec ses paramètres ; renvoie 0 pour le type 0. | sûr |
| `void CControllerManager_SetOwner(void *arg0, s32 arg1)` | `0x01ffab70` | Enregistre dans +0x4C l'acteur propriétaire du gestionnaire de contrôleurs. | sûr |
| `s32 CControllerManager_GetPrev(void)` | `0x01ffab78` | Version de base qui renvoie toujours 0 : le gestionnaire ne fournit pas de nœud précédent. | sûr, original |
| `s32 CControllerManager_GetNext(void *arg0, s32 arg1, s32 arg2)` | `0x01ffab80` | Renvoie le nœud qui suit arg1 dans l'arbre des contrôleurs ; si arg2 n'est pas nul, repart de la tête (+4) une fois la fin atteinte. | sûr, original |
| `void CControllerManager_KillByType(u8 *arg0, u16 arg1, s32 arg2)` | `0x01ffabc8` | Marque à tuer le contrôleur du type arg1 s'il existe ; arg2 non nul tue aussi tous ses enfants. | sûr |
| `void CControllerManager_KillChildren(Tree *t, Node *parent)` | `0x01ffac40` | Marque à tuer (+0x12 bit 0) tous les contrôleurs qui descendent du contrôleur donné, sans toucher à celui-ci. | sûr |
| `void CControllerManager_Clear(void *arg0)` | `0x01ffaddc` | Vide l'arbre : détruit tous les contrôleurs du gestionnaire et remet à zéro la tête et le nœud courant. | sûr, original |
| `void CControllerManager_Update(void *arg0)` | `0x01ffae48` | Mise à jour par image : fait tourner tout l'arbre des contrôleurs de l'acteur, puis détruit ceux qui sont marqués à tuer. | sûr |
| `Item *CControllerManager_FindByType(List *list, s32 id, s32 arg2)` | `0x01ffae94` | Cherche un contrôleur vivant par type (arg1 comparé à +0x10), éventuellement sous le parent arg2 ; renvoie le contrôleur ou 0. | sûr |
| `u8 CControllerManager_HasController(void)` | `0x01ffaf28` | Renvoie vrai si un contrôleur vivant du type demandé est présent dans l'arbre de l'acteur. | sûr |
| `u8 CControllerManager_IsControllerActive(void)` | `0x01ffaf60` | Cherche un contrôleur par type et renvoie son indicateur actif (+0x15), ou 0 s'il est absent. | sûr |
| `S CControllerManager_GetControllerStatus(void *a, u32 b, void *c)` | `0x01ffaf98` | Renvoie deux octets pour un type de contrôleur : présent dans l'arbre, puis actif (+0x15). | sûr |
