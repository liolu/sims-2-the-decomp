# Images 3D

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

`Render3D_BeginFrame` (`0x020bc93c`) et `Render3D_EndFrame` (`0x020bc8dc`) encadrent le dessin. Les modèles (`Model_...`, `ModelAnim_...`) sont au format NitroSystem ; les fonctions `NNS_G3d...` et `G3...` sont celles de Nintendo.

### Pour un mod

- **Contours, antialiasing, transparence, lumières** : `Render3D_SetOption` (`0x020bc598`). Les quatre lumières sont à +0x1C0 du moteur 3D (`[0x0213f98c]`), 0x10 octets chacune.
- **Montrer ou cacher une partie d'un modèle** : `ModelAnim_SetNodeVisible` (`0x020b8fa4`) (coiffures, vêtements).
- **Changer la peau d'un personnage** : `TexImage_LoadRawWithPalette` (`0x020bd908`) puis `ModelRes_SetImage` (`0x020bbee0`) (à +0x1A4 de l'acteur) : une palette de 0x200 octets, puis 64 × 64 pixels en 256 couleurs.
- **Éclairage des salles selon l'heure** : `RoomLight_Update` (`0x02085d3c`).

## Toutes les fonctions

209 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [itcm](#itcm).

### main

Module principal, toujours chargé, 200 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void ActorList_DrawShadows(void *arg)` | `0x0200fc08` | Dessine l'ombre ronde (liste gShadowDisplayList (0x021178d4)) sous les personnages portant le drapeau 0x800000, orientée selon la lumière ; seulement dans les menus 2 et 9. | sûr |
| `void CModelAnimActor_Draw(Obj *o)` | `0x020110d0` | Dessine le modèle 3D animé : position, rotation, échelle, trois lumières (+0x138) et transparence (+0x210). | sûr, original |
| `void CModelAnimActor_UpdateOcclusionFade(u8 *arg0)` | `0x020112b0` | Rend progressivement transparent l'acteur situé entre la caméra et le joueur : alpha +0x210 de 0 à 0x1F, par pas de 3. | sûr |
| `void CModelAnimActor_SetModel(void *arg0, s16 arg1, s16 arg2, void *arg3)` | `0x0201180c` | Charge le modèle selon le type et l'id de l'acteur : tables de 8 octets gCharacterModels (0x02118310) (personnages), gDoorModels (0x0211cc3c) (portes) et gObjectModels (0x0211cd2c) (objets). | sûr |
| `s32 CBlurController_GetParams(s32 arg0)` | `0x0202aa30` | Renvoie l'adresse des paramètres du contrôleur du flou, rangés en +0x18. | sûr, original |
| `s32 CBlurController_OnMessage(void)` | `0x0202aa38` | Le contrôleur du flou ne réagit à aucun message : renvoie toujours 0. | sûr, original |
| `void CBlurController_Update(Obj *o)` | `0x0202aa40` | Place l'acteur flou près de la cible (+0x28) : décalage local +0x2C tourné avec elle, puis avancé vers la caméra de la distance +0x38. | sûr, original |
| `void *CBlurController_Ctor(void *arg0, void *arg1)` | `0x0202ad3c` | Constructeur du contrôleur du flou : type 69 (0x45), puis copie des paramètres reçus par SetParams. | sûr |
| `void Particle_EmitFalling(u8 *arg0)` | `0x02049cdc` | Émet des particules qui tombent autour du joueur, à ±20 unités et à 23 de hauteur. | sûr |
| `u8 *Particle_FallingEmitterCtor(u8 *arg0, u32 *arg1, s32 arg2, s32 arg3)` | `0x02049ed4` | Construit un émetteur de particules tombantes : textures, cadence, durée de vie et fonction de mouvement Particle_StepFalling. | sûr |
| `void Particle_EmitProjectiles(u8 *arg0)` | `0x02049fc0` | Émet des projectiles devant l'acteur +0x1D0 tant que l'émetteur est actif (+0x1D4). | sûr |
| `void *Particle_ProjectileEmitterCtor(u8 *arg0, s32 *arg1, s32 arg2, s32 arg3)` | `0x0204a1d8` | Construit un émetteur de projectiles (texture 0x21D4) attaché à un acteur. | sûr |
| `void Particle_EmitRising(u8 *arg0)` | `0x0204a2c8` | Émet des particules qui montent depuis la position de l'émetteur, avec un écart tiré au hasard. | sûr |
| `u8 *Particle_RisingEmitterCtor(u8 *arg0, s32 *arg1, s32 arg2, s32 arg3)` | `0x0204a478` | Construit un émetteur de particules montantes, dont le mouvement est Particle_StepRising. | sûr |
| `s32 Particle_EmitterDtor(s32 arg0)` | `0x0204a550` | Détruit un émetteur : le retire de la liste, supprime ses particules et libère ses textures. | sûr |
| `Obj *Particle_EmitterCtor(Obj *o, Fx32 a, s32 b, const Vec3 *p, Fx32 c, u16 *ids, u32 n)` | `0x0204a588` | Constructeur commun des émetteurs : position +0, cadence +0x1C, vie +0x20, durée +0x44 (-1 = infinie), textures +0x48. | sûr |
| `void Particle_UnregisterEmitter(u8 *obj)` | `0x0204a6ec` | Retire l'émetteur arg0 du tableau global des émetteurs mis à jour chaque image. | sûr |
| `void Particle_KillByEmitter(s32 arg0)` | `0x0204a794` | Supprime toutes les particules vivantes créées par l'émetteur arg0. | sûr |
| `void Particle_Shutdown(void)` | `0x0204a818` | Libère les tableaux d'émetteurs et de particules du système de particules. | sûr |
| `void Particle_UpdateAndDraw(void)` | `0x0204a9a4` | Met à jour les émetteurs, fait avancer chaque particule vivante puis la dessine en 3D. | sûr |
| `void Particle_RegisterEmitter(u32 arg0)` | `0x0204aaac` | Inscrit l'émetteur arg0 dans une place libre du tableau global des émetteurs. | sûr |
| `void Particle_Spawn(volatile u32 *a, u32 *b, u32 *c, volatile s32 d, s32 e, s32 f, s32 g, u8 h)` | `0x0204ab38` | Crée une particule dans une place libre avec position, vitesse, durée de vie et émetteur d'origine. | sûr |
| `void Particle_Init(s32 arg0, s32 arg1)` | `0x0204ac54` | Alloue le système de particules pour arg0 émetteurs et arg1 particules (2 et 80 dans le jeu). | sûr |
| `s32 Particle_StepFalling(Obj *o)` | `0x0204ad98` | Fait avancer d'une image une particule tombante, selon sa vitesse et sa durée de vie. | sûr |
| `s32 Particle_StepProjectile(Shot *o)` | `0x0204ae38` | Fait avancer un projectile et touche tout acteur à moins de 4 unités : compteur +0x148, son 0x101, drapeaux 0x10 ou 0x2A. | sûr |
| `s32 Particle_StepRising(Obj *o)` | `0x0204b594` | Fait avancer d'une image une particule montante, selon sa vitesse et sa durée de vie. | sûr |
| `void Light_SumDirections(u8 *arg0, u8 *arg1, u8 *arg2)` | `0x0204b698` | Cherche la lumière de salle proche de la position arg1 et ajoute sa direction au vecteur arg2. | sûr |
| `Obj *Light_FindInRange(void *arg0, Node *list, const Vec3 *pos, Node **out)` | `0x0204b718` | Renvoie la première lumière de salle dont le rayon atteint la position arg2 ; *arg3 garde la suite de la recherche. | sûr |
| `void Light_ApplyToActor(void *arg0, void *arg1)` | `0x0204b8a8` | Règle la lumière matérielle 3 d'après les lumières proches de l'acteur, ou la lumière disco pendant une fête (drapeau 0x865). | sûr |
| `void Light_SetDiscoLight(u8 *o, s32 idx)` | `0x0204ba60` | Donne à la lumière matérielle arg1 une couleur et une direction animées au tempo de la musique. | sûr |
| `s32 Light_Create(s32 a0, s32 a1, s32 a2, W a3, s32 a4)` | `0x0204bff0` | Crée une lumière de salle : position arg1, couleur arg2, rayon extérieur arg3 et intérieur arg4 (26 au plus). | sûr |
| `void Light_DestroyAll(void)` | `0x0204c054` | Détruit toutes les lumières ponctuelles de la salle (liste gRoomLights (0x0213d754)). | sûr |
| `void Light_ApplyPointLight(s32 *o, s32 idx, s32 *tgt)` | `0x0204c0d4` | Règle la lumière matérielle arg1 selon la distance entre la lumière ponctuelle arg0 et la cible arg2. | sûr |
| `void Light_AddDirection(void *arg0, s32 unused, void *arg2, void *arg3)` | `0x0204c4a0` | Si arg2 est dans le rayon (+0x18) de la lumière arg0, ajoute au vecteur arg3 la direction unitaire de la lumière vers ce point. | sûr |
| `s32 Light_Dtor(s32 arg0)` | `0x0204c564` | Destructeur d'une lumière ponctuelle : la retire de la liste globale gRoomLights (0x0213d754). | sûr |
| `void *Light_Ctor(void *arg0, void *arg1, void *arg2, volatile s32 arg3, volatile s32 arg4, ...)` | `0x0204c5a4` | Construit une lumière : position +0, couleur +0xC, rayon extérieur +0x18, intérieur +0x1C et leurs inverses ; refusée au-delà de 26. | sûr |
| `void Particle_CreateProjectileEffect(void **arg0, u32 *arg1)` | `0x02082f74` | Crée l'effet 3 : émetteur de projectiles, image 0x21D4, attaché à l'acteur donné par *arg1 (+0x1D0), l'arme à eau dans la salle. | sûr |
| `void Particle_CreateDualRisingEffect(void **arg0, s32 *arg1)` | `0x02082fe4` | Crée l'effet 2 : particules montantes avec les images 0xD26 et 0xD25 ; arg1 = {acteur suivi, durée}. | sûr |
| `void Particle_CreateFlameEffect(void **arg0, u8 *arg1)` | `0x020830a0` | Crée l'effet 1 : particules montantes, image 0x1D91, utilisé par le contrôleur de flamme ; arg1 = {acteur suivi, durée en images}. | probable |
| `void Particle_CreateFallingEffect(void **out)` | `0x02083118` | Crée l'effet 0 : particules qui tombent, image 0x1D92, position de départ nulle ; écrit l'émetteur dans *arg0. | sûr |
| `void Particle_UpdateProjectileEffect(void)` | `0x02083178` | Mise à jour de l'effet 3 (table gParticleUpdateFuncs (0x02121db8)) : émet de nouveaux projectiles. | sûr |
| `void Particle_UpdateDualRisingEffect(void)` | `0x02083184` | Mise à jour de l'effet 2 (table gParticleUpdateFuncs (0x02121db8)) : émet de nouvelles particules montantes. | sûr |
| `void Particle_UpdateFlameEffect(void *arg0)` | `0x02083190` | Mise à jour de l'effet 1 : émet des particules montantes et diminue sa durée restante (+0x44). | sûr |
| `void Particle_UpdateFallingEffect(void)` | `0x020831b4` | Mise à jour de l'effet 0 (table gParticleUpdateFuncs (0x02121db8)) : émet de nouvelles particules qui tombent. | sûr |
| `void Particle_DestroyEffects(void **arg0)` | `0x020831c0` | Détruit les deux effets de particules de la salle (arg0 = tableau gParticleEffects (0x0213e56c)) et vide leurs places. | sûr |
| `void Particle_UpdateEffects(s32 *arg0)` | `0x02083218` | Met à jour les deux effets de la salle, supprime ceux dont la durée +0x44 est nulle, puis anime et dessine les particules. | sûr |
| `void Particle_ResetEffects(void **arg0)` | `0x02083290` | Supprime les effets en cours et prépare le système pour 2 émetteurs et 80 particules. | sûr |
| `u8 Particle_StartEffect(void **arg0, s32 arg1, s32 arg2)` | `0x020832f4` | Démarre l'effet arg1 (0 à 3, table gParticleStartFuncs (0x02121dc8)) avec les paramètres arg2 dans une place libre ; renvoie la place, ou 2 si tout est pris. | sûr |
| `u32 Particle_FindEffect(s32 *arg0, s32 arg1)` | `0x02083348` | Cherche l'effet de type arg1 parmi les deux places ; renvoie son numéro, ou 2 s'il est absent. | sûr |
| `void Particle_EffectsCtor(s32 arg0)` | `0x02083380` | Constructeur du tableau des deux effets de la salle : le vide et l'enregistre dans gParticleEffects (0x0213e56c). | sûr |
| `void RoomLight_Apply(Obj *o, s32 idx)` | `0x020856f4` | Applique au rendu 3D l'éclairage arg1 de la salle (0 ou 1) : directions et couleurs des lumières, ambiante ; 2 = tout noir avec la couleur d'émission. | sûr |
| `void RoomLight_Interpolate(void *self, Func02085954Track *a, Func02085954Key *out, Func02085954Fx t)` | `0x02085954` | Calcule l'éclairage arg2 à l'heure arg3 (0 à 1 sur la journée) entre les deux clés voisines de la piste arg1 : couleurs et trois directions normalisées. | sûr |
| `void RoomLight_CopyLight(u8 *arg0, u8 *arg1)` | `0x02085cf8` | Copie une lumière de l'éclairage de salle : couleur u16 puis direction de trois Fx32, de arg1 vers arg0. | sûr |
| `void RoomLight_Update(Obj *o)` | `0x02085d3c` | Recalcule les deux éclairages de la salle selon l'heure du jeu (State+0x4800) divisée par 86400 secondes. | sûr |
| `void RoomLight_Load(u8 *arg0, s32 arg1)` | `0x02085df8` | Choisit les pistes d'éclairage de la salle arg1 (table gRoomLightTracks (0x02121efc), 0x10 octets par salle ; 0x21 et plus = réglages de menus) et les calcule pour l'heure actuelle. | sûr |
| `void RoomLight_Ctor(u8 *arg0)` | `0x02085f24` | Constructeur de l'éclairage de salle (World+0x100) : couleurs blanches, directions nulles, aucune piste. | sûr |
| `void World_ApplyRoomLight(s32 arg0)` | `0x02086064` | Applique l'éclairage de salle numéro arg1 avant le dessin d'un acteur ; arg0 = World, éclairage en +0x100. | sûr |
| `void CollisionFade_RenderCallback(Obj *o)` | `0x020b8994` | Rappel appelé avant chaque matériau du décor : si le nœud courant appartient à un groupe CollisionN_M, remplace l'alpha du polygone par celui du groupe (0 à 31). | sûr |
| `s32 CollisionFade_SetSpecialNodes(void *arg0, s8 arg1, s8 arg2, s8 arg3)` | `0x020b8a9c` | Enregistre deux nœuds du décor (arg1, arg2) et un indicateur arg3 : leur alpha est limité à 13 si l'indicateur est actif, sinon forcé à 0. | sûr |
| `s32 CollisionFade_CollectNodes(u8 *arg0, s32 arg1)` | `0x020b8ab0` | Cherche dans le modèle du décor les nœuds nommés Collision&lt;N>_0, Collision&lt;N>_1... et range leurs numéros par groupe si arg1 est non nul ; renvoie le nombre de groupes. | sûr |
| `void CollisionFade_BuildGroups(void *arg0)` | `0x020b8c18` | Alloue une entrée de 0x14 octets par nœud du modèle de décor, puis la remplit avec les groupes de nœuds Collision&lt;N>_&lt;M>. | sûr |
| `void CollisionFadeGroup_Ctor(void *arg0)` | `0x020b8c9c` | Initialise un groupe de nœuds du décor : alpha 31 (opaque), aucun nœud. | sûr |
| `void CollisionFade_Install(void *arg0)` | `0x020b8cb4` | Branche le rappel de transparence sur l'objet de rendu du décor (commande matériau) s'il existe des groupes et s'il n'est pas déjà branché. | sûr |
| `void CollisionFadeGroup_Dtor(void)` | `0x020b8d28` | Destructeur vide d'un groupe de nœuds du décor ; il ne fait rien et sert à la libération du tableau. | sûr |
| `void *CollisionFade_Dtor(void *arg0)` | `0x020b8d2c` | Retire le rappel de transparence du décor s'il est branché et libère le tableau des groupes de nœuds. | sûr |
| `void CollisionFade_Ctor(void *arg0, s32 arg1)` | `0x020b8d80` | Prépare la gestion de transparence du décor pour le modèle arg1 : aucun groupe, rappel non branché, nœuds spéciaux à 0xFF (aucun). | sûr |
| `s32 ModelRes_LoadPaletteData(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5)` | `0x020bbcf0` | Remplace en mémoire vidéo la palette arg1 du modèle : arg2 = couleurs, arg3 = taille, arg4 = décalage ; arg5 non nul = copie immédiate, sinon mise en file. | sûr |
| `s32 ModelRes_LoadTextureData(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4)` | `0x020bbde8` | Remplace en mémoire vidéo les pixels de la texture arg1 du modèle : arg2 = données, arg3 = taille ; arg4 non nul = copie immédiate, sinon mise en file. | sûr |
| `void ModelRes_SetImage(void *arg0, s32 arg1)` | `0x020bbee0` | Habille le modèle avec l'image arg1 à la place de sa texture d'origine : crée un CVRAMImage au premier appel, ensuite recharge seulement les données. | sûr |
| `s32 CVRAMObject_Load(void *arg0)` | `0x020bc044` | Version de base du chargement en mémoire vidéo : marque seulement l'objet comme chargé (+0x10) et renvoie 1. | sûr, original |
| `s32 CVRAMObject_Unload(void *arg0)` | `0x020bc054` | Version de base du déchargement : marque seulement l'objet comme non chargé (+0x10) et renvoie 1. | sûr, original |
| `s32 CVRAMObject_Reload(void)` | `0x020bc064` | Version de base du rechargement des données vidéo : ne fait rien et renvoie 1. | sûr, original |
| `void ModelRes_Unload(void *arg0)` | `0x020bc06c` | Détache la texture du modèle, diminue son compteur de partage, la retire de la mémoire vidéo au dernier usage et rend le fichier. | sûr |
| `void ModelRes_Load(void *arg0, u16 arg1)` | `0x020bc1a8` | Charge le fichier de modèle arg1 (NSBMD) et ses textures en mémoire vidéo, ou partage ceux déjà chargés, puis règle les matériaux. | sûr |
| `s32 *ModelRes_Dtor(s32 *arg0)` | `0x020bc424` | Destructeur d'une ressource de modèle : la décharge si un fichier est chargé et renvoie l'objet. | sûr |
| `void ModelRes_Ctor(T14 *p)` | `0x020bc448` | Initialise une ressource de modèle vide : aucun fichier, aucune texture, numéro de fichier 0xFFFF. | sûr |
| `s32 CVRAMObject_IsLoaded(void *arg0)` | `0x020bc46c` | Renvoie 1 si l'objet est chargé en mémoire vidéo (octet +0x10 non nul), sinon 0. | sûr, original |
| `void TexPalette_Release(void *arg0)` | `0x020bc480` | Vide la palette d'une image de texture : pointeur et taille à zéro, fichier 0xFFFF, non chargée. | sûr |
| `void TexPalette_SetSize(void *arg0, s16 arg1)` | `0x020bc4a0` | Fixe la taille en octets de la palette d'une image de texture (champ +4). | sûr |
| `s32 TexPalette_SetData(void *arg0, s32 arg1, s16 arg2)` | `0x020bc4a8` | Donne à la palette un pointeur de couleurs arg1 et sa taille arg2 en octets ; renvoie toujours 1. | sûr |
| `s32 TexPalette_Load(void *arg0, s16 arg1)` | `0x020bc4b8` | Charge la palette depuis le fichier de jeu arg1, avec sa taille arrondie à 4 octets ; renvoie 0 si le fichier manque. | sûr |
| `void TexPalette_Dtor(void *arg0)` | `0x020bc508` | Destructeur de palette d'image : remet tous les champs à vide sans libérer de fichier. | sûr |
| `void *TexPalette_Ctor(void *arg0, u32 arg1)` | `0x020bc528` | Construit une palette d'image vide, ou chargée depuis le fichier arg1 s'il est différent de 0xFFFF. | sûr |
| `void Render3D_SetOption(u8 *arg0, s32 arg1, s32 arg2)` | `0x020bc598` | Change une option du moteur 3D : arg1 = 0 contours, 1 mode d'ombrage, 2 anticrénelage, 3 transparence, 4 test alpha, 5 à 8 lumières 0 à 3 ; arg2 = valeur. | sûr |
| `void Render3D_ApplyLights(Func020bc86cObj *arg0)` | `0x020bc86c` | Envoie au matériel la direction et la couleur de chaque lumière active parmi les 4 (entrées de 0x10 octets en +0x1C0). | sûr |
| `void Render3D_EndFrame(void *arg0)` | `0x020bc8dc` | Termine le rendu 3D de l'image : remet la matrice de base à l'identité, vide le tampon de commandes et efface l'indicateur d'image en cours. | sûr |
| `u32 Render3D_BeginFrame(void *arg0)` | `0x020bc93c` | Commence le rendu 3D de l'image : réinitialise le moteur, envoie les matrices de projection et de vue et remet à zéro le numéro de polygone (+0x78C). | sûr |
| `void Render3D_ResetVramTransfers(s32 arg0)` | `0x020bc9cc` | Réinitialise, interruptions coupées, la file des copies vers la mémoire vidéo (24 tâches en +0x600) ; annule les transferts en attente. | sûr |
| `void Render3D_SetVramMode(u8 *arg0, u32 arg1, s32 arg2)` | `0x020bc9f8` | Répartit les banques vidéo selon le mode arg1 : 1 à 3 = 3D avec textures (384 ou 256 Ko), 4 = 2D seule, 5 = vidéo ; arg2 = place des textures compressées 4x4. | sûr |
| `void Render3D_Init(u8 *arg0)` | `0x020bcd60` | Démarre le moteur 3D au lancement du jeu : NitroSystem, brillance, anticrénelage, transparence, 4 lumières, couleur de fond et mode vidéo 4. | sûr |
| `s32 Render3D_Dtor(s32 arg0)` | `0x020bcf74` | Destructeur du moteur 3D : rend le tampon de commandes de géométrie et détruit la vue 3D. | sûr |
| `Obj *Render3D_Ctor(Obj *o)` | `0x020bcf94` | Construit le moteur 3D global gRenderer (0x0213f98c) : vue par défaut, 8 couleurs de contour (+0x1B0) et 4 lumières de couleur (+0x1C0). | sûr |
| `s32 CNNSG3dResTex_Unload(void *arg0)` | `0x020bd2b4` | Détache les textures et palettes de la ressource NitroSystem, libère leur place en mémoire vidéo et marque l'objet comme non chargé. | sûr, original |
| `void CNNSG3dResTex_QueueUpload(u8 *arg0)` | `0x020bd354` | Met en file les copies vers la mémoire vidéo des textures, textures compressées 4x4 et palettes de la ressource, puis les marque comme chargées. | sûr |
| `s32 CNNSG3dResTex_Load(u8 *arg0, s32 arg1)` | `0x020bd468` | Réserve la mémoire vidéo des textures et palettes d'un modèle et les copie ; arg1 non nul = copie immédiate, sinon file d'attente. Renvoie 0 si la place manque. | sûr, original |
| `void Model_DrawSingleShape(void *arg0)` | `0x020bd608` | Dessine seulement le premier matériau et la première forme du modèle, après réglage de ses bits de lumière ; utilisé pour les petits modèles d'effets. | sûr |
| `void Model_Draw(Func020bd660Obj *arg0)` | `0x020bd660` | Dessine le modèle, en rebranchant d'abord ses textures si elles sont partagées ; si l'octet +1 est non nul, ne dessine que la première forme. | sûr |
| `void Model_Load(Func020bd700Obj *arg0)` | `0x020bd700` | Charge le fichier de modèle demandé dans la ressource +0x58, prépare l'objet de rendu +4 et marque le modèle comme chargé. | sûr |
| `void Model_Unload(s8 *arg0)` | `0x020bd73c` | Décharge la ressource du modèle (+0x58) et marque le modèle comme non chargé. | sûr |
| `s32 Model_Dtor(s32 arg0)` | `0x020bd75c` | Destructeur du modèle 3D : détruit sa ressource placée en +0x58 et renvoie l'objet. | sûr |
| `Func020BD778Obj *Model_Ctor(Func020BD778Obj *arg0)` | `0x020bd778` | Construit un modèle 3D vide : non chargé, dessin complet, ressource +0x58 initialisée. | sûr |
| `void TexImage_SetHeightCode(void *arg0, s32 arg1)` | `0x020bd7a0` | Convertit la hauteur arg1 (8 à 1024 pixels) en code matériel 0 à 7, rangé en +0x1D ; autre valeur ignorée. | sûr |
| `void TexImage_SetWidthCode(void *arg0, s32 arg1)` | `0x020bd84c` | Convertit la largeur arg1 (8 à 1024 pixels) en code matériel 0 à 7, rangé en +0x1C ; autre valeur ignorée. | sûr |
| `void TexImage_SetPaletteSize(s32 arg0)` | `0x020bd8f8` | Fixe la taille en octets de la palette de l'image de texture (palette placée en +4). | sûr |
| `s32 TexImage_LoadRawWithPalette(s32 *arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3, s32 arg4)` | `0x020bd908` | Charge le fichier brut arg1 en image de arg2 x arg3 pixels au format arg4 ; ses 0x200 premiers octets sont la palette. Sert aux peaux des personnages. | sûr |
| `u8 TexImage_LoadRaw(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)` | `0x020bd960` | Charge des pixels bruts du fichier arg1 et une palette séparée arg2 (0xFFFF = aucune) ; arg3 et arg4 = dimensions, arg5 = format de texture DS. | sûr |
| `void TexImage_LoadPalette(s32 arg0)` | `0x020bda4c` | Charge la palette de l'image de texture depuis un fichier du jeu. | sûr |
| `s32 TexImage_Load(void *arg0, s16 arg1)` | `0x020bda5c` | Charge une image de texture à en-tête : largeur, hauteur, format, puis pixels à +0xC ; calcule la taille et renvoie 1 si réussi. | sûr |
| `void *TexImage_Dtor(void *arg0)` | `0x020bdb24` | Destructeur d'image de texture : vide tous les champs et sa palette, sans rendre les fichiers. | sûr |
| `void *TexImage_Ctor(u8 *arg0, s32 arg1)` | `0x020bdb84` | Construit une image de texture (0x24 octets), vide si arg1 vaut 0xFFFF, sinon chargée depuis ce fichier. | sûr |
| `s32 CVRAMImage_Unload(Unk020be320 *obj)` | `0x020be320` | Libère la texture et la palette de l'image en mémoire vidéo, oublie l'image source et marque l'objet comme non chargé. | sûr, original |
| `s32 CVRAMImage_Reload(u8 *arg0)` | `0x020be39c` | Remet en file la copie de la palette et des pixels de l'image source (+0x14) aux adresses vidéo déjà réservées. | sûr, original |
| `s32 CVRAMImage_Load(Tex *t, s32 now)` | `0x020be414` | Réserve la mémoire vidéo de l'image et de sa palette puis les copie ; arg1 non nul = copie immédiate. Renvoie 0 si la place manque. | sûr, original |
| `void NNS_G3dReleaseMdlSet(UnkResMdlSet *mdlSet)` | `0x020ede08` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `BOOL NNS_G3dBindMdlSet(UnkResMdlSet *mdlSet, UnkResTex *tex)` | `0x020ede74` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dReleaseMdlPltt(UnkResMdl *mdl)` | `0x020edef4` | Fonction de bibliothèque : 3D (NitroSystem). | probable, bibliothèque |
| `BOOL NNS_G3dBindMdlPltt(UnkResMdl *mdl, UnkResTex *tex)` | `0x020edf4c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dReleaseMdlTex(UnkResMdl *mdl)` | `0x020ee094` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `BOOL NNS_G3dBindMdlTex(UnkResMdl *mdl, UnkResTex *tex)` | `0x020ee0fc` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `s32 NNS_G3dPlttReleasePlttKey(void *arg0)` | `0x020ee35c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dPlttLoad(UnkResTex *tex, BOOL execBeginEnd)` | `0x020ee37c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dTexReleaseTexKey(void *arg0, s32 *arg1, s32 *arg2)` | `0x020ee3fc` | Fonction de bibliothèque : 3D (NitroSystem). | probable, bibliothèque |
| `void NNS_G3dTexLoad(UnkResTex *tex, BOOL execBeginEnd)` | `0x020ee434` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dRenderObjRemoveAnmObj(s32 *arg0, M2C_UNK arg1)` | `0x020ee564` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dRenderObjAddAnmObj(s32 arg0, s32 arg1)` | `0x020ee640` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dAnmObjInit(UnkAnmObj *anm, UnkResAnmHeader *resAnm, const UnkResMdlInfo *resMdl, void *resTex)` | `0x020ee878` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `s32 NNS_G3dAnmObjCalcSizeRequired(u8 *arg0, Func020ee924Obj *arg1)` | `0x020ee924` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `M2C_UNK *NNS_G3dGlbGetInvWV(void)` | `0x020ee974` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `M2C_UNK *NNS_G3dGlbGetWV(void)` | `0x020ee9b8` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `M2C_UNK *NNS_G3dGlbGetInvV(void)` | `0x020eea60` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGlbPolygonAttr(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)` | `0x020eeab0` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGlbMaterialColorSpecEmi(s32 arg0, s32 arg1, s32 arg2)` | `0x020eeadc` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGlbMaterialColorDiffAmb(s32 arg0, s32 arg1, s32 arg2)` | `0x020eeb00` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGlbLightColor(s32 arg0, s32 arg1)` | `0x020eeb24` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGlbLightVector(s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020eeb38` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGlbFlushP(void)` | `0x020eebc0` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGlbInit(void)` | `0x020eec00` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `BOOL NNSi_G3dAnmBlendVis(u32 *result, UnkAnmObj *anm, int nodeID)` | `0x020eed6c` | Fonction de bibliothèque : 3D (NitroSystem). | probable, bibliothèque |
| `BOOL NNSi_G3dAnmBlendMat(void *result, UnkAnmObj *anm, int matID)` | `0x020ef154` | Fonction de bibliothèque : 3D (NitroSystem). | probable, bibliothèque |
| `void NNSi_G3dFuncSbc_PRJMAP(NNSG3dRS *rs, u32 opt)` | `0x020ef1b0` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dFuncSbc_ENVMAP(NNSG3dRS *rs, u32 opt)` | `0x020ef544` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dFuncSbc_CALLDL(void *arg0)` | `0x020ef868` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dFuncSbc_BBY(NNSG3dRS *rs, u32 opt)` | `0x020effc0` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dFuncSbc_BB(NNSG3dRS *rs, u32 opt)` | `0x020f0358` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dDraw1Mat1Shp(const NNSG3dResMdl *pResMdl, u32 matID, u32 shpID, BOOL sendMat)` | `0x020f078c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGeBufferOP_N(u32 op, const u32 *args, u32 num)` | `0x020f09a0` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGeSendDL(const void *src, u32 szByte)` | `0x020f0a9c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGeUseFastDma(s32 arg0)` | `0x020f0b68` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGeWaitSendDL(void)` | `0x020f0b84` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGeFlushBuffer(void)` | `0x020f0b9c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `s32 NNS_G3dGeReleaseBuffer(void)` | `0x020f0c1c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGeSetBuffer(s32 *arg0)` | `0x020f0c48` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dInit(void)` | `0x020f0c68` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dGetCurrentMtx(s32 arg0, s32 arg1)` | `0x020f0c9c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dFreeAnmObj(void)` | `0x020f0d40` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dAllocAnmObj(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020f0d4c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dMdlSetMdlAlpha(NNSG3dResMdl *mdl, u32 matID, u32 alpha)` | `0x020f0d74` | Fonction de bibliothèque : 3D (NitroSystem). | probable, bibliothèque |
| `void NNSi_G3dModifyPolygonAttrMask(NNSG3dResMdl *mdl, BOOL enable, u32 flag)` | `0x020f0dbc` | Fonction de bibliothèque : 3D (NitroSystem). | probable, bibliothèque |
| `void NNSi_G3dModifyMatFlag(NNSG3dResMdl *mdl, BOOL enable, u32 flag)` | `0x020f0e2c` | Fonction de bibliothèque : 3D (NitroSystem). | probable, bibliothèque |
| `void *NNS_G3dGetTex(void *arg0)` | `0x020f0e9c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `int NNS_G3dGetResDictIdxByName(const NNSG3dResDict *dict, const NNSG3dResName *name)` | `0x020f0eec` | Fonction de bibliothèque : 3D (NitroSystem). | probable, bibliothèque |
| `void *NNS_G3dGetResDataByName(const NNSG3dResDict *dict, const NNSG3dResName *name)` | `0x020f104c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `s32 NNSi_G3dGetTexPatAnmDataByIdx(void *a0, s32 a1)` | `0x020f11c8` | Fonction de bibliothèque : 3D (NitroSystem). | probable, bibliothèque |
| `const NNSG3dResTexPatAnmFV *NNSi_G3dGetTexPatAnmFV(const NNSG3dResTexPatAnm *pPatAnm, u32 idx, u32 frame)` | `0x020f11e4` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void *NNSi_G3dGetTexPatAnmPlttNameByIdx(void *arg0, s32 arg1)` | `0x020f1264` | Fonction de bibliothèque : 3D (NitroSystem). | probable, bibliothèque |
| `void *NNSi_G3dGetTexPatAnmTexNameByIdx(void *arg0, s32 arg1)` | `0x020f1274` | Fonction de bibliothèque : 3D (NitroSystem). | probable, bibliothèque |
| `s32 NNS_G3dGetAnmByIdx(s32 a0, s32 a1)` | `0x020f1284` | Fonction de bibliothèque : 3D (NitroSystem). | probable, bibliothèque |
| `void NNSi_G3dAnmCalcNsBca(M2C_UNK arg0, void *arg1, M2C_UNK arg2)` | `0x020f28b8` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dAnmCalcNsBma(UnkMatAnmResult *result, const UnkAnmObj *obj, u32 dataIdx)` | `0x020f299c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dAnmCalcNsBta(s32 arg0, s32 arg1, s32 arg2)` | `0x020f2dcc` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dAnmCalcNsBtp(s32 arg0, s32 arg1, s32 arg2)` | `0x020f31e0` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dAnmCalcNsBva(s32 *arg0, Func020f346cObj *arg1, s32 arg2)` | `0x020f346c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dAnmObjInitNsBva(UnkAnmObj *obj, const UnkResVisAnm *anm, const UnkResMdl *mdl)` | `0x020f34b0` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dGetJointScaleBasic(void *arg0, void *arg1, s32 arg2, s32 arg3)` | `0x020f34fc` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `s32 NNSi_G3dSendJointSRTBasic(s32 *arg0)` | `0x020f3538` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dGetJointScaleMaya(BoneMatrixRenderData *renderData, NSBXXBoneMatrix::Scaling *scaling, uint8_t *ip, int boneMatrixFlags)` | `0x020f3bdc` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dSendJointSRTMaya(const UnkJntAnmResult *result)` | `0x020f3d30` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dSendTexSRTSi3d(const NNSG3dMatAnmResult *anm)` | `0x020f3e0c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dGetJointScaleSi3d(BoneMatrixRenderData *renderData, NSBXXBoneMatrix::Scaling *scaling, uint8_t *ip, int boneMatrixFlags)` | `0x020f3fd4` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dSendJointSRTSi3d(const UnkJntAnmResult *result)` | `0x020f420c` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dSendTexSRTXsi(u32 *a)` | `0x020f49cc` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void G3_Shininess(s32 arg0)` | `0x020f7c6c` | Fonction de bibliothèque : commandes 3D. | sûr, bibliothèque |
| `void G3_MultMtx43(s32 arg0)` | `0x020f7ca4` | Fonction de bibliothèque : commandes 3D. | sûr, bibliothèque |
| `void G3_LoadMtx43(s32 arg0)` | `0x020f7cc0` | Fonction de bibliothèque : commandes 3D. | sûr, bibliothèque |
| `s32 G3X_GetBoxTestResult(s32 *in)` | `0x020f7d70` | Fonction de bibliothèque : moteur 3D. | sûr, bibliothèque |
| `s32 G3X_GetMtxStackLevelPJ(s32 *level)` | `0x020f7d98` | Fonction de bibliothèque : moteur 3D. | sûr, bibliothèque |
| `s32 G3X_GetMtxStackLevelPV(s32 *level)` | `0x020f7dc4` | Fonction de bibliothèque : moteur 3D. | sûr, bibliothèque |
| `void G3X_InitTable(void)` | `0x020f7df0` | Fonction de bibliothèque : moteur 3D. | sûr, bibliothèque |
| `void G3X_SetClearColor(s32 arg0, s32 arg1, s16 arg2, s32 arg3, s32 arg4)` | `0x020f7ea8` | Fonction de bibliothèque : moteur 3D. | sûr, bibliothèque |
| `void G3X_SetEdgeColorTable(M2C_UNK arg0)` | `0x020f7eec` | Fonction de bibliothèque : moteur 3D. | sûr, bibliothèque |
| `s32 G3X_GetVectorMtx(s32 arg0)` | `0x020f7f04` | Fonction de bibliothèque : moteur 3D. | probable, bibliothèque |
| `s32 G3X_GetClipMtx(s32 arg0)` | `0x020f7f4c` | Fonction de bibliothèque : moteur 3D. | sûr, bibliothèque |
| `void G3X_SetFog(BOOL enable, s32 fogMode, s32 fogSlope, s32 fogOffset)` | `0x020f7f94` | Fonction de bibliothèque : moteur 3D. | sûr, bibliothèque |
| `void G3X_ResetMtxStack(void)` | `0x020f7fe8` | Fonction de bibliothèque : moteur 3D. | sûr, bibliothèque |
| `void G3X_InitMtxStack(void)` | `0x020f8094` | Fonction de bibliothèque : moteur 3D. | sûr, bibliothèque |
| `void G3X_ClearFifo(void)` | `0x020f8144` | Fonction de bibliothèque : moteur 3D. | sûr, bibliothèque |
| `void G3X_Reset(void)` | `0x020f8178` | Fonction de bibliothèque : moteur 3D. | sûr, bibliothèque |
| `void G3X_Init(void)` | `0x020f8200` | Fonction de bibliothèque : moteur 3D. | sûr, bibliothèque |
| `void G3_RotY(s32 arg0, s32 arg1)` | `0x020f835c` | Fonction de bibliothèque : commandes 3D. | sûr, bibliothèque |
| `void G3_RotX(s32 arg0, s32 arg1)` | `0x020f8398` | Fonction de bibliothèque : commandes 3D. | sûr, bibliothèque |

### itcm

ITCM (mémoire rapide), toujours chargé, 9 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void NNSi_G3dFuncSbc_POSSCALE(NNSG3dRS *rs, u32 opt)` | `0x01ffcecc` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dFuncSbc_SHP(NNSG3dRS *rs, u32 opt)` | `0x01ffd380` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dFuncSbc_SHP_InternalDefault(s32 arg0, s32 arg1, s32 arg2)` | `0x01ffd3f8` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dFuncSbc_MAT(NNSG3dRS *rs, u32 opt)` | `0x01ffd4d4` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dFuncSbc_MAT_InternalDefault(u8 *param_1, s32 param_2, s32 param_3, u32 param_4)` | `0x01ffd558` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dFuncSbc_MTX(void *arg0)` | `0x01ffd9c0` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dFuncSbc_NODE(void *arg0)` | `0x01ffda98` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dFuncSbc_RET(u8 *arg0)` | `0x01ffdc24` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
| `void NNSi_G3dFuncSbc_NOP(u8 *arg0)` | `0x01ffdc50` | Fonction de bibliothèque : 3D (NitroSystem). | sûr, bibliothèque |
