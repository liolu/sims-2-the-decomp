# Collisions et déplacements

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

`World_MoveActor` (`0x020877e4`) déplace un acteur contre le décor et les autres acteurs, avec la gravité. Les acteurs ont des formes (`CShape...` : sphère, cylindre, cube) ; `GroundMover_...` garde les pieds au sol (pente +0xC, hauteur de marche +0x10).

### Pour un mod

- **Traverser les murs** : `World_MoveActor` (`0x020877e4`) laisse déjà passer le fantôme (personnage 0x37).
- **Voler** : mettez le drapeau 0x40000 (sans gravité) à +4 de l'acteur.
- **Toucher les objets de plus loin** : `World_ListTargetsByAngle` (`0x02086240`) reçoit la distance en troisième argument.
- **Tester un trajet libre** : `World_SweepBetween` (`0x020872e4`) rend 0x2000 si rien ne gêne.

## Toutes les fonctions

94 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [itcm](#itcm).

### main

Module principal, toujours chargé, 87 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void *CObjBgCollision_CreateShape(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)` | `0x0200b708` | Alloue une forme de collision selon son type (0 sphère, 3 cylindre, 4 cube tourné, 5 cube) et la rattache à l'acteur. | sûr |
| `s32 CObjBgCollision_FindShape(u8 *arg0, s32 arg1, s32 arg2)` | `0x0200b828` | Cherche une forme par genre (+0x14) et identifiant (+0x10), 0x7FFFFFFF servant de joker ; renvoie la forme ou 0. | sûr |
| `s32 CObjBgCollision_GetShape(ValueManager *manager, s32 valueId)` | `0x0200b8a0` | Renvoie la forme de collision numéro arg1 de l'objet arg0 (tableau de pointeurs en +8). | sûr |
| `s32 CObjBgCollision_GetMainShape(void *arg0)` | `0x0200b8ac` | Renvoie la forme de collision principale de l'acteur, rangée en +0xC. | sûr |
| `void CObjBgCollision_UpdateShape(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 a4, s32 a5)` | `0x0200b8b4` | Applique de nouveaux paramètres et la transformation de l'acteur à la forme d'indice donné ; -1 désigne la forme principale. | sûr |
| `void CObjBgCollision_FreeShapes(u8 *arg0)` | `0x0200b954` | Détruit toutes les formes secondaires de l'acteur et libère leur tableau (+8). | sûr |
| `u8 *CObjBgCollision_AddShape(u8 *arg0, s32 arg1, s32 arg2)` | `0x0200b9d0` | Crée une forme (0 sphère, 3 cylindre, 4 cube tourné, 5 cube) et la range à l'indice donné ; -1 remplace la forme principale. | sûr |
| `void CObjBgCollision_AllocShapes(void *arg0, s8 arg1)` | `0x0200bbbc` | Alloue le tableau des formes secondaires (+8) pour la capacité demandée (+6) et remet leur nombre à zéro. | sûr |
| `void *CObjBgCollision_DeletingDtor(void *arg0)` | `0x0200bc10` | Destructeur de CObjBgCollision avec suppression : détruit les formes de l'acteur puis libère la mémoire de l'objet. | sûr, original |
| `u8 *CObjBgCollision_Dtor(u8 *arg0)` | `0x0200bcd0` | Destructeur complet de CObjBgCollision : détruit la forme principale si elle lui appartient et toutes les formes secondaires. | sûr, original |
| `void CObjBgCollision_Ctor(void *arg0)` | `0x0200bd88` | Constructeur de CObjBgCollision, l'ensemble des formes de collision d'un acteur (forme principale en +0xC, tableau en +8), initialement vide. | sûr, original |
| `void CShapeCylinder_UpdateTransform(u8 *arg0, s32 dummy, u8 *arg2, u8 *arg3)` | `0x0200bdb0` | Replace le cylindre de collision d'après la matrice de l'acteur et son décalage local. | sûr, original |
| `void CShapeCylinder_GetBounds(s32 *arg0, s32 *arg1)` | `0x0200be7c` | Calcule les limites min et max en x, y, z du cylindre d'après son rayon (+0x1C) et sa demi-hauteur (+0x18). | sûr, original |
| `void CShapeCube_UpdateTransform(Obj *out, s32 unused, Obj *src, Actor *a)` | `0x0200bee8` | Replace le cube de collision d'après l'acteur et échange ses étendues X et Z quand il est tourné vers 90° ou 270°. | sûr, original |
| `void CShapeCube_GetBounds(u8 *arg0, s32 *arg1)` | `0x0200c11c` | Calcule les limites min et max en x, y, z du cube d'après ses demi-dimensions (+0x18). | sûr, original |
| `void CShapeCube_Ctor(void *arg0)` | `0x0200c188` | Constructeur d'un cube de collision aligné sur les axes (type 5) avec ses demi-dimensions en +0x18. | sûr, original |
| `void CShapeCubeRot_UpdateTransform(s32 *out, s32 unused, s32 *in, u8 *obj)` | `0x0200c1e8` | Replace le cube orienté d'après la matrice de l'acteur en combinant sa rotation propre (+0x24) avec celle de l'acteur. | sûr, original |
| `void CShapeCubeRot_GetBounds(void *arg0, void *arg1)` | `0x0200c334` | Calcule les limites min et max en x, y, z du cube orienté à partir de ses demi-dimensions. | sûr, original |
| `void CShapeCubeRot_Ctor(u8 *arg0)` | `0x0200c3a0` | Constructeur d'un cube de collision orienté (type 4) : demi-dimensions en +0x18 et rotation en +0x24. | sûr, original |
| `void CShapeSphere_UpdateTransform(void *arg0, void *arg1, void *arg2, void *arg3)` | `0x0200c42c` | Replace la sphère de collision d'après la matrice de l'acteur et son décalage local. | sûr, original |
| `void CShapeSphere_GetBounds(s32 *a0, s32 *out)` | `0x0200c4ec` | Calcule les limites min et max en x, y, z de la sphère à partir de son rayon (+0x18). | sûr, original |
| `void CShapeSphere_CtorAt(u8 *arg0, u8 *arg1, s32 *arg2)` | `0x0200c558` | Constructeur d'une sphère de collision (type 0) placée directement à la position donnée, avec son rayon en +0x18. | sûr, original |
| `void CShapeSphere_Ctor(void *arg0)` | `0x0200c5d8` | Constructeur d'une sphère de collision (type 0) : initialise la base CShape et le rayon en +0x18. | sûr, original |
| `u8 CShape_SetParams(void *arg0, void *arg1)` | `0x0200c638` | Copie depuis une image de collision les réglages de la forme : solide (+0x12), identifiant (+0x10), genre (+0x14) et événement sonore (+0x15). | sûr, original |
| `void CShape_UpdateTransform(u8 *arg0, s32 dummy, u8 *arg2, u8 *arg3)` | `0x0200c660` | Recalcule la matrice de l'acteur si elle est périmée (+0xDC), puis déplace la forme à sa position transformée. | sûr, original |
| `void CShape_GetPushDirection(void)` | `0x0200c710` | Malgré son nom, renvoie la direction de contact (Vec3 unitaire) entre deux formes en appelant CShape_CalcPushDirection. | sûr, original |
| `void CShape_Intersects(void)` | `0x0200c71c` | Malgré son nom, teste le chevauchement de cette forme avec une autre en appelant CShape_TestOverlap ; ne détruit rien. | sûr, original |
| `void CShape_CalcPushDirection(s32 *out, Shape *a, Shape *b)` | `0x0200c728` | Calcule la direction unitaire qui sépare deux formes en contact, en choisissant la routine selon le couple de types (+0x13). | sûr |
| `void CShape_PushCylinderCylinder(void *arg0, void *arg1, void *arg2)` | `0x0200c90c` | Direction de contact entre deux cylindres : vecteur unitaire horizontal ou vertical selon leur position relative. | sûr |
| `void CShape_PushCubeCylinder(s32 *out, s32 *a, s32 *b)` | `0x0200c9f4` | Direction de contact entre un cube et un cylindre : normale unitaire de la face du cube la plus proche. | sûr |
| `void CShape_PushSphereCylinder(void *arg0, void *arg1, void *arg2)` | `0x0200cbc8` | Direction de contact unitaire entre une sphère et un cylindre d'après leurs positions, hauteur et rayons. | sûr |
| `Vec3 CShape_PushSphereCube(const Shape *p, const Shape *box)` | `0x0200ccd8` | Direction de contact unitaire entre une sphère et un cube d'après le point du cube le plus proche. | sûr |
| `s32 CShapeCube_IntersectsSegment(const Vec3 &a, const Vec3 &b, const Box &box)` | `0x0200d014` | Teste si le segment allant de arg0 à arg1 traverse la boîte arg2 ; renvoie vrai ou faux. | sûr |
| `s32 CShape_TestOverlap(void *arg0, void *arg1)` | `0x0200d2f4` | Teste si deux formes se chevauchent en choisissant la routine selon le couple de types (+0x13) ; renvoie vrai ou faux. | sûr |
| `s32 CShape_OverlapCylinderCylinder(u8 *arg0, u8 *arg1)` | `0x0200d474` | Teste le chevauchement de deux cylindres : distance horizontale contre somme des rayons, puis recouvrement en hauteur. | sûr |
| `bool CShape_OverlapCubeCylinder(Obj *a, Obj *b)` | `0x0200d564` | Teste le chevauchement d'un cube et d'un cylindre : hauteur, puis distance horizontale au bord du cube. | sûr |
| `s32 CShape_OverlapCubeCube(s32 *arg0, s32 *arg1)` | `0x0200d6e0` | Teste le chevauchement de deux cubes alignés en comparant leurs limites sur les trois axes. | sûr |
| `bool CShape_OverlapSphereCylinder(Obj *a, Cyl *b)` | `0x0200d800` | Teste le chevauchement d'une sphère et d'un cylindre à partir de leurs rayons, positions et demi-hauteur. | sûr |
| `bool CShape_OverlapSphereCube(Obj *a, Box *b)` | `0x0200d9cc` | Teste le chevauchement d'une sphère et d'un cube par la distance au point du cube le plus proche. | sûr |
| `bool CShape_OverlapSphereSphere(Obj *a, Obj *b)` | `0x0200db84` | Teste le chevauchement de deux sphères : distance au carré des centres contre carré de la somme des rayons. | sûr |
| `void ActorList_ResolveMovement(u32 n, Obj **objs)` | `0x02010380` | Résout les collisions des acteurs mobiles reçus avec le décor (personnages et objets 0x11A SCart, 0x105 TumbleWeed), puis ajoute leur vitesse (+0x10). | sûr |
| `void CModelAnimActor_UpdateCollision(u8 *arg0)` | `0x0201166c` | Applique aux formes de collision l'image courante de l'animation (+0x1B8), puis les replace avec la matrice de l'acteur. | sûr, original |
| `void CActorPhysics_SetCollisionAnims(void *arg0, s32 arg1, s32 arg2)` | `0x02014e5c` | Associe à l'acteur la table des collisions animées de son modèle, rangée dans la structure en +0x68. | sûr |
| `Ent *Actor_FindNearestUsePoint(Mgr *m, const Vec3 *pos)` | `0x02014eac` | Renvoie le point d'utilisation (forme de genre 2) de l'acteur le plus proche d'une position donnée, ou 0. | sûr |
| `void CActorPhysics_SetAnimCollision(void *arg0, s32 arg1)` | `0x02014fcc` | Malgré son nom, charge les formes de collision liées à l'animation arg1 d'après la table en +0x6C. | sûr, original |
| `void CActorPhysics_UpdateCollision(void *arg0)` | `0x02015050` | Replace la forme principale et les formes secondaires de l'acteur (+0x24) d'après sa matrice courante. | sûr, original |
| `s32 Collision_LoadTranslateFile(u8 *arg0, s32 arg1)` | `0x02044690` | Charge le fichier de collision arg1 de rom.bin dans arg0 : nombre d'images (+0xA), formes par image (+9), 0xFFFF = aucun. | sûr |
| `void *Collision_FreeTranslateData(void *arg0)` | `0x02044788` | Libère les groupes de formes de collision de arg0 et remet leur nombre à zéro. | sûr |
| `void Collision_TranslateDataCtor(T20 *p)` | `0x020447c8` | Constructeur des données de collision d'un acteur : tout à zéro, fichier 0xFFFF. | sûr |
| `void CCollisionTranslateCylinder_Ctor(void *arg0)` | `0x020447f8` | Constructeur d'une forme de collision cylindre : table virtuelle, centre (+4) et dimensions à zéro. | sûr, original |
| `void CCollisionTranslateCube_Ctor(u8 *arg0)` | `0x02044878` | Constructeur d'une forme de collision cube : table virtuelle, centre (+4) et demi-tailles (+0x18) à zéro. | sûr, original |
| `void CCollisionTranslateCubeRot_Ctor(u8 *arg0)` | `0x020448f8` | Constructeur d'une forme de collision cube tourné : centre (+4), demi-tailles (+0x18) et angles (+0x24) à zéro. | sûr, original |
| `void CCollisionTranslateSphere_Ctor(u8 *arg0)` | `0x0204499c` | Constructeur d'une forme de collision sphère : table virtuelle, centre (+4) et rayon (+0x18) à zéro. | sûr, original |
| `void *Collision_GetTranslateShape(u8 *arg0, s32 arg1)` | `0x02044a1c` | Renvoie la forme arg1 du groupe arg0 selon son type : 0 sphère, 3 cylindre, 4 cube tourné, 5 cube. | sûr |
| `s32 Collision_ParseTranslateShapes(Owner *o, u32 **s, s32 n)` | `0x02044a8c` | Crée arg2 formes du type demandé par arg0 et lit leur centre puis leurs dimensions dans le flux arg1. | sûr |
| `s32 *Collision_TranslateGroupDtor(s32 *arg0)` | `0x02044cb0` | Libère le tableau de formes d'un groupe de collision et renvoie le groupe. | sûr |
| `void Collision_TranslateGroupCtor(void *arg0)` | `0x02044cd4` | Constructeur d'un groupe de formes de collision : pointeur, nombre et type à zéro. | sûr |
| `s32 CCollisionTranslateCylinder_Parse(u8 *arg0, s32 **arg1)` | `0x02044cec` | Lit dans le flux *arg1 un cylindre : champs communs, rayon (+0x18) et demi-hauteur (+0x1C). | sûr, original |
| `s32 CCollisionTranslateCube_Parse(u8 *arg0, void *arg1)` | `0x02044d74` | Lit dans le flux *arg1 un cube : champs communs puis trois demi-tailles à partir de +0x18. | sûr, original |
| `s32 CCollisionTranslateCubeRot_Parse(Obj *o, u8 **p)` | `0x02044e1c` | Lit dans le flux *arg1 un cube tourné : demi-tailles puis trois angles convertis de degrés en radians (+0x24). | sûr, original |
| `s32 CCollisionTranslateSphere_Parse(u8 *arg0, void **arg1)` | `0x02044fa4` | Lit dans le flux *arg1 une sphère : champs communs puis rayon en +0x18. | sûr, original |
| `s32 CCollisionTranslateGeneric_Parse(Unk02045010 *obj, u8 **cursor)` | `0x02045010` | Lit dans le flux *arg1 les champs communs d'une forme de collision, de +0x10 à +0x14. | sûr, original |
| `void CScene_UpdateWallFade(Obj *o, u16 idx)` | `0x02084d8c` | Fait disparaître peu à peu (transparence -3 ou +3 par image, maximum 31) les murs du modèle arg1 placés entre la caméra et le joueur. | sûr |
| `void CScene_UpdateWallFades(void *arg0)` | `0x0208528c` | Met à jour l'effacement des murs pour chaque modèle de la salle qui possède des groupes de collision. | sûr |
| `void World_ListTargetsByAngle(void *self, Ent *target, Fx32 range, NearList *out)` | `0x02086240` | Remplit arg3 avec les acteurs interactifs visibles à moins de arg2 de l'acteur arg1, classés par angle (32 au plus), et désigne celui qui est devant lui (+0x202). | sûr |
| `void World_ListActorsByDistance(void *self, Ent *target, Fx32 range, NearList *out, s32 wantType, s32 wantId)` | `0x0208695c` | Remplit arg3 avec les acteurs à moins de arg2 de l'acteur arg1, du plus proche au plus loin ; arg4 = type et arg5 = id voulus, -1 = tous. | sûr |
| `s32 World_IsNearWaterSource(void *self, Ent *target, Fx32 range)` | `0x02086bf0` | Renvoie 1 si l'acteur arg1 est à portée arg2 d'un point d'eau (toilettes, douche, lavabo, objets 0x60, 0x61, 0x65, 0xB1) ; sert à remplir l'arme à eau (State+0x18 = 100). | sûr |
| `Ent *World_FindNearestActor(void *self, Ent *target, s32 wantType, s32 wantId, Fx32 range, s32 wantKind, s32 filter)` | `0x02086e18` | Renvoie l'acteur le plus proche de arg1 à moins de arg4 ; filtres arg2 = type, arg3 = id, arg5 = état du PNJ (-1 = tous), arg6 = seulement les acteurs utilisables. | sûr |
| `void *World_PickRandomActor(s32 dummy, void *arg1, s32 arg2, s32 arg3)` | `0x020870dc` | Choisit au hasard un acteur de la salle différent de arg1, de type arg2 et d'id arg3 (-1 = tous) ; renvoie 0 si aucun. | sûr |
| `Fx32 World_SweepBetween(Obj *o, const Vec3 *p, const Vec3 *q)` | `0x020872e4` | Déplace une boîte de 4 x 2 x 4 unités du point arg1 au point arg2 contre le décor et renvoie la distance libre (0x2000 = aucun obstacle). | sûr |
| `void World_PlaceOnGround(World *w, Ent *e)` | `0x020873e4` | Pose l'acteur arg1 sur le sol de la salle et le dégage des murs en trois passes. | sûr |
| `void World_MoveActor(void *arg0, void *arg1)` | `0x020877e4` | Déplace l'acteur arg1 selon sa vitesse (+0x10) contre le décor, avec gravité (-0,1875 ou -0,5 dans la salle 0x13) sauf drapeau 0x40000 ; le fantôme (0x37) traverse les murs. | sûr |
| `u16 Room_GetCollisionFile(s32 arg0)` | `0x02088280` | Renvoie l'id rom.bin du maillage de collision de la salle arg0 (u16 +0 de sa description), chargé en CScene+0x38. | sûr |
| `void Box_Translate(s32 *arg0, s32 *arg1, s32 *arg2)` | `0x020d9a4c` | Déplace une boîte alignée sur les axes : arg0 = boîte (xmin, xmax, ymin, ymax, zmin, zmax), arg1 = vecteur ajouté, arg2 = boîte de sortie. | sûr |
| `void Box_FromCenter(s32 *arg0, s32 *arg1, s32 *arg2)` | `0x020d9b00` | Construit une boîte alignée sur les axes dans arg0 à partir du centre arg1 et des demi-tailles arg2, dans l'ordre xmin, xmax, ymin, ymax, zmin, zmax. | sûr |
| `void Collision_GetGroundOffset(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)` | `0x020d9c08` | Cherche le sol sous une boîte (arg2) dans le décor (arg3) et écrit dans arg0 le décalage vertical à appliquer, ou 0 si pente trop forte (arg4) ou acteur gênant (arg1). | sûr |
| `Out Collision_MoveOnGround(Obj *o, Box *box, const Vec3 *dir, void *mesh, const Vec3 *n, s32 minY, s32 down, Fx32 step)` | `0x020d9d04` | Déplace une boîte en glissant sur les obstacles, essaie de monter une marche, puis la recolle au sol. Rend le déplacement, la surface touchée et le plan du sol. | sûr |
| `Fx32 Collision_GetPlaneHeightOffset(const Box *b, const Plane *pl)` | `0x020da048` | Calcule de combien monter ou descendre la boîte arg0 pour que son coin le plus proche touche le plan arg1 ; renvoie 0 si le plan est vertical. | sûr |
| `Slide Collision_SlideMove(Obj *o, const Box *box, const Vec3 &dir, void *mesh)` | `0x020da1a4` | Calcule le déplacement possible d'une boîte en la faisant glisser sur les obstacles, trois plans au plus ; rend le vecteur, la surface et les plans touchés. | sûr |
| `Res Collision_TestActors(Obj *a, const Vec3 *dir)` | `0x020da808` | Déplace provisoirement le corps arg0 du vecteur arg1 et cherche un acteur solide touché sur l'écran courant (drapeau 0x100 ignoré) ; rend normale et distance. | sûr |
| `Res Collision_SweepBoxWithActors(s32 a, Box *box, const Vec3 *dir, void *mesh)` | `0x020daa24` | Teste le trajet d'une boîte (arg1) selon un vecteur (arg2), d'abord contre les acteurs puis contre le décor (arg3) ; rend plan, distance et surface touchés. | sûr |
| `u8 GroundMover_IsOnGround(void *arg0)` | `0x020dac18` | Renvoie l'octet +0x14 du déplaceur (CActor+0x34) : 1 quand l'acteur est posé au sol, sinon 0 et la gravité s'applique. | sûr |
| `void GroundMover_MoveAirborne(s32 *out, s32 *in, s32 a2, s32 a3)` | `0x020dac20` | Déplacement quand l'acteur n'est pas au sol : glisse sur les obstacles, écrit le vecteur dans arg0 et repasse au sol si un plan assez horizontal est touché. | sûr |
| `void GroundMover_Move(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3)` | `0x020dad50` | Déplace un acteur, au sol avec marches et pentes ou en l'air ; écrit le vecteur permis dans arg0 et met à jour sol (+0x14), normale (+0x18) et surface (+0x24). | sûr |
| `void GroundMover_SetBox(void *arg0, s32 arg1)` | `0x020dae48` | Écrit en +4 du déplaceur le pointeur vers la boîte de collision (arg1) à utiliser pour le prochain déplacement. | sûr |
| `void GroundMover_SetBody(s32 *arg0, s32 arg1)` | `0x020dae50` | Écrit en +0 du déplaceur le corps (arg1) à tester contre les autres acteurs ; il n'est pas donné si l'acteur ignore ces collisions. | sûr |
| `void GroundMover_Ctor(Func020dae58Obj *arg0)` | `0x020dae58` | Initialise le déplaceur d'un acteur : corps et boîte à 0, recollage au sol sur 3 unités (+8), pente limite 0xB33 (+0xC), marche d'une unité (+0x10), non posé au sol. | sûr |

### itcm

ITCM (mémoire rapide), toujours chargé, 7 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `s32 CollisionAnim_LoadTrack(s32 *arg0, u16 **arg1, s32 arg2, s32 arg3)` | `0x01ffafdc` | Charge la piste de collisions liée à une animation si son fichier diffère de celui en mémoire (+0xE), et met à jour les nombres d'images et d'entrées. | probable |
| `void CollisionAnim_Unload(void *arg0, s32 arg1)` | `0x01ffb024` | Libère la piste de collisions animées chargée et remet à zéro ses compteurs d'images et d'entrées. | sûr |
| `void CollisionAnim_SetTable(void *arg0, void *arg1, u16 arg2)` | `0x01ffb068` | Associe la table des collisions animées du modèle (6 octets par animation, fichier en +4, 0xFFFF = aucun) et note si l'une d'elles existe. | sûr |
| `void CollisionAnim_CreateShapes(u8 *arg0, VA *arg1)` | `0x01ffb0d8` | Crée dans le CObjBgCollision de l'acteur les formes nécessaires à la piste de collisions chargée. | probable |
| `void CollisionAnim_ApplyFrame(Obj *o, A *a, s32 x, s32 k)` | `0x01ffb104` | Recopie l'image demandée de la piste dans les formes de collision : pas de 0x24 octets pour les types 0, 3 et 5, de 0x30 pour le cube tourné (4). | sûr |
| `void Collision_SweepBox(void)` | `0x01ffc54c` | Point d'entrée du balayage d'une boîte contre un maillage de collision ; passe directement la main à Collision_SweepBoxTree. | sûr |
| `void Collision_SweepBoxTree(Mesh *mesh, const Box *b, const Vec3 &dir, Hit *res)` | `0x01ffc558` | Déplace la boîte arg1 selon la direction arg2 dans l'arbre BSP du maillage arg0 et renvoie le plan touché, la feuille et la distance ; gCollisionStack (0x027e14a8) = aucun contact. | sûr |
