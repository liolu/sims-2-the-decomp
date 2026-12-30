# Animations

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

`Actor_PlayAnim` (`0x02011090`) lance une animation sur un acteur ; `ModelAnim_Play` (`0x020b9348`) et `ModelAnim_Queue` (`0x020b91f4`) font le travail sur le modèle. Le numéro 0x135 veut dire « aucune animation ».

### Pour un mod

- **Vitesse** : champ +0xA8 de `ModelAnim` (acteur + 0x14C), 0x1000 = normale.
- **Animation courante** : acteur + 0x1FE.
- **Remplacer une animation par une autre** : accrochez `Actor_PlayAnim` (`0x02011090`) et changez le numéro. Les deux doivent exister dans le modèle du personnage.

## Toutes les fonctions

52 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 52 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `u32 CActor_GetBasicAnim(u8 *arg0, s32 arg1)` | `0x0200aac4` | Convertit une animation logique arg1 (0 à 5) en numéro réel selon le personnage ; pour un PNJ, tient compte de son humeur dans State (+0x21DC). | sûr |
| `void Actor_PlayAnim(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4)` | `0x02011090` | Lance l'animation arg1 sur le modèle de l'acteur, arg2 = en boucle, arg4 = à l'envers, puis charge ses collisions animées. | sûr |
| `s32 CActorSprite_SetAnimation(void *arg0, s32 arg1, s16 arg2, s32 arg3)` | `0x0201661c` | Change la ressource du sprite (arg1) et lance le script d'animation arg2 à partir de l'indice arg3. | sûr |
| `void *CActorSprite_PlayAnimScript(void *arg0, s16 arg1, s32 arg2)` | `0x02016688` | Lance un script d'animation de sprite par numéro de fichier (0xFFFF = aucun) à partir de l'indice donné. | sûr |
| `void CActorSprite_RunAnimScript(Obj *o)` | `0x0201691c` | Interprète le script du sprite par paires d'octets : image et durée, 0xFF fin, 0xFE pause, 0xFD saut, 0xFC décalage X, 0xFB décalage Y. | sûr |
| `void *CActorSprite_UpdateAnim(void *arg0)` | `0x02016acc` | Avance le compteur d'animation du sprite et passe à l'image ou à la commande suivante lorsque la durée est écoulée. | sûr |
| `s32 CAnimationControllerParams_Dtor(s32 arg0)` | `0x020193c4` | Destructeur des paramètres de CAnimationController : appelle seulement le destructeur de base et renvoie l’adresse reçue. | sûr |
| `M2C_UNK **CAnimationController_Dtor(M2C_UNK **arg0)` | `0x0201cc6c` | Destructeur du contrôleur qui joue une animation (type 3) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CAnimationController_DeletingDtor(u8 **arg0)` | `0x0201cc9c` | Destructeur avec suppression du contrôleur qui joue une animation (type 3) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CAnimationController_GetParams(s32 arg0)` | `0x0201ccd4` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui joue une animation (type 3). | sûr, original |
| `void CAnimationController_OnActivate(void *arg0)` | `0x0201ccdc` | Remet l’étape (+0x14) à 0, ce qui relance l’animation depuis le début quand le contrôleur reprend la main. | sûr, original |
| `void CAnimationController_OnDeactivate(s32 arg0)` | `0x0201cce8` | Tue les contrôleurs enfants attachés à l’acteur animé quand le contrôleur perd la main. | sûr, original |
| `void CAnimationController_Update(u8 *o)` | `0x0201cd00` | Attend le délai +0x30, lance l’animation +0x48 et son son, puis à la fin envoie le message 4, exécute le script +0x4A et se termine. | sûr, original |
| `void CAnimationController_SetParams(s32 arg0)` | `0x0201cff4` | Règle le contrôleur qui joue une animation (type 3) : délègue la copie des paramètres d’animation à CAnimationControllerParams_Copy. | sûr, original |
| `void *CAnimationController_Ctor(void *arg0, void *arg1)` | `0x0201d004` | Constructeur du contrôleur qui joue une animation (type 3) : anime son propre acteur si aucun n’est donné en +0x20 des paramètres. | sûr, original |
| `void *CAnimationControllerParams_Copy(void *arg0, void *arg1)` | `0x0201d06c` | Copie un jeu complet de paramètres d’animation (0x3C octets) de arg1 vers arg0 : son, délais, acteurs, animation et options. | sûr |
| `void *CAnimationControllerParams_Ctor(void *arg0)` | `0x0201d124` | Constructeur des paramètres de CAnimationController : animation 0x135 = aucune (+0x30), son -1 = aucun (+0x10), délai de départ (+0x18), boucle (+0x33), envoi du message 4 à la fin (+0x35). | sûr |
| `M2C_UNK **CAttachedObjAnimController_Dtor(M2C_UNK **arg0)` | `0x0201d5d0` | Destructeur du contrôleur qui anime les objets tenus par un acteur (type 0x23) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CAttachedObjAnimController_DeletingDtor(u8 **arg0)` | `0x0201d600` | Destructeur avec suppression du contrôleur qui anime les objets tenus par un acteur (type 0x23) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CAttachedObjAnimController_GetParams(s32 arg0)` | `0x0201d638` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui anime les objets tenus par un acteur (type 0x23). | sûr, original |
| `void CAttachedObjAnimController_Update(u8 *arg0)` | `0x0201d640` | Lance l’animation +0x2A sur l’objet tenu en main 0, 1 ou les deux, puis se termine, ou attend la fin si +0x2E est posé. | sûr, original |
| `void CAttachedObjAnimController_SetParams(s32 arg0, s32 arg1)` | `0x0201d770` | Règle le contrôleur qui anime les objets tenus par un acteur (type 0x23) : copie la main (+0x10 : 0, 1 ou 2 = les deux), l’animation (+0x12), boucle (+0x14), relance (+0x15) et attente de la fin (+0x16). | sûr, original |
| `void *CAttachedObjAnimController_Ctor(u8 *arg0, u8 *arg1)` | `0x0201d7bc` | Constructeur du contrôleur qui anime les objets tenus par un acteur (type 0x23) : vise les deux mains avec l’animation 0, sans attendre la fin. | sûr, original |
| `void *CAttachedObjAnimControllerParams_Ctor(void *arg0)` | `0x0201d844` | Constructeur des paramètres de CAttachedObjAnimController : les deux mains (+0x10 = 2), animation 0 (+0x12), relance (+0x15) sans attente de fin (+0x16). | sûr |
| `M2C_UNK **CScaleController_Dtor(M2C_UNK **arg0)` | `0x0201dd5c` | Destructeur du contrôleur qui change progressivement l’échelle d’un acteur (type 0x47) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CScaleController_DeletingDtor(u8 **arg0)` | `0x0201dd8c` | Destructeur avec suppression du contrôleur qui change progressivement l’échelle d’un acteur (type 0x47) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CScaleController_GetParams(s32 arg0)` | `0x0201ddc4` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui change progressivement l’échelle d’un acteur (type 0x47). | sûr, original |
| `void CScaleController_OnActivate(u8 *arg0)` | `0x0201ddcc` | Prépare le changement d’échelle : compteur à zéro, durée, acteur par défaut et état de son interaction mémorisé en +0x54. | sûr, original |
| `void CScaleController_Update(Act *o)` | `0x0201de14` | Interpole l’échelle de l’acteur (+0x90) entre +0x2C et +0x38 sur la durée voulue, en coupant ou supprimant son interaction. | sûr, original |
| `void CScaleController_SetParams(u8 *arg0, u8 *arg1)` | `0x0201e0e8` | Règle le contrôleur qui change progressivement l’échelle d’un acteur (type 0x47) : copie acteur (+0x10), échelle de départ (+0x14), échelle finale (+0x20), durée (+0x2C), sens inversé (+0x30) et options (+0x31, +0x32). | sûr, original |
| `void *CScaleController_Ctor(void *arg0, void *arg1)` | `0x0201e17c` | Constructeur du contrôleur qui change progressivement l’échelle d’un acteur (type 0x47) : par défaut réduit son propre acteur de l’échelle 1 à 0 en 32 images. | sûr, original |
| `u8 *CScaleControllerParams_Ctor(u8 *arg0)` | `0x0201e1d4` | Constructeur des paramètres de CScaleController : échelle de (1,1,1) (+0x14) à (0,0,0) (+0x20) en 32 images (+0x2C), non inversé (+0x30). | sûr |
| `void CArtGallery_UpdatePlayerAnim(void)` | `0x0209cc68` | Fait peindre le héros à l'écran 3D selon que le stylet dessine : machine à états en gArtGallery (0x0213e5a0)+0x34 avec les animations 0x31, 0x32, 0x33 et 0x36. | sûr |
| `bool ModelAnimSlot_Advance(S8 *e, Fx32 d, s32 wrap)` | `0x020b8da8` | Avance une animation 3D de arg1 images (Fx32, négatif = à l'envers) ; arg2 = boucle. Renvoie vrai quand une extrémité est atteinte. | sûr |
| `void ModelAnimSlot_Release(void *arg0)` | `0x020b8e58` | Libère l'objet d'animation d'un emplacement et rend le fichier de ressource associé, si l'emplacement est utilisé. | sûr |
| `void ModelAnimSlot_Load(void *arg0, u16 arg1, M2C_UNK arg2, s32 arg3)` | `0x020b8e94` | Charge le fichier d'animation arg1 pour le modèle arg2 dans l'emplacement arg0 ; sauf si arg3 vaut 1, libère d'abord l'ancienne animation. | sûr |
| `void *ModelAnimSlot_Dtor(void *arg0)` | `0x020b8f1c` | Destructeur d'un emplacement d'animation : libère l'objet d'animation et son fichier s'ils existent. | sûr |
| `void ModelAnimSlot_Ctor(Func020b8f58Obj *arg0)` | `0x020b8f58` | Initialise un emplacement d'animation vide : pas d'objet, numéro de fichier 0xFFFF. | sûr |
| `void ModelAnim_SetLastFrame(u8 *arg0)` | `0x020b8f70` | Place l'animation principale directement sur sa dernière image (nombre d'images de la ressource). | sûr |
| `void ModelAnim_SetNodeVisible(u8 *arg0, u32 arg1, s32 arg2)` | `0x020b8fa4` | Montre (arg2 = 1) ou cache (arg2 = 0) le nœud arg1 du modèle en changeant son bit dans l'animation de visibilité chargée. | sûr |
| `u32 ModelAnim_LoadVisibility(void *arg0)` | `0x020b9030` | Charge et branche l'animation de visibilité du modèle (identifiant 0x74 de sa table) si ce n'est pas déjà fait ; nécessaire avant de cacher des nœuds. | sûr |
| `void ModelAnim_StopExtras(u8 *arg0)` | `0x020b90d8` | Débranche et libère les 4 animations supplémentaires (emplacements +0x84, identifiants 0xC8 à 0xCB) et efface le bit 0x80. | sûr |
| `void ModelAnim_Stop(O *p)` | `0x020b9154` | Arrête et libère l'animation principale si elle joue, remet le numéro courant à 0xFFFF et vide la file des animations en attente. | sûr |
| `void ModelAnim_Queue(Func020b91f4Obj *o, u16 v)` | `0x020b91f4` | Ajoute l'animation arg1 à la file d'attente circulaire (5 places en +0xB4) ; la lance tout de suite si rien ne joue. | sûr |
| `s32 ModelAnim_IsAtEnd(u8 *arg0)` | `0x020b9278` | Renvoie 1 si la prochaine avance (vitesse +0xA8, selon le sens) fait atteindre le début ou la fin de l'animation principale. | sûr |
| `void ModelAnim_Freeze(void *arg0)` | `0x020b9338` | Efface le bit 4 (en lecture) des indicateurs +0xAC : la pose reste figée sur l'image actuelle. | sûr |
| `void ModelAnim_Play(Func020b9348Obj *o, u32 id, u8 a2, s32 a3, u8 a4)` | `0x020b9348` | Joue l'animation d'identifiant arg1 (arg2 = boucle, arg3 = recommencer, arg4 = à l'envers). 0x74 = visibilité, 0xC8 à 0xCB = animations supplémentaires superposées. | sûr |
| `void ModelAnim_Update(O *o)` | `0x020b96f8` | Avance l'animation principale, lance la suivante de la file à la fin, mélange avec l'ancienne en 4 étapes et fait boucler les animations supplémentaires. | sûr |
| `void ModelAnim_Unload(u8 *arg0)` | `0x020b98f4` | Retire toutes les animations, décharge le modèle et remet à zéro la table d'animations et la file ; l'objet peut ensuite recevoir un autre modèle. | sûr |
| `void ModelAnim_Load(Func020b9a24Obj *arg0, s32 arg1, s32 arg2, s16 arg3)` | `0x020b9a24` | Charge le modèle arg1 et lui associe la table d'animations arg2 (arg3 entrées de 6 octets : identifiant, fichier). | sûr |
| `void *ModelAnim_Dtor(u8 *arg0)` | `0x020b9a54` | Destructeur du modèle animé : débranche et libère toutes ses animations, puis détruit le modèle. | sûr |
| `void *ModelAnim_Ctor(void *arg0)` | `0x020b9b84` | Construit un modèle animé vide (0xC0 octets, placé en +0x14C des acteurs 3D) : vitesse 1.0, aucune animation, mélange activé. | sûr |
