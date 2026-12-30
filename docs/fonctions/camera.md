# Caméra

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

La caméra est la structure fixe `0x02139fb4` : position à +0, angles à +0xC, état à +0x264 (1 fixe, 3 tourne autour du joueur, 5 et 8 attachée à un acteur, 6 transition, 7 trajet, 9 retour), distance à +0x26C, limites à +0x278 et +0x27C, angle à +0x2B0. `Camera_Update` (`0x020bb914`) la calcule à chaque image, `Camera_UpdateOrbit` (`0x020ba1f0`) quand elle suit le joueur.

### Pour un mod

- **Voir de plus loin** : écrivez la distance juste avant `Camera_UpdateOrbit` (`0x020ba1f0`) ; le jeu la réduit encore s'il y a un mur.
- **Secousse** : `Camera_StartShake` (`0x020b9e8c`) ; **regarder un point** : `Camera_LookAt` (`0x020bb920`).
- **Angle de vue** : +0x88 est la vue 3D (`View3D_...`), avec l'ouverture verticale à +0x178.

```lua
-- caméra plus éloignée du joueur : 70 unités au lieu de 42
nds.hook(0x020ba1f0, function(camera, r1, r2, r3, original)
	nds.write32(camera + 0x26C, 70 * 0x1000)
	return original(camera, r1, r2, r3)
end)
```

## Toutes les fonctions

34 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 34 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `u8 CameraPath_GetPointCount(void *arg0)` | `0x02052388` | Renvoie le nombre de points (+4) du trajet de caméra arg0. | sûr |
| `s32 CameraPath_GetPoint(s32 *arg0, s32 arg1)` | `0x02052390` | Renvoie l'adresse du point arg1 (12 octets chacun) du trajet de caméra arg0. | sûr |
| `void CMap_ResetCamera(void *self, Actor *a, s32 mode)` | `0x0207697c` | Place la caméra en orbite (état 3) derrière l'acteur arg1 à l'entrée d'une salle ; angle différent si arg2 vaut 11. | sûr |
| `void Camera_FocusOnTarget(Vec3 *target)` | `0x02076b60` | Attache la caméra à la position pointée par arg0 avec un décalage de 10 unités en hauteur et une vue de départ inclinée. | sûr |
| `void SocialGame_UpdateCamera(Cam *c)` | `0x020b04b4` | Place la caméra autour du point visé (+0x24) d'après l'angle (+0), la distance (+4) et la hauteur (+8) de l'état arg0. | sûr |
| `void Camera_StartPath(void *arg0, s16 *arg1, s8 arg2, volatile s32 arg3)` | `0x020b9c24` | Lance un trajet de caméra (état 7) : arg1 = points s16 x, y, z de 12 octets, arg2 = nombre de points, arg3 = vitesse ; la place sur le premier point. | sûr |
| `void Camera_UpdateShake(Obj *o)` | `0x020b9cf4` | Fait trembler la caméra par des décalages aléatoires à chaque image ; à la fin, coupe le son et relance les lignes de script +0x2BB et +0x2BC. | sûr |
| `void Camera_StartShake(u8 *arg0, u16 arg1, s32 arg2, u8 arg3, u8 arg4)` | `0x020b9e8c` | Démarre un tremblement de caméra : arg1 = durée en images, arg2 = force (gardée en +0x2AC), arg3 et arg4 = lignes de script de fin ; joue le son 9. | sûr |
| `void Camera_UpdateLookTransition(Obj *o)` | `0x020b9edc` | État 6 : fait glisser le point regardé vers la nouvelle cible à la vitesse +0x2A4, puis relance la ligne de script prévue à l'arrivée. | sûr |
| `void Camera_StartLookTransition(G *g, Vec3 *target, Fx32 w, u8 b)` | `0x020ba100` | Fait passer le regard de la caméra vers la cible arg1 en arg2 images (état 6) ; arg3 = ligne de script à exécuter à l'arrivée. | sûr |
| `void Camera_UpdateOrbit(u8 *o)` | `0x020ba1f0` | État 3, caméra de jeu autour du personnage : L et R tournent (+0x2B0), X et Y changent la distance (+0x26C, bornée par +0x278 et +0x27C). | sûr |
| `void Camera_UpdateReturnToOrbit(Ctl *o)` | `0x020ba598` | État 9 : ramène la caméra vers sa place autour de la cible par pas de 4 unités, puis passe à l'état 3 (caméra de jeu). | sûr |
| `void Camera_UpdateState(Ctl *o)` | `0x020baa58` | Exécute l'état de la caméra (+0x264) : 1 et 4 fixe, 3 orbite, 5 et 8 accrochée à l'acteur +0x238, 6 transition, 7 trajet, 9 retour ; puis tremblement et envoi au moteur 3D. | sûr |
| `u8 *View3D_Copy(u8 *arg0, u8 *arg1)` | `0x020bb378` | Copie une vue 3D complète (position, 5 matrices, plans, champs de vision, rectangle) de arg1 vers arg0 ; envoie la vue de la caméra au moteur 3D. | sûr |
| `void Camera_OnStateChange(u8 *arg0)` | `0x020bb50c` | Appelée après chaque changement d'état : l'état 1 reprend la position et l'angle de départ (+0x24C, +0x258), recalcule le point regardé et arrête le tremblement. | sûr |
| `void Camera_SyncView(Obj *o)` | `0x020bb704` | Recopie position, angles, champ de vision et réglages de la caméra dans sa vue 3D (+0x88) et marque les matrices à recalculer si une valeur a changé. | probable |
| `void Camera_Update(void)` | `0x020bb914` | Met à jour la caméra arg0 pour l'image courante ; simple appel de la machine d'états de la caméra. | sûr |
| `void Camera_LookAt(u8 *o, s32 *p)` | `0x020bb920` | Oriente la caméra vers le point arg1 : calcule l'inclinaison et le cap par arc tangente et garde le point en +0x7C. | sûr |
| `s32 Camera_Dtor(s32 arg0)` | `0x020bbb58` | Destructeur de la caméra : détruit sa vue 3D interne placée en +0x88 et renvoie l'objet. | sûr |
| `Obj *Camera_Ctor(Obj *o)` | `0x020bbb74` | Construit la caméra : état 3, distance 42 (bornes 30 à 70), hauteur 16, regard 9 au-dessus de la cible, pas de zoom 1, pas de rotation 5 degrés. | sûr |
| `void View3D_UpdateFov(u8 *arg0)` | `0x020bdbe0` | Recalcule le champ de vision horizontal (+0x17C) à partir du champ vertical (+0x178) et du rectangle d'affichage (+0x184), si demandé. | sûr |
| `Fx32 Fx_Tan(Fx32 a)` | `0x020bdcf8` | Calcule la tangente d'un angle en radians Fx32, en divisant le sinus par le cosinus lus dans la table gSinTable (0x0212b360). | sûr |
| `s32 Rect_GetHeight(void *arg0)` | `0x020bddac` | Renvoie la hauteur d'un rectangle de 4 entiers : quatrième champ moins deuxième champ. | sûr |
| `void View3D_UpdateProjection(Cam *o)` | `0x020bddbc` | Recalcule la matrice de projection (+0xB0) si elle est marquée à refaire : perspective, ou vue sans perspective si l'octet +0x1AC est non nul. | sûr |
| `s32 View3D_GetProjectionMtx(s32 arg0)` | `0x020be0a8` | Met à jour la matrice de projection au besoin et renvoie son adresse (vue +0xB0). | sûr |
| `void View3D_UpdateViewMtx(u8 *arg0)` | `0x020be0c0` | Recalcule la matrice de vue (+0x70), inverse de l'orientation et de la position de la caméra, si le bit 8 de +0x180 est actif. | sûr |
| `s32 View3D_GetViewMtx(s32 arg0)` | `0x020be1dc` | Met à jour la matrice de vue au besoin et renvoie son adresse (vue +0x70). | sûr |
| `void View3D_Dtor(void)` | `0x020be1f4` | Destructeur vide de la vue 3D ; appelé par ceux de la caméra et du moteur 3D. | sûr |
| `Obj *View3D_Ctor(Obj *o)` | `0x020be1f8` | Construit une vue 3D : champ vertical 45 degrés, plan proche 1, plan lointain 10000, tout marqué à recalculer. | sûr |
| `void CPlacementMenu_ApplyCamera(u8 *o)` | `0x020c0f38` | Place la caméra entre le départ et l'arrivée du mouvement en cours, selon l'avancement +0x68 (0 à 1). | sûr |
| `void CPlacementMenu_LookAtWall(CamMove *o, Actor *a, s32 idx)` | `0x020c1278` | Prépare le mouvement de caméra vers le mur arg2 : point situé à 40 unités devant, 30 au-dessus du sol, tourné vers l'objet arg1. | sûr |
| `s32 Camera_GetRotation(s32 arg0)` | `0x020c161c` | Renvoie l'adresse des 3 angles de la caméra (+0xC). | sûr |
| `void Camera_GetPosition(void)` | `0x020c1624` | Renvoie l'adresse de la position de la caméra, c'est-à-dire l'objet lui-même (+0). | sûr |
| `void CPlacementMenu_PlanToWorld(void *arg0, void *arg1, void *arg2)` | `0x020c2e04` | Convertit un point du plan en pixels (arg2) en position 3D dans la pièce : 8 pixels du plan valent 4 unités, hauteur 0. | sûr |
