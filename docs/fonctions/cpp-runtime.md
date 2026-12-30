# Bibliothèque C, C++ et démarrage

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Fonctions du compilateur CodeWarrior : bibliothèque C (`memset`, `sprintf`...), calcul sur les réels, exceptions C++, et préparation des objets globaux (`__sinit_...`). S'y ajoutent des destructeurs et relais écrits par le compilateur.

### Pour un mod

- Rien à accrocher ici, sauf pour observer. `sprintf` sert à lire les textes que le jeu fabrique.
- Quelques fonctions gardent un nom commençant par `_Z` : c'est leur vrai nom, tel que le compilateur C++ l'écrit.

## Toutes les fonctions

428 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [itcm](#itcm), [ov000](#ov000), [ov006](#ov006), [ov008](#ov008), [ov009](#ov009), [ov013](#ov013).

### main

Module principal, toujours chargé, 420 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void Entry(void)` | `0x02000800` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void do_autoload(void)` | `0x020009b8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void AutoloadCallback(void)` | `0x02000a10` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void init_cp15(void)` | `0x02000a14` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void main(void)` | `0x02000b20` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `M2C_UNK **CPirateCards_DeletingDtor(M2C_UNK **arg0)` | `0x0200a674` | Détruit le jeu de cartes des pirates (trois listes de cartes, pointeur gPirateCards (0x02139250)) et libère sa mémoire. | sûr, original |
| `M2C_UNK **CPirateCards_Dtor(M2C_UNK **arg0)` | `0x0200a6d0` | Détruit le jeu de cartes des pirates sans libérer l'objet : listes +0x24, +0x58, +0x8C et pointeur global gPirateCards (0x02139250). | sûr, original |
| `CInteractableTestPickup_DeletingDtor_Thunk` | `0x02014e3c` | Relais C++ : recule le pointeur de 0x20 (base IPocketable) puis appelle le destructeur avec suppression de CInteractableTestPickup. | sûr, original |
| `CInteractableTestPickup_Dtor_Thunk` | `0x02014e4c` | Relais C++ : recule le pointeur de 0x20 (base IPocketable) puis appelle le destructeur de CInteractableTestPickup. | sûr, original |
| `Func0203d3a4Obj *Bg_StateCtor(Func0203d3a4Obj *g)` | `0x0203d3a4` | Constructeur statique de l'état des fonds : met à zéro les positions des quatre calques d'un écran. | sûr |
| `s32 Palette_AnimationListCtor(s32 arg0)` | `0x0203f544` | Constructeur statique d'une liste d'animations de palette, simple appel au constructeur de CListManager. | sûr |
| `void Palette_AnimationListsDtor(void)` | `0x0203f930` | Destructeur statique des deux listes d'animations de palette, une par écran. | sûr |
| `s32 Palette_AnimationListDtor(s32 arg0)` | `0x0203f954` | Destructeur d'une liste d'animations de palette, simple appel au destructeur de CListManager. | sûr |
| `s32 RomBin_TreeErase(Func02042fecObj *arg0, void *arg1)` | `0x02042fec` | Retire la clé arg1 de l'arbre std::map du cache rom.bin et renvoie 1 si elle était présente. | sûr |
| `s32 RomBin_TreeGetRoot(Func020430dcObj *arg0)` | `0x020430dc` | Renvoie le nœud racine (+4) de l'arbre std::map du cache rom.bin. | sûr |
| `s32 RomBin_TreeKeyLess(s32 arg0, u16 *arg1, u16 *arg2)` | `0x020430e4` | Comparateur std::less des clés de l'arbre du cache rom.bin : renvoie 1 si le premier id u16 est plus petit. | sûr |
| `void RomBin_TreeNextForErase(u32 **arg0)` | `0x020430fc` | Renvoie le nœud suivant de l'arbre du cache rom.bin, copie de RomBin_TreeNext utilisée par le retrait. | sûr |
| `s32 RomBin_TreeGetHeader(s32 arg0)` | `0x02043168` | Accesseur interne de l'arbre std::map du cache rom.bin : renvoie l'adresse de son nœud d'en-tête (+4). | sûr |
| `void RomBin_TreeDestroyValue(void)` | `0x02043170` | Destructeur vide de la valeur d'un nœud de l'arbre du cache rom.bin. | sûr |
| `void RomBin_TreeFreeNode(s32 arg0, M2C_UNK arg1)` | `0x02043174` | Libère la mémoire d'un nœud de l'arbre std::map du cache rom.bin. | sûr |
| `void RomBin_TreeGetSizeRef(void)` | `0x02043184` | Accesseur interne : renvoie son argument, l'adresse du nombre d'éléments (+0) de l'arbre du cache rom.bin. | sûr |
| `s32 RomBin_TreeGetNodeAllocator(s32 arg0)` | `0x02043188` | Accesseur interne de l'arbre du cache rom.bin : renvoie l'allocateur de nœuds. | sûr |
| `void RomBin_TreeGetValueAllocator(void)` | `0x02043190` | Accesseur interne de l'arbre du cache rom.bin : renvoie l'allocateur de valeurs. | sûr |
| `s32 RomBin_TreeGetComparator(s32 arg0)` | `0x02043194` | Accesseur interne de l'arbre du cache rom.bin : renvoie le comparateur des clés. | sûr |
| `u8 *RomBin_TreeGetOrInsert(void *m, u16 *key)` | `0x0204319c` | Opérateur [] du std::map du cache rom.bin : renvoie l'entrée de l'id demandé, créée vide si elle manque. | sûr |
| `void RomBin_TreeFind(Func02043230Node **arg0, Func02043230Tree *arg1, u16 *arg2)` | `0x02043230` | Cherche un id de fichier dans l'arbre du cache rom.bin et renvoie son nœud, ou la fin. | sûr |
| `void RomBin_TreeNext(u32 **arg0)` | `0x0204328c` | Avance un itérateur vers le nœud suivant, dans l'ordre des ids, de l'arbre du cache rom.bin. | sûr |
| `void RomBin_TreeEraseAt(void *arg0, M2C_UNK *volatile arg1, ...)` | `0x020432f8` | Retire de l'arbre du cache rom.bin le nœud désigné par un itérateur et libère sa mémoire. | sûr |
| `void *RomBin_TreeLowerBound(s32 arg0, u16 *arg1, void *arg2, void *arg3)` | `0x020433b8` | Renvoie le premier nœud de l'arbre du cache rom.bin dont l'id n'est pas inférieur à la clé. | sûr |
| `Node020433e8 **RomBin_TreeFindInsertPosition(Tree020433e8 *tree, u16 *key, Node020433e8 **found, u8 *goLeft, u8 *leftmost)` | `0x020433e8` | Cherche dans l'arbre du cache rom.bin le parent et le côté où insérer une nouvelle clé. | sûr |
| `void RomBin_TreeEraseRebalance(Func0204345cNode *z, Func0204345cNode *root)` | `0x0204345c` | Détache un nœud de l'arbre rouge-noir du cache rom.bin puis le rééquilibre (bit 0 du parent = rouge). | sûr |
| `void *RomBin_TreeInsertNode(s32 *arg0, s32 *arg1, s32 arg2, s32 arg3, u16 *arg4)` | `0x02043934` | Alloue et insère un nœud dans l'arbre du cache rom.bin ; erreurs « tree::insert length error » et « Memory allocation failure ». | sûr |
| `void RomBin_TreeInsertRebalance(Func02043a44Node *n, void *root)` | `0x02043a44` | Rééquilibre l'arbre rouge-noir du cache rom.bin après l'insertion d'un nœud. | sûr |
| `void RomBin_TreeRotateLeft(void *arg0, void **arg1)` | `0x02043c48` | Effectue une rotation à gauche autour d'un nœud de l'arbre rouge-noir du cache rom.bin. | sûr |
| `void RomBin_TreeRotateRight(void *arg0, void **arg1)` | `0x02043cc0` | Effectue une rotation à droite autour d'un nœud de l'arbre rouge-noir du cache rom.bin. | sûr |
| `void RomBin_TreeGetEnd(void)` | `0x02044374` | Accesseur interne de l'arbre du cache rom.bin : renvoie son argument, l'itérateur de fin. | sûr |
| `void Fx_EmptyCtor(void)` | `0x02047b94` | Constructeur vide d'un nombre à virgule fixe, ne fait rien. | sûr |
| `void Vec2_ZeroCtor(void *arg0)` | `0x02047b98` | Constructeur d'un vecteur 2D : met x et y à zéro. | sûr |
| `s32 Light_ListDtor(s32 arg0)` | `0x0204c0bc` | Destructeur statique de la liste des lumières, simple appel au destructeur de CListManager. | sûr |
| `void Time_DateTimeDtor(void)` | `0x0204d264` | Destructeur vide de la structure date et heure, ne fait rien. | sûr |
| `void ScriptSet_EntryDtor(void)` | `0x02052370` | Destructeur vide des entrées de 12 octets d'un jeu de scripts de salle. | sûr |
| `void ScriptSet_EntryCtor(void *arg0)` | `0x02052374` | Constructeur d'une entrée de 12 octets d'un jeu de scripts : deux pointeurs et un type à zéro. | sûr |
| `void CameraPath_Dtor(void)` | `0x020523a0` | Destructeur vide d'un trajet de caméra de salle. | sûr |
| `void CameraPath_Ctor(void *arg0)` | `0x020523a4` | Constructeur d'un trajet de caméra de salle : pointeur des points et nombre à zéro. | sûr |
| `void ScriptSet_DataEntryDtor(void)` | `0x020523b4` | Destructeur vide d'une entrée de données (+0xC) d'un jeu de scripts de salle. | sûr |
| `void ScriptSet_DataEntryCtor(void *arg0)` | `0x020523b8` | Constructeur d'une entrée de données (+0xC) d'un jeu de scripts : pointeur et type à zéro. | sûr |
| `void ScriptSet_ScriptDtor(void)` | `0x020523c8` | Destructeur vide d'une entrée de script (octets de commandes et paramètres). | sûr |
| `void ScriptSet_ScriptCtor(void *arg0)` | `0x020523cc` | Constructeur d'une entrée de script : pointeurs vers les commandes et les paramètres à zéro. | sûr |
| `void ScriptGroup_EntryCtor(void *arg0)` | `0x020524f8` | Constructeur d'une place de groupe d'apparition : acteur et fiche à zéro. | sûr |
| `void ScriptGroup_Dtor(void)` | `0x02052508` | Destructeur vide d'un groupe d'apparition de salle, ne fait rien. | sûr |
| `void ScriptGroup_Ctor(void *arg0)` | `0x0205250c` | Constructeur d'un groupe d'apparition de salle : aucune place, nombre à zéro. | sûr |
| `void ScriptSet_Dtor(void)` | `0x02052bcc` | Destructeur vide d'un jeu de scripts de salle, ne fait rien. | sûr |
| `void ScriptSet_Ctor(void *arg0)` | `0x02052bd0` | Constructeur d'un jeu de scripts de salle (0x24 octets) : tables, nombres et drapeaux de départ à zéro. | sûr |
| `void RoomScripts_EntranceCtor(s32 *arg0)` | `0x020530ec` | Constructeur d'un pointeur d'entrée de salle : le met simplement à zéro. | sûr |
| `s32 IVBlankProcess_ListDtor(s32 arg0)` | `0x02053464` | Destructeur statique de la liste des processus de VBlank, simple appel au destructeur de CListManager. | sûr |
| `void *GPMenu_CCore_DeletingDtor(void *arg0)` | `0x0206675c` | Détruit le menu principal de l'écran tactile, retire son traitement VBlank (+0x24) et libère la mémoire. | sûr, original |
| `void *GPMenu_CCore_Dtor(void *arg0)` | `0x020667a4` | Détruit le menu principal de l'écran tactile et retire son traitement VBlank (+0x24), sans libérer l'objet. | sûr, original |
| `M2C_UNK **GPMenu_IGPTab_DeletingDtor(M2C_UNK **arg0)` | `0x02067cb0` | Détruit la partie commune d'un onglet du menu tactile et libère sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CTab_Dtor(M2C_UNK **arg0)` | `0x02068e14` | Détruit un bouton d'onglet du menu tactile sans libérer sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CTab_DeletingDtor(M2C_UNK **arg0)` | `0x02068e38` | Détruit un bouton d'onglet du menu tactile et libère sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CCellPhoneButton_Dtor(M2C_UNK **arg0)` | `0x02068e64` | Détruit le bouton du téléphone du menu tactile sans libérer sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CCellPhoneButton_DeletingDtor(M2C_UNK **arg0)` | `0x02068e88` | Détruit le bouton du téléphone du menu tactile et libère sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CRatarangButton_Dtor(M2C_UNK **arg0)` | `0x02068eb4` | Détruit le bouton Ratarang du menu tactile sans libérer sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CRatarangButton_DeletingDtor(M2C_UNK **arg0)` | `0x02068ed8` | Détruit le bouton Ratarang du menu tactile et libère sa mémoire. | sûr, original |
| `void GPMenu_IGPTab_Dtor(M2C_UNK **arg0)` | `0x02068f04` | Destructeur de la partie commune des onglets du menu tactile : remet seulement la table virtuelle. | sûr, original |
| `GPMenu_CCore_DeletingDtor_Thunk` | `0x02069138` | Adaptateur du compilateur : ramène le pointeur de la base VBlank (+0x24) au menu puis appelle GPMenu_CCore_DeletingDtor. | sûr, original |
| `GPMenu_CCore_OnVBlank_Thunk` | `0x02069148` | Adaptateur du compilateur : ramène le pointeur de la base VBlank (+0x24) au menu puis appelle GPMenu_CCore_OnVBlank. | sûr, original |
| `GPMenu_CCore_Dtor_Thunk` | `0x02069158` | Adaptateur du compilateur : ramène le pointeur de la base VBlank (+0x24) au menu puis appelle GPMenu_CCore_Dtor. | sûr, original |
| `M2C_UNK **GPMenu_CTabInteract_Dtor(M2C_UNK **arg0)` | `0x02069168` | Détruit l'onglet Interagir et ses deux listes de cibles (+0x298 et +0x2CC), sans libérer l'objet. | sûr, original |
| `M2C_UNK **GPMenu_CTabInteract_DeletingDtor(M2C_UNK **arg0)` | `0x020691a4` | Détruit l'onglet Interagir et ses deux listes de cibles (+0x298 et +0x2CC), puis libère la mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CInteractSelector_DeletingDtor(M2C_UNK **arg0)` | `0x0206b684` | Détruit un bouton d'action de l'onglet Interagir et libère sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CInteractSelector_Dtor(M2C_UNK **arg0)` | `0x0206bb88` | Détruit un bouton d'action de l'onglet Interagir sans libérer sa mémoire. | sûr, original |
| `void *GPMenu_CTargetSelector_Dtor(u8 *arg0)` | `0x0206bbac` | Détruit une icône de cible et rend son numéro à la file de 9 numéros de l'onglet (+0x18). | sûr, original |
| `void *GPMenu_CTargetSelector_DeletingDtor(u8 *arg0)` | `0x0206bdb0` | Détruit une icône de cible, rend son numéro à la file de l'onglet et libère sa mémoire. | sûr, original |
| `void GPMenu_CTabPockets_Dtor(M2C_UNK **arg0)` | `0x0206bf98` | Détruit l'onglet Poches sans libérer sa mémoire ; remet seulement les tables virtuelles. | sûr, original |
| `M2C_UNK **GPMenu_CTabPockets_DeletingDtor(M2C_UNK **arg0)` | `0x0206bfb4` | Détruit l'onglet Poches et libère sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CPocketButton_Dtor(M2C_UNK **arg0)` | `0x0206bfe4` | Détruit le bouton d'un objet de poche sans libérer sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CActionButton_Dtor(M2C_UNK **arg0)` | `0x0206c008` | Détruit un des deux boutons d'action de l'onglet Poches sans libérer sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CActionButton_DeletingDtor(M2C_UNK **arg0)` | `0x0206c02c` | Détruit un des deux boutons d'action de l'onglet Poches et libère sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CToolButton_Dtor(M2C_UNK **arg0)` | `0x0206c058` | Détruit le bouton d'un outil de l'onglet Poches sans libérer sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CPocketButton_DeletingDtor(M2C_UNK **arg0)` | `0x0206c07c` | Détruit le bouton d'un objet de poche et libère sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CToolButton_DeletingDtor(M2C_UNK **arg0)` | `0x0206c0a8` | Détruit le bouton d'un outil de l'onglet Poches et libère sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CCountableButton_Dtor(M2C_UNK **arg0)` | `0x0206e3d0` | Détruit le bouton d'un objet compté de l'onglet Poches sans libérer sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CCountableButton_DeletingDtor(M2C_UNK **arg0)` | `0x0206e3f4` | Détruit le bouton d'un objet compté de l'onglet Poches et libère sa mémoire. | sûr, original |
| `void GPMenu_CTabGoals_Dtor(M2C_UNK **arg0)` | `0x0206e448` | Détruit l'onglet Objectifs sans libérer sa mémoire ; remet seulement les tables virtuelles. | sûr, original |
| `M2C_UNK **GPMenu_CTabGoals_DeletingDtor(M2C_UNK **arg0)` | `0x0206e464` | Détruit l'onglet Objectifs et libère sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CArrowButton_Dtor(M2C_UNK **arg0)` | `0x0206e494` | Détruit une flèche de défilement de l'onglet Objectifs sans libérer sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CArrowButton_DeletingDtor(M2C_UNK **arg0)` | `0x0206e4b8` | Détruit une flèche de défilement de l'onglet Objectifs et libère sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CListButton_Dtor(M2C_UNK **arg0)` | `0x0206fa98` | Détruit la zone tactile de la liste des objectifs sans libérer sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CListButton_DeletingDtor(M2C_UNK **arg0)` | `0x0206fabc` | Détruit la zone tactile de la liste des objectifs et libère sa mémoire. | sûr, original |
| `void GPMenu_CTabRelations_Dtor(M2C_UNK **arg0)` | `0x0206fb5c` | Détruit l'onglet Relations sans libérer sa mémoire ; remet seulement les tables virtuelles. | sûr, original |
| `M2C_UNK **GPMenu_CTabRelations_DeletingDtor(M2C_UNK **arg0)` | `0x0206fb78` | Détruit l'onglet Relations et libère sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CButtonArrow_Dtor(M2C_UNK **arg0)` | `0x0206fba8` | Détruit une flèche de l'onglet Relations sans libérer sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CButtonArrow_DeletingDtor(M2C_UNK **arg0)` | `0x0206fbcc` | Détruit une flèche de l'onglet Relations et libère sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CNPCButton_DeletingDtor(M2C_UNK **arg0)` | `0x020702bc` | Détruit le bouton portrait d'un personnage et libère sa mémoire. | sûr, original |
| `M2C_UNK **GPMenu_CNPCButton_Dtor(M2C_UNK **arg0)` | `0x020708e8` | Détruit le bouton portrait d'un personnage sans libérer sa mémoire. | sûr, original |
| `void GPMenu_CTabOptions_Dtor(M2C_UNK **arg0)` | `0x02070968` | Détruit l'onglet Options sans libérer sa mémoire ; remet seulement les tables virtuelles. | sûr, original |
| `M2C_UNK **GPMenu_CTabOptions_DeletingDtor(M2C_UNK **arg0)` | `0x02070984` | Détruit l'onglet Options et libère sa mémoire. | sûr, original |
| `void *GPMenu_CSoundSlider_Dtor(void *arg0)` | `0x020709b4` | Détruit un curseur de volume et son sprite de poignée (+0xB0), sans libérer l'objet. | sûr, original |
| `void *GPMenu_CSoundSlider_DeletingDtor(void *arg0)` | `0x020709f4` | Détruit un curseur de volume et son sprite de poignée (+0xB0), puis libère la mémoire. | sûr, original |
| `M2C_UNK **IHBlankEffect_Dtor(M2C_UNK **arg0)` | `0x020714ac` | Destructeur de la base des effets ligne par ligne : retire son traitement VBlank sans libérer l'objet. | sûr, original |
| `M2C_UNK **IHBlankEffect_DeletingDtor(M2C_UNK **arg0)` | `0x020714d0` | Destructeur de la base des effets ligne par ligne : retire son traitement VBlank et libère la mémoire. | sûr, original |
| `void CInteractObjectMenu_Dtor(M2C_UNK **arg0)` | `0x020751ac` | Détruit le menu 15 d'interaction avec un objet, sans libérer sa mémoire. | sûr, original |
| `M2C_UNK **CInteractObjectMenu_DeletingDtor(M2C_UNK **arg0)` | `0x020751c8` | Détruit le menu 15 d'interaction avec un objet et libère sa mémoire. | sûr, original |
| `M2C_UNK **CMap_Dtor(M2C_UNK **arg0)` | `0x02075d7c` | Détruit le menu 2 (exploration d'une salle) et son affichage +0x24, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CMap_DeletingDtor(M2C_UNK **arg0)` | `0x02075db0` | Détruit le menu 2 (exploration d'une salle), son affichage +0x24, puis libère la mémoire. | sûr, original |
| `CInteractableChair_DeletingDtor_Thunk` | `0x0208d2d8` | Relais C++ : recule le pointeur de 0x20 (base IPocketable) puis appelle le destructeur avec libération de CInteractableChair. | sûr, original |
| `CInteractableChair_Dtor_Thunk` | `0x0208d2e8` | Relais C++ : recule le pointeur de 0x20 (base IPocketable) puis appelle le destructeur complet de CInteractableChair. | sûr, original |
| `CInteractableArcade_DeletingDtor_Thunk` | `0x0208e214` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableArcade. | sûr, original |
| `CInteractableArcade_Dtor_Thunk` | `0x0208e224` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableArcade. | sûr, original |
| `CInteractableBed_DeletingDtor_Thunk` | `0x0208e6d0` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableBed. | sûr, original |
| `CInteractableBed_Dtor_Thunk` | `0x0208e6e0` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableBed. | sûr, original |
| `CInteractableBunyip_DeletingDtor_Thunk` | `0x0208f304` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableBunyip. | sûr, original |
| `CInteractableBunyip_Dtor_Thunk` | `0x0208f314` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableBunyip. | sûr, original |
| `CInteractableBubbler_DeletingDtor_Thunk` | `0x0208f69c` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableBubbler. | sûr, original |
| `CInteractableBubbler_Dtor_Thunk` | `0x0208f6ac` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableBubbler. | sûr, original |
| `CInteractableCellphone_DeletingDtor_Thunk` | `0x0208fa38` | Relais C++ : recule le pointeur de 0x20 (base IPocketable) puis appelle le destructeur avec libération de CInteractableCellphone. | sûr, original |
| `CInteractableCellphone_Dtor_Thunk` | `0x0208fa48` | Relais C++ : recule le pointeur de 0x20 (base IPocketable) puis appelle le destructeur complet de CInteractableCellphone. | sûr, original |
| `CInteractableComputer_DeletingDtor_Thunk` | `0x0208fd24` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableComputer. | sûr, original |
| `CInteractableComputer_Dtor_Thunk` | `0x0208fd34` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableComputer. | sûr, original |
| `CInteractableDanceMachine_DeletingDtor_Thunk` | `0x02090df4` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableDanceMachine. | sûr, original |
| `CInteractableDanceMachine_Dtor_Thunk` | `0x02090e04` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableDanceMachine. | sûr, original |
| `CInteractableDanishDresser_DeletingDtor_Thunk` | `0x02090f90` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableDanishDresser. | sûr, original |
| `CInteractableDanishDresser_Dtor_Thunk` | `0x02090fa0` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableDanishDresser. | sûr, original |
| `CInteractableDecorative_DeletingDtor_Thunk` | `0x0209116c` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableDecorative. | sûr, original |
| `CInteractableDecorative_Dtor_Thunk` | `0x0209117c` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableDecorative. | sûr, original |
| `CInteractableFridge_DeletingDtor_Thunk` | `0x02092adc` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableFridge. | sûr, original |
| `CInteractableFridge_Dtor_Thunk` | `0x02092aec` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableFridge. | sûr, original |
| `CInteractableCouch_DeletingDtor_Thunk` | `0x020946bc` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableCouch. | sûr, original |
| `CInteractableCouch_Dtor_Thunk` | `0x020946cc` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableCouch. | sûr, original |
| `CInteractableModBed_DeletingDtor_Thunk` | `0x02094c18` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableModBed. | sûr, original |
| `CInteractableModBed_Dtor_Thunk` | `0x02094c28` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableModBed. | sûr, original |
| `CInteractableMoneyMachine_DeletingDtor_Thunk` | `0x020950f8` | Relais C++ : recule le pointeur de 0x20 (base IPocketable) puis appelle le destructeur avec libération de CInteractableMoneyMachine. | sûr, original |
| `CInteractableMoneyMachine_Dtor_Thunk` | `0x02095108` | Relais C++ : recule le pointeur de 0x20 (base IPocketable) puis appelle le destructeur complet de CInteractableMoneyMachine. | sûr, original |
| `CInteractableSarco_DeletingDtor_Thunk` | `0x02096f44` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableSarco. | sûr, original |
| `CInteractableSarco_Dtor_Thunk` | `0x02096f54` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableSarco. | sûr, original |
| `CInteractableSink_DeletingDtor_Thunk` | `0x020970c8` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableSink. | sûr, original |
| `CInteractableSink_Dtor_Thunk` | `0x020970d8` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableSink. | sûr, original |
| `CInteractableShower_DeletingDtor_Thunk` | `0x02098e6c` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableShower. | sûr, original |
| `CInteractableShower_Dtor_Thunk` | `0x02098e7c` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableShower. | sûr, original |
| `CInteractableSkyDive_DeletingDtor_Thunk` | `0x0209937c` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableSkyDive. | sûr, original |
| `CInteractableSkyDive_Dtor_Thunk` | `0x0209938c` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableSkyDive. | sûr, original |
| `CInteractableSlotMachine_DeletingDtor_Thunk` | `0x020995f0` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableSlotMachine. | sûr, original |
| `CInteractableSlotMachine_Dtor_Thunk` | `0x02099600` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableSlotMachine. | sûr, original |
| `CInteractableToilet_DeletingDtor_Thunk` | `0x02099bb4` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableToilet. | sûr, original |
| `CInteractableToilet_Dtor_Thunk` | `0x02099bc4` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableToilet. | sûr, original |
| `CInteractableTrash_DeletingDtor_Thunk` | `0x02099db8` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableTrash. | sûr, original |
| `CInteractableTrash_Dtor_Thunk` | `0x02099dc8` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableTrash. | sûr, original |
| `CInteractableTreadmill_DeletingDtor_Thunk` | `0x0209a130` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableTreadmill. | sûr, original |
| `CInteractableTreadmill_Dtor_Thunk` | `0x0209a140` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableTreadmill. | sûr, original |
| `CInteractableTV_DeletingDtor_Thunk` | `0x0209aa1c` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableTV. | sûr, original |
| `CInteractableTV_Dtor_Thunk` | `0x0209aa2c` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableTV. | sûr, original |
| `CInteractableXamStereo_DeletingDtor_Thunk` | `0x0209aeb0` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableXamStereo. | sûr, original |
| `CInteractableXamStereo_Dtor_Thunk` | `0x0209aec0` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableXamStereo. | sûr, original |
| `CInteractableZoltron_DeletingDtor_Thunk` | `0x0209b0cc` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur avec libération de CInteractableZoltron. | sûr, original |
| `CInteractableZoltron_Dtor_Thunk` | `0x0209b0dc` | Relais C++ : recule le pointeur de 0x4C (base IPocketable) puis appelle le destructeur complet de CInteractableZoltron. | sûr, original |
| `CArtGallery_DeletingDtor_Thunk` | `0x0209e6e4` | Adaptateur de pointeur : recule de 0x24 octets, de la partie IVBlankProcess à l'objet, puis appelle CArtGallery_DeletingDtor. | sûr, original |
| `CArtGallery_OnVBlank_Thunk` | `0x0209e6f4` | Adaptateur de pointeur : recule de 0x24 octets, de la partie IVBlankProcess à l'objet, puis appelle CArtGallery_OnVBlank. | sûr, original |
| `CArtGallery_Dtor_Thunk` | `0x0209e704` | Adaptateur de pointeur : recule de 0x24 octets, de la partie IVBlankProcess à l'objet, puis appelle CArtGallery_Dtor. | sûr, original |
| `CMusicSaveMenu_OnPopupResult_Thunk` | `0x020ad948` | Adaptateur de pointeur : recule de 0x24 octets jusqu'à l'objet complet, puis appelle CMusicSaveMenu_OnPopupResult. | sûr, original |
| `void WHi_MeasureChannel(M2C_UNK arg0, M2C_UNK arg1)` | `0x020c5f00` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `M2C_UNK *WH_GetWMErrCodeName(s32 arg0)` | `0x020c8cc4` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `void HostList_PushBackGrow(struct Vec *a, void *b, struct Alloc unused)` | `0x020c8cf8` | Ajoute un élément à la liste des hôtes sans fil quand elle est pleine : agrandit le tableau puis copie l'élément (0xC4 octets). | sûr |
| `void HostList_AppendRealloc(Vec *v, u32 n, const T *x)` | `0x020c8d38` | Réalloue le tableau des hôtes, ajoute arg1 copies de l'élément arg2 à la fin et transfère les anciens éléments. | sûr |
| `u32 HostList_GetGrowCapacity(u32 *arg0, u32 arg1, u32 a2, u32 a3)` | `0x020c8fa4` | Calcule la nouvelle capacité de la liste des hôtes pour ajouter arg1 éléments, avec un maximum de 0x14E5E0A. | sûr |
| `void HostList_ThrowLengthError(void)` | `0x020c9080` | Affiche l'erreur « vector length error » et arrête le programme ; appelée si la liste devient trop grande. | sûr |
| `Vec *HostListBuffer_Dtor(Vec *v)` | `0x020c90ac` | Libère le tableau temporaire utilisé pendant l'agrandissement de la liste des hôtes. | sûr |
| `void HostListBuffer_Allocate(void *arg0, u32 arg1)` | `0x020c90f8` | Alloue un tableau de arg1 éléments de 0xC4 octets ; arrête le programme si la mémoire manque. | sûr |
| `Vec *HostList_Dtor(Vec *v)` | `0x020c9164` | Détruit la liste des hôtes sans fil et libère son tableau. | sûr |
| `CTradingGame_OnPopupResult_Thunk` | `0x020d05b8` | Relais C++ : recule le pointeur de 0x24 octets et appelle CTradingGame_OnPopupResult depuis la seconde table virtuelle. | sûr, original |
| `void Array_EmptyElementCtor(void)` | `0x020d9c04` | Constructeur vide appelé pour chaque élément d'un tableau statique (data_027e14ac) pendant l'initialisation ; il ne fait rien. | sûr |
| `UnkFndList *FindListContainHeap(void *heap)` | `0x020ec660` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void *FindContainHeap(void *arg0, u32 arg1)` | `0x020ec68c` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `BOOL RecycleRegion(UnkExpHeapHead *exp, UnkMemRegion *region)` | `0x020ec9b0` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void *AllocFromTail(UnkExpHeap *heap, u32 size, u32 alignment)` | `0x020ecaa8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `s32 AllocFromHead(Func020ecb6cObj *p, u32 a, s32 align)` | `0x020ecb6c` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void *AllocUsedBlockFromFreeBlock(ExpHeapData *data, HeapBlock *freeBlock, void *memory, u32 size, u16 fromTop)` | `0x020ecc34` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `NNSiFndHeapHead *InitExpHeap(void *startAddress, void *endAddress, u16 optFlag)` | `0x020ecdc8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `UnkExpMBlock *InitMBlock(UnkMemRegion *region, u16 signature)` | `0x020ece4c` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `Func020ece7cNode *InsertMBlock(Func020ece7cList *arg0, Func020ece7cNode *arg1, Func020ece7cNode *arg2)` | `0x020ece7c` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void *RemoveMBlock(void *arg0, void *arg1)` | `0x020eceac` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void GetRegionOfMBlock(s32 arg0, s32 arg1)` | `0x020eced4` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void AllocatorFreeForExpHeap(void *arg0)` | `0x020ecf60` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void AllocatorAllocForExpHeap(Func020ecf70Obj *arg0, M2C_UNK arg1)` | `0x020ecf70` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void ResetTaskQueue_(void *arg0)` | `0x020ed15c` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `void DoTransfer_(UnkVramTransferTask *task)` | `0x020ed178` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void DoTransfer2dBGExtPlttMain(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020ed2dc` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void DoTransfer2dObjExtPlttMain(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020ed30c` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `u16 GetNextIndex_(UnkVramTransferManager *mgr, u16 idx)` | `0x020ed4b8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void bindMdlPltt_Internal_(UnkResMat *mat, UnkResDictToMatIdxData *data, UnkResTex *tex, UnkResDictPlttData *plttData)` | `0x020edffc` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `void releaseMdlTex_Internal_(NNSG3dResMat *pMat, NNSG3dResDictTexToMatIdxData *pData)` | `0x020ee1b4` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `void bindMdlTex_Internal_(ResMat *pMat, BindData *pBindData, const ResTex *pTex, const ResDictTexData *pTexData)` | `0x020ee240` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `BOOL removeLink_(UnkAnmObj **list, UnkAnmObj *anm)` | `0x020ee5cc` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void updateHintVec_(u32 *bits, UnkAnmObj *anm)` | `0x020ee6dc` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void addLink_(UnkAnmObj **list, UnkAnmObj *anm)` | `0x020ee754` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void calcSrtCameraMtx_(void)` | `0x020ee9fc` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void blendScaleVec_(void *arg0, void *arg1, s32 arg2, s32 arg3)` | `0x020ef0e4` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void simpleUnlock_(s32 *arg0)` | `0x020f0b78` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `BOOL getRotDataByIdx_(UnkMtxFx33 *rot, const fx16 *pivotData, const fx16 *rot5Data, u32 info)` | `0x020f12bc` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void getRotDataEx_(M33 *out, s32 frame, u32 *ent, u8 *hdr)` | `0x020f145c` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void getRotData_(MtxFx33 *pRot, fx32 Frame, const u32 *pData, const NNSG3dResJntAnm *pJntAnm)` | `0x020f17a8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void getScaleDataEx_(fx32 *s_invs, fx32 Frame, const u32 *pData, const NNSG3dResJntAnm *pJntAnm)` | `0x020f1bb0` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void getScaleData_(fx32 *s_invs, fx32 Frame, const u32 *pData, const NNSG3dResJntAnm *pJntAnm)` | `0x020f1d68` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void getTransDataEx_(fx32 *pVal, fx32 Frame, const u32 *pData, const NNSG3dResJntAnm *pJntAnm)` | `0x020f1f98` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void getTransData_(fx32 *pVal, fx32 Frame, const u32 *pData, const NNSG3dResJntAnm *pJntAnm)` | `0x020f2114` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void getJntSRTAnmResult_(const UnkResJntAnm *res, u32 idx, fx32 frame, NNSG3dJntAnmResult *r)` | `0x020f22a0` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void getMdlRot_(u8 *arg0)` | `0x020f2688` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `void getMdlScale_(NNSG3dJntAnmResult *r)` | `0x020f27e8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void getMdlTrans_(NNSG3dJntAnmResult *pResult)` | `0x020f2850` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `u16 GetMatColAnmuAlphaValue_(const NNSG3dResMatCAnm *pAnm, u32 info, u32 frame)` | `0x020f2b28` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `u16 GetMatColAnmValue_(u16 *pal, u32 idx, u32 c)` | `0x020f2c1c` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void GetTexSRTAnm_(const UnkResAnm *anm, u32 dataIdx, u32 frame, UnkMatAnmResult *result)` | `0x020f2ed8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `u32 GetTexSRTAnmSinCosVal_(const NNSG3dResTexSRTAnm *pTexAnm, u32 info, u32 data, u32 frame)` | `0x020f2fd8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `fx32 GetTexSRTAnmVectorVal_(const NNSG3dResTexSRTAnm *pTexAnm, u32 info, u32 data, u32 frame)` | `0x020f30e4` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void SetPlttParamaters_(const UnkResTex *tex, const UnkResName *name, UnkMatAnmResult *result)` | `0x020f3268` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void SetTexParamaters_(const NNSG3dResTex *pTex, const NNSG3dResName *pTexName, NNSG3dMatAnmResult *pResult)` | `0x020f32c0` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void texmtxCalc_flagTRS_(void *arg0)` | `0x020f3708` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void texmtxCalc_flagTR_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f372c` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void texmtxCalc_flagTS_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f3770` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void texmtxCalc_flagT_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f3834` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void texmtxCalc_flagRS_(void *arg0, void *arg1)` | `0x020f3920` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void texmtxCalc_flagR_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f3968` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void texmtxCalc_flagS_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f39e8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void texmtxCalc_flag_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f3ac4` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `s32 disableBankForX_(u16 *bank)` | `0x020f6860` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `u16 resetBankForX_(u16 *arg0)` | `0x020f6a18` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `UnkHeapCell *DLInsert(UnkHeapCell *list, UnkHeapCell *cell)` | `0x020fb4dc` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void **DLExtract(void **arg0, void *arg1)` | `0x020fb5a4` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void *DLAddFront(void **arg0, void *arg1)` | `0x020fb5cc` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `void OsCountZeroBits(void)` | `0x020fc088` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `void PushCommand_impl(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x020fd11c` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `UnkSndCommand *AllocCommand(void)` | `0x020fd4d8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void RequestCommandProc(void)` | `0x020fd530` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void InitPXI(void)` | `0x020fd564` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void PxiFifoCallback(s32 arg0, M2C_UNK arg1)` | `0x020fd5d0` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void MicWaitBusy(void)` | `0x021019f8` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `void MicGetResultCallback(s32 arg0)` | `0x02101a10` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `s32 MicStopAutoSampling(void)` | `0x02101a20` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `BOOL MicStartAutoSampling(void *buf, u32 size, u32 span, u8 flags)` | `0x02101a54` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void MicCommonCallback(PXIFifoTag tag, u32 data, BOOL err)` | `0x02101b80` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void RtcWaitBusy(void)` | `0x02102ad4` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void RtcGetResultCallback(s32 arg0)` | `0x02102aec` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `u32 RtcBCD2HEX(u32 bcd)` | `0x02102afc` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void RtcCommonCallback(u32 param_1, u32 param_2, s32 param_3)` | `0x02102b80` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `s32 RtcSendPxiCommand(s32 arg0)` | `0x021033e8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void __exit(int status)` | `0x02107730` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void exit(M2C_UNK arg0)` | `0x02107864` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void abort(void)` | `0x021078b8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int __flush_all(void)` | `0x021078e8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int __flush_buffer(FILE *file, u32 *bytesFlushed)` | `0x02107958` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void __prep_buffer(void *arg0)` | `0x021079f4` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void __convert_from_newlines(void)` | `0x02107a28` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `s32 fwrite(u8 *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x02107d04` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int fflush(FILE *file)` | `0x02107e38` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `double scalbn(double x, int n)` | `0x02107f38` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int wcstombs(char *s, const wchar_t *pwcs, unsigned int n)` | `0x02107f68` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void wctomb(s32 arg0, s32 arg1)` | `0x02107ffc` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `s32 __mbtowc_noconv(s16 *arg0, u8 *arg1, s32 arg2)` | `0x02108038` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `int memcmp(const void *src1, const void *src2, int n)` | `0x02108070` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `u8 *__memrchr(s32 arg0, s32 arg1, s32 arg2)` | `0x021080b0` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void *memchr(const void *src, int val, int n)` | `0x021080dc` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `s32 memset(s32 arg0)` | `0x02108108` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void *__copy_mem(void *dest, const void *src, u32 count)` | `0x0210816c` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `void __fill_mem(void *dst, int val, unsigned int n)` | `0x0210818c` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int sprintf(char *s, const char *format, ...)` | `0x0210823c` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int vsnprintf(char *s, unsigned int n, const char *format, va_list arg)` | `0x02108270` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `s32 __StringWrite(void *arg0, M2C_UNK arg1, s32 arg2)` | `0x021083f8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `s32 __FileWrite(s32 arg0, M2C_UNK arg1, s32 arg2)` | `0x02108448` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int __pformatter(int (*WriteProc)(void *, const char *, size_t), void *WriteProcArg, const unsigned char *format_str, char *arg)` | `0x02108480` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `void round_decimal(Decimal *dec, int newLength)` | `0x02109358` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int raise(int sig)` | `0x0210a370` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `char *strchr(const char *str, int c)` | `0x0210a4c0` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int strcmp(const char *a, const char *b)` | `0x0210a4fc` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `char *strncpy(char *destination, const char *source, unsigned int length)` | `0x0210a628` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `s32 fwide(void *arg0, s32 arg1)` | `0x0210a790` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int __ieee754_rem_pio2(double x, double *y)` | `0x0210a804` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `double __kernel_cos(double x, double y)` | `0x0210af54` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int __kernel_rem_pio2(double *x, double *y, int e0, int nx, int prec, const int *ipio2)` | `0x0210b290` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `double __kernel_sin(double x, double y, int iy)` | `0x0210bef8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `double copysign(double x, double y)` | `0x0210c18c` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `double cos(double x)` | `0x0210c1b4` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `double fabs(double x)` | `0x0210c324` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `double floor(double x)` | `0x0210c348` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `double frexp(double x, int *eptr)` | `0x0210c520` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `double ldexp(double x, int n)` | `0x0210c5e0` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `double sin(double x)` | `0x0210c8c4` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void __num2dec(const decform *form, double x, decimal *d)` | `0x0210ca38` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void __num2dec_internal(Decimal *dec, double x)` | `0x0210cb00` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int __two_exp(Big *arg0, int arg1)` | `0x0210cd58` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `void __str2dec(Decimal *result, unsigned char *digits, short exp)` | `0x0210d138` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void __timesdec(decimal *result, const decimal *x, const decimal *y)` | `0x0210d1fc` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void __ull2dec(decimal *result, unsigned long long val)` | `0x0210d3a4` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void __rounddec(decimal *d, int digits)` | `0x0210d474` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void __dorounddecup(Decimal *d, s32 digits)` | `0x0210d4d8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int __must_round(const decimal *d, int digits)` | `0x0210d528` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int __cnt_trail_zeros(u32 value)` | `0x0210d598` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _dadd(void)` | `0x0210d614` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _d2f(void)` | `0x0210d92c` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int _dfix(double value)` | `0x0210da30` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _ll_ufrom_d(void)` | `0x0210da7c` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `double _dfltu(u32 x)` | `0x0210db08` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `double _dflt(int value)` | `0x0210db44` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `double _dmul(double left, double right)` | `0x0210db84` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _dsub(void)` | `0x0210df00` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _fadd(void)` | `0x0210e2b4` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _deq(void)` | `0x0210e970` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _dgr(void)` | `0x0210ec24` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _dgeq(void)` | `0x0210ecac` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _fdiv(void)` | `0x0210ee78` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `double _f2d(float value)` | `0x0210f230` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int _ffix(float value)` | `0x0210f2b4` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `float _ffltu(unsigned int value)` | `0x0210f2e8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `float _fflt(int value)` | `0x0210f330` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `float _fmul(float left, float right)` | `0x0210f378` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _fsub(void)` | `0x0210f638` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _ll_udiv(void)` | `0x0210f8b0` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _ull_mod(void)` | `0x0210f8bc` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `long long _ll_sdiv(long long num, long long den)` | `0x0210f908` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `u64 _ll_mul(u64 left, u64 right)` | `0x0210fab8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `s32 _s32_div_f(s32 dividend, s32 divisor)` | `0x0210fad8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _u32_div_f(void)` | `0x0210fce4` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _ddiv(void)` | `0x0210fee0` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _fp_init(void)` | `0x02110424` | Initialisation du calcul flottant logiciel : fonction vide dans cette version de la bibliothèque. | probable, bibliothèque |
| `s32 Runtime_ReturnZero(void)` | `0x02110428` | Fonction du code de démarrage CodeWarrior qui renvoie toujours 0 ; rôle exact inconnu. | à vérifier |
| `s32 Runtime_Return0x40000000(void)` | `0x02110430` | Renvoie toujours 0x40000000 ; probablement une limite mémoire du code de démarrage, rôle exact inconnu. | à vérifier |
| `void _ExitProcess(void)` | `0x02110438` | Termine le programme en passant la main à la sortie du débogueur (func_0211064c). | sûr, bibliothèque |
| `void __TransferControl(void)` | `0x02110444` | Restaure les registres et la pile gardés dans le contexte d'exception, puis saute à l'adresse du bloc catch choisi. | sûr, bibliothèque |
| `void __rethrow(void)` | `0x02110474` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _Z16__SkipUnwindInfoPc(u8 *arg0)` | `0x021104c0` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `s32 __FindExceptionTable(void *arg0)` | `0x021104f8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _Z16__SetupFrameInfoP12ThrowContextP13ExceptionInfo(void *arg0, void *arg1)` | `0x02110518` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void *_Z15__PopStackFrameP12ThrowContextP13ExceptionInfo(char *self)` | `0x021105c0` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void sys_WriteChar(register void* c)` | `0x02110624` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `int sys_ReadChar(void)` | `0x02110638` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `void sys_exit(void)` | `0x0211064c` | Demande au débogueur de terminer le programme : appel semihosting 0x18 par l'interruption logicielle 0x123456. | probable, bibliothèque |
| `s32 __close_console(void)` | `0x0211065c` | Ferme la console de texte : rien à faire, renvoie toujours 0 (succès). | sûr, bibliothèque |
| `int __write_console(__file_handle handle, unsigned char *buffer, int *count, void *ref)` | `0x02110664` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int __read_console(__file_handle handle, unsigned char *buffer, int *count, void *ref)` | `0x0211069c` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `unsigned char *_Z22__DecodeUnsignedNumberPcPm(unsigned char *p, int *out)` | `0x02110700` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void *_Z20__DecodeSignedNumberPcPl(void *arg0, s32 *arg1)` | `0x021107a8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void __end__catch(void *arg0)` | `0x02110850` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void __ThrowHandler(struct Src *s)` | `0x02110898` | Cœur du lancement d'exception C++ : cherche le bloc catch qui convient, défait la pile jusqu'à lui et lui passe la main. | sûr, bibliothèque |
| `void SetupCatchInfo(undefined4 *param_1, int param_2, int param_3)` | `0x0211097c` | Remplit la structure lue par le bloc catch : objet lancé, type, destructeur et adresse ajustée de `param_3`. | sûr, bibliothèque |
| `char *FindExceptionHandler(ThrowContext *context, ExceptionInfo *info, long *result_offset)` | `0x021109ec` | Parcourt les actions d'exception de chaque fonction appelante et renvoie le premier bloc catch ou la première spécification qui correspond au type lancé. | sûr, bibliothèque |
| `void HandleUnexpected(char *a, void *b, char *c, int d)` | `0x02110bcc` | Traite une exception interdite par la spécification de la fonction : défait la pile, prépare les données puis saute au traitement prévu. | sûr, bibliothèque |
| `MslActiveCatch *FindMostRecentException(MslSearchContext *context, const MslSearchRecord *record)` | `0x02110cc4` | Cherche dans la pile l'exception en cours de traitement la plus récente, pour pouvoir la relancer ; renvoie sa structure ou zéro. | sûr, bibliothèque |
| `void UnwindStack(ThrowContext *context, ExceptionInfo *info, u8 *catcher)` | `0x02110e18` | Défait la pile fonction par fonction jusqu'au bloc `catcher` en exécutant les actions de nettoyage : destructeurs, tableaux, libérations de mémoire. | sûr, bibliothèque |
| `int NextAction(char *c)` | `0x021116a0` | Passe à l'action d'exception suivante, en remontant à la fonction appelante quand la liste est finie ; renvoie son type. | sûr, bibliothèque |
| `u8 CurrentAction(void *arg0)` | `0x02111a3c` | Renvoie le type (5 bits bas) de l'action d'exception courante de l'itérateur `arg0`, ou 0 s'il n'y en a pas. | sûr, bibliothèque |
| `void _Z19FindExceptionRecordPcP13ExceptionInfo(int r4, struct S *sb)` | `0x02111a58` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `struct E *_Z12BinarySearchP19ExceptionTableIndexmPc(struct E *base, int count, unsigned int key)` | `0x02111b7c` | Fonction de bibliothèque C et C++ (MSL). | probable, bibliothèque |
| `void __destroy_global_chain(void)` | `0x02111be8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void __call_static_initializers(void)` | `0x02111c40` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `int __throw_catch_compare(unsigned char *a, unsigned char *b, int *out)` | `0x02111c78` | Compare le type lancé `a` au type attrapé `b` ; renvoie 1 s'ils sont compatibles et écrit dans `out` le décalage de classe de base. | sûr, bibliothèque |
| `void __register_global_object(s32 arg0, s32 arg1, void *arg2)` | `0x02111e88` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void _ZSt9terminatev(void)` | `0x02111ea8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void dthandler(void)` | `0x02111ecc` | Traitement par défaut d'une exception C++ non attrapée : appelle abort, qui arrête le programme. | sûr, bibliothèque |
| `void __cxa_vec_delete(void *arg0, M2C_UNK arg1, s32 arg2, s32 arg3)` | `0x02111ed8` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void __cxa_vec_cleanup(void *array, u32 count, u32 size, void (*dtor)(void *))` | `0x02111f20` | Détruit les `count` éléments d'un tableau C++ en partant de la fin avec `dtor` ; toute exception arrête le programme. | sûr, bibliothèque |
| `void __cxa_vec_dtor(void *array, u32 count, u32 size, void (*dtor)(void *))` | `0x02111f98` | Détruit un tableau C++ de `count` éléments en partant de la fin ; si un destructeur échoue, détruit le reste puis relance l'exception. | sûr, bibliothèque |
| `void __cxa_vec_ctor(void *array, u32 count, u32 size, void (*ctor)(void *), void (*dtor)(void *))` | `0x02112044` | Construit un tableau C++ de `count` éléments de `size` octets avec `ctor` ; en cas d'exception, détruit avec `dtor` ceux déjà faits. | sûr, bibliothèque |
| `void *__cxa_vec_newinit(void *mem, u32 count, u32 size, u32 padding, void (*ctor)(void *), void (*dtor)(void *))` | `0x02112110` | Prépare un tableau C++ déjà alloué : écrit nombre et taille avant les données (`padding` octets), construit chaque élément et renvoie l'adresse des données. | probable, bibliothèque |
| `void DestroyArrayRange(char *begin, char *end, u32 size, void (*dtor)(void *))` | `0x021121d8` | Détruit à reculons les éléments C++ situés entre `begin` et `end` ; toute exception levée pendant ce travail arrête le programme. | probable, bibliothèque |
| `s32 __dynamic_cast(u8 *arg0, s32 arg1, s32 arg2)` | `0x02112244` | Convertit un pointeur C++ vers une autre classe après contrôle du type réel de l'objet ; renvoie 0 si la conversion est impossible. | sûr, bibliothèque |
| `void DynamicCast_SearchBases(s32 arg0, u8 *arg1, u8 *arg2)` | `0x02112330` | Recherche récursive de dynamic_cast : visite les classes de base de `arg1` et note dans `arg2` les correspondances trouvées, leur accès et les ambiguïtés. | probable |
| `M2C_UNK **VmiClassTypeInfo_DeletingDtor(M2C_UNK **arg0)` | `0x0211262c` | Destructeur avec libération mémoire de la description de type à héritage multiple ou virtuel (table virtuelle VmiClassTypeInfo_vtable (0x02139180)). | probable |
| `M2C_UNK **VmiClassTypeInfo_Dtor(M2C_UNK **arg0)` | `0x02112658` | Destructeur de la description de type à héritage multiple ou virtuel (table virtuelle VmiClassTypeInfo_vtable (0x02139180)), sans libérer la mémoire. | probable |
| `M2C_UNK **SiClassTypeInfo_DeletingDtor(M2C_UNK **arg0)` | `0x0211267c` | Destructeur avec libération mémoire de la description de type à héritage simple (table virtuelle SiClassTypeInfo_vtable (0x02139190)). | probable |
| `M2C_UNK **SiClassTypeInfo_Dtor(M2C_UNK **arg0)` | `0x021126a8` | Destructeur de la description de type à héritage simple (table virtuelle SiClassTypeInfo_vtable (0x02139190)), sans libérer la mémoire. | probable |
| `M2C_UNK **ClassTypeInfo_BaseDtor(M2C_UNK **arg0)` | `0x021126cc` | Destructeur de base de la description de type de classe (table virtuelle ClassTypeInfo_vtable (0x021391a0)), appelé par les variantes à héritage. | probable |
| `M2C_UNK **ClassTypeInfo_DeletingDtor(M2C_UNK **arg0)` | `0x021126f0` | Destructeur avec libération mémoire de la description de type d'une classe sans parent (table virtuelle ClassTypeInfo_vtable (0x021391a0)). | probable |
| `M2C_UNK **ClassTypeInfo_Dtor(M2C_UNK **arg0)` | `0x0211271c` | Destructeur de la description de type d'une classe sans parent (table virtuelle ClassTypeInfo_vtable (0x021391a0)), sans libérer la mémoire. | probable |
| `s32 _ZNKSt9type_infoeqERKS_(void *arg0, void *arg1)` | `0x02112740` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |
| `void StdTypeInfo_BaseDtor(M2C_UNK **arg0)` | `0x02112784` | Destructeur de base de std::type_info : remet la table virtuelle StdTypeInfo_vtable (0x02139170) dans l'objet `arg0`. | probable |
| `M2C_UNK **StdTypeInfo_DeletingDtor(M2C_UNK **arg0)` | `0x02112794` | Destructeur de std::type_info avec libération : remet la table virtuelle StdTypeInfo_vtable (0x02139170), puis libère l'objet par Mem_Delete. | probable |
| `void StdTypeInfo_Dtor(M2C_UNK **arg0)` | `0x021127b8` | Destructeur complet de std::type_info : remet la table virtuelle StdTypeInfo_vtable (0x02139170) dans `arg0`, sans libérer la mémoire. | probable |
| `__sinit_021127c8` | `0x021127c8` | Initialisation statique : remplit data_02139254 avec cinq positions d'écran, x = 0x19 et y de 0x38 à 0x78 pixels. | sûr |
| `__sinit_02112834` | `0x02112834` | Initialisation statique : construit deux tableaux de 2 objets de 0x34 octets (gActorListsOther (0x02139294) et gActorLists (0x027e0014)) et enregistre leurs destructeurs. | sûr |
| `__sinit_021128c0` | `0x021128c0` | Initialisation statique : met les composantes x, y et z de data_02139408 à 0x7FFFFFFF, probablement une position « invalide ». | sûr |
| `__sinit_021128dc` | `0x021128dc` | Initialisation statique : construit gBgLayers (0x02139438), un tableau de 2 objets de 0x1D8 octets, avec le constructeur func_0203d3a4. | sûr |
| `__sinit_02112914` | `0x02112914` | Initialisation statique d'un fichier qui n'a finalement rien à préparer : fonction vide appelée au démarrage. | sûr |
| `__sinit_02112918` | `0x02112918` | Initialisation statique : construit gPaletteAnims (0x02139c3c), un tableau de 2 objets de 0x34 octets (constructeur func_0203f544), et enregistre leur destructeur func_0203f954. | sûr |
| `__sinit_0211296c` | `0x0211296c` | Initialisation statique : efface les 8 octets d'état des touches en gPadState (0x02139e90) et règle le pointeur gPad (0x02139e8c). | sûr |
| `__sinit_021129ac` | `0x021129ac` | Initialisation statique : met à zéro data_02139f40 et la table qui suit, de data_02139f44 à gGame (0x02139fa4). | sûr |
| `__sinit_021129f0` | `0x021129f0` | Initialisation statique : construit l'objet global gCamera (0x02139fb4) avec func_020bbb74 et enregistre son destructeur func_020bbb58. | sûr |
| `__sinit_02112a28` | `0x02112a28` | Initialisation statique : règle dans gPerspectiveBg (0x0213a278) trois composantes à 0x60000 (96.0) et un angle égal à 0x3243 divisé par 0x4000, soit pi sur 4. | sûr |
| `__sinit_02112a84` | `0x02112a84` | Initialisation statique : construit l'objet global gVideoScreenMenuObject (0x0213aeb8) avec func_02048fe4 et enregistre son destructeur func_02048f7c. | sûr |
| `__sinit_02112abc` | `0x02112abc` | Initialisation statique d'un fichier qui n'a finalement rien à préparer : fonction vide appelée au démarrage. | sûr |
| `__sinit_02112ac0` | `0x02112ac0` | Initialisation statique d'un fichier qui n'a finalement rien à préparer : fonction vide appelée au démarrage. | sûr |
| `__sinit_02112ac4` | `0x02112ac4` | Initialisation statique : prépare la liste globale gRoomLights (0x0213d754) et enregistre son destructeur func_0204c0bc. | sûr |
| `__sinit_02112afc` | `0x02112afc` | Initialisation statique : met à 0x80000000 les champs +0x10 et +0x14 des entrées globales de gSaveSlots (0x0213d7b8) à gSaveSlotsEnd (0x0213d848). | sûr |
| `__sinit_02112b28` | `0x02112b28` | Initialisation statique d'un fichier qui n'a finalement rien à préparer : fonction vide appelée au démarrage. | sûr |
| `__sinit_02112b2c` | `0x02112b2c` | Initialisation statique d'un fichier qui n'a finalement rien à préparer : fonction vide appelée au démarrage. | sûr |
| `__sinit_02112b30` | `0x02112b30` | Initialisation statique : efface l'état du stylet en gStylusState (0x0213d960) et règle le pointeur gStylus (0x0213d95c) vers cet état. | sûr |
| `__sinit_02112b98` | `0x02112b98` | Initialisation statique d'un fichier qui n'a finalement rien à préparer : fonction vide appelée au démarrage. | sûr |
| `__sinit_02112b9c` | `0x02112b9c` | Initialisation statique : prépare la liste globale gVBlankProcesses (0x0213e3d4) et enregistre son destructeur func_02053464. | sûr |
| `__sinit_02112bd4` | `0x02112bd4` | Initialisation statique : remplit data_0213e440 avec cinq positions d'écran (x = 0x10, y de 0x16 à 0xAA) et data_0213e438 avec (0xE8, 0x18). | sûr |
| `__sinit_02112c58` | `0x02112c58` | Initialisation statique : remplit data_0213e468 avec quatre positions d'écran, x = 0xFB et y de 0x2E à 0x94 pixels. | sûr |
| `__sinit_02112cb0` | `0x02112cb0` | Initialisation statique : remplit des tables de positions d'écran, dont une grille de 3 par 2 en data_0213e4d0, et data_0213e488, 0213e498 et 0213e4b0. | sûr |
| `__sinit_02112df8` | `0x02112df8` | Initialisation statique : remplit data_0213e500 avec deux positions d'écran, (0x3D, 0x3D) et (0x3D, 0x90). | sûr |
| `__sinit_02112e24` | `0x02112e24` | Initialisation statique : remplit les positions d'écran data_0213e520 (4) et data_0213e510 (2), et deux champs de data_02132530 à 0 et 0x1000. | sûr |
| `__sinit_02112ebc` | `0x02112ebc` | Initialisation statique : remplit data_0213e540 avec trois positions d'écran sous forme de couples x et y. | sûr |
| `__sinit_02112f08` | `0x02112f08` | Initialisation statique : règle trois valeurs en virgule fixe, data_0213e560 et 0213e564 à 0x66 et data_0213e568 à -0x66. | sûr |
| `__sinit_02112f38` | `0x02112f38` | Initialisation statique : remplit le champ +0x0C des entrées de 0x14 octets de gNpcInitialRecords (0x02132904) avec des poids en virgule fixe (0x266, 0x147, 0xCC, sinon 0). | sûr |
| `__sinit_0211306c` | `0x0211306c` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_02113070` | `0x02113070` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_02116e70` | `0x02116e70` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_02116f84` | `0x02116f84` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_02117178` | `0x02117178` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_021173b8` | `0x021173b8` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_021173cc` | `0x021173cc` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_021173e8` | `0x021173e8` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_02117424` | `0x02117424` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_02117498` | `0x02117498` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_021174d0` | `0x021174d0` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_02117550` | `0x02117550` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_02117584` | `0x02117584` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_021175d4` | `0x021175d4` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_0211762c` | `0x0211762c` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |
| `__sinit_02117640` | `0x02117640` | Prépare les objets globaux de son fichier source au démarrage, avant main. | sûr, bibliothèque |

### itcm

ITCM (mémoire rapide), toujours chargé, 1 fonction.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void G3dDrawInternal_Loop_(void *arg0)` | `0x01ffde88` | Fonction de bibliothèque C et C++ (MSL). | sûr, bibliothèque |

### ov000

Autopsie, 1 fonction.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `__sinit_ov000_0214ead8` | `0x0214ead8` | Initialise au chargement de l'overlay les échelles (+0x1C) des cinq définitions d'organes gAutopsyOrgans (0x0214ebd8) et deux tables d'animation de palette. | sûr |

### ov006

Cadeaux, 1 fonction.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `__sinit_ov006_0214aadc` | `0x0214aadc` | Initialise au chargement de l'overlay les positions des six cases d'objets du menu de cadeau (data_ov006_0214ac20). | sûr |

### ov008

Sauvegardes, 3 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `CLoadMenu_StartCardAccess_Thunk` | `0x0214af98` | Relais de l'interface IPopupCallback (+0x24) : recule le pointeur de 0x24 octets puis appelle CLoadMenu_StartCardAccess. | sûr, original |
| `ILoadSaveMenu_StartCardAccess_Thunk` | `0x0214afa8` | Relais de l'interface IPopupCallback (+0x24) : recule le pointeur de 0x24 octets puis appelle ILoadSaveMenu_StartCardAccess. | sûr, original |
| `__sinit_ov008_0214b010` | `0x0214b010` | Initialise au chargement de l'overlay les positions des trois lignes et des trois boutons d'emplacement de sauvegarde. | sûr |

### ov009

Ov009, 1 fonction.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `__sinit_ov009_0214c0d4` | `0x0214c0d4` | Initialisation statique du module du détecteur : fixe l'échelle data_ov009_0214c220 à 0x8000, soit x8 entre le monde et la carte affichée. | sûr |

### ov013

Ov013, 1 fonction.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `__sinit_ov013_0214af0c` | `0x0214af0c` | Initialisation statique du jeu à gratter : range la position du bouton de sortie pour les 3 types de ticket dans data_ov013_0214b004. | sûr |
