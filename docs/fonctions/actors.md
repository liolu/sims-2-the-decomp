# Acteurs

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Tout ce qui bouge est un `CActor` : le joueur, les personnages, les objets. Champs utiles : +4 drapeaux (1 visible, 0x40000 sans gravité, 0x2000000 en pause), +0xA numéro, +0xC type (1 joueur, 2 personnage, 3 sortie, 0xB objet), +0x10 vitesse, +0x78 position X, Y, Z, +0x84 angles, +0x90 taille, +0x130 interaction, +0x210 transparence.

### Pour un mod

- **Trouver un acteur** : `World_FindActor` (`0x02087268`) (type, numéro), `World_FindNearestActor` (`0x02086e18`).
- **Changer ce que fait un personnage ou un objet** : `CActorCharacter_InitBehaviour` (`0x0200ad3c`) et `CActorObject_InitBehaviour` (`0x02011e04`) associent chaque numéro à ses contrôleurs et à son interaction.
- **Taille** : les trois valeurs à +0x90 valent 0x1000 en temps normal.

```lua
-- personnages géants (sauf le joueur)
nds.hook(0x0200b448, function(objet, npc, r2, r3, original)
	local acteur, r = original(objet, npc, r2, r3)
	for i = 0, 2 do nds.write32(acteur + 0x90 + i * 4, 0x1800) end
	return acteur, r
end)
```

## Toutes les fonctions

32 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 32 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CActor_Draw(void)` | `0x0200a97c` | Version vide du dessin d'un acteur, partagée par CActor, CActorPhysics et CActorScriptVarMonitor. | sûr, original |
| `M2C_UNK **CActor_BaseDtor(M2C_UNK **arg0)` | `0x0200a980` | Destructeur de base de CActor : retire l'acteur de la liste de l'écran courant (gActorLists (0x027e0014)). | sûr, original |
| `M2C_UNK **CActor_DeletingDtor(M2C_UNK **arg0)` | `0x0200a9c4` | Destructeur de CActor avec suppression : retire l'acteur de la liste de l'écran puis libère sa mémoire. | sûr, original |
| `M2C_UNK **CActor_Dtor(M2C_UNK **arg0)` | `0x0200aa10` | Destructeur complet de CActor : retire l'acteur de la liste de l'écran courant, sans libérer sa mémoire. | sûr, original |
| `void *CActor_Ctor(void *arg0)` | `0x0200aa54` | Constructeur de CActor : fixe drapeaux (+4), identifiant (+0xA), type (+0xC) et ajoute l'acteur à la liste de l'écran courant. | sûr, original |
| `void CActorCharacter_Update(Func0200ABD8Obj *arg0)` | `0x0200abd8` | Mise à jour d'un personnage : appelle CModelAnimActor_Update puis met à jour l'objet de bulle ou d'émotion en +0x214. | sûr, original |
| `void *CActorCharacter_BaseDtor(void *arg0)` | `0x0200ac14` | Destructeur de base de CActorCharacter : détruit l'objet de bulle ou d'émotion (+0x214) puis appelle celui de CModelAnimActor. | sûr, original |
| `void *CActorCharacter_DeletingDtor(void *arg0)` | `0x0200ac74` | Destructeur de CActorCharacter avec suppression : nettoie bulle et modèle, puis libère la mémoire du personnage. | sûr, original |
| `void *CActorCharacter_Dtor(void *arg0)` | `0x0200acdc` | Destructeur complet de CActorCharacter : nettoie l'objet de bulle et le modèle, sans libérer la mémoire. | sûr, original |
| `void CActorCharacter_InitBehaviour(u8 *a)` | `0x0200ad3c` | Donne son comportement au personnage selon son id : contrôleur 7 pour le joueur, contrôleur 5 et interaction (+0x130) pour un PNJ, gardien, commerçant, shérif, vache ou fantôme. | sûr |
| `u8 *CActorCharacter_Ctor(u8 *arg0, s32 arg1)` | `0x0200b448` | Constructeur de CActorCharacter : arg = identifiant du personnage ; crée modèle, cylindre de collision, gestionnaire de 10 contrôleurs et comportement. | sûr, original |
| `void *CActorCharacter_CtorForHero(u8 *arg0, s32 arg1)` | `0x0200b5a8` | Variante du constructeur de CActorCharacter appelée par CActorHero : mêmes modèle, collision et contrôleurs que pour les PNJ. | sûr, original |
| `void ActorList_UpdateAttachedObjects(void *arg)` | `0x02010058` | Place les deux objets tenus par chaque acteur (+0x1C) sur ses points d'attache, formes de genre 2 et d'identifiants 0 et 1. | sûr |
| `void ActorList_DestroyAll(void **arg0)` | `0x020105d0` | Détruit tous les acteurs de la liste reçue et la laisse vide. | sûr |
| `s32 ActorList_UpdateAndDraw(s32 arg0, s32 arg1)` | `0x02010650` | Traite une liste d'acteurs : supprime ceux marqués 0x82, met à jour ceux sans pause (0x2000000), applique les déplacements, dessine les visibles, leurs ombres et les sprites. | sûr |
| `void ActorList_UpdateCurrentScreen(void)` | `0x02010820` | Met à jour et dessine la liste d'acteurs de l'écran courant (gActorLists (0x027e0014), 0x34 octets par écran). | sûr |
| `void ActorList_InitAll(void)` | `0x0201084c` | Crée les listes d'acteurs des deux écrans (30 et 40 nœuds) et vide le cache de tuiles data_02139400. | sûr |
| `void ActorList_DestroyScreenLists(void)` | `0x0201092c` | Détruit les listes d'acteurs des deux écrans rangées en gActorLists (0x027e0014). | probable |
| `void ActorList_DestroyOtherLists(void)` | `0x02010950` | Détruit les listes rangées en gActorListsOther (0x02139294) ; leur rôle exact est inconnu. | à vérifier |
| `void Actor_FacePosition(u8 *arg0, s32 *arg1, s32 arg2)` | `0x02010f18` | Tourne l'acteur (lacet +0x88) vers la position arg1 ; si arg2 n'est pas nul, il lui tourne le dos. | sûr |
| `void Actor_FaceActor(M2C_UNK arg0, s32 arg1)` | `0x02011080` | Tourne l'acteur vers un autre acteur en utilisant la position (+0x78) de celui-ci. | sûr |
| `void CModelAnimActor_Update(s32 arg0)` | `0x02011734` | Mise à jour d'un acteur à modèle 3D : contrôleurs (si +0x20C), physique, animation, sons et fondu d'occultation. | sûr, original |
| `void *CModelAnimActor_BaseDtor(void *arg0)` | `0x0201188c` | Destructeur de base de CModelAnimActor : arrête le son, détruit l'interaction (+0x130) et libère l'acteur lié (+0x134). | sûr, original |
| `void *CModelAnimActor_DeletingDtor(void *arg0)` | `0x0201197c` | Destructeur de CModelAnimActor avec suppression : même nettoyage du son, de l'interaction et du modèle, puis libération mémoire. | sûr, original |
| `void *CModelAnimActor_Dtor(void *arg0)` | `0x02011a74` | Destructeur complet de CModelAnimActor : arrête le son, détruit interaction, contrôleurs et modèle, sans libérer la mémoire. | sûr, original |
| `u8 *CModelAnimActor_CtorStandalone(u8 *arg0)` | `0x02011b64` | Constructeur de CModelAnimActor utilisé seul, par exemple pour les personnages de scène ; initialise modèle, lumières et contrôleurs. | sûr, original |
| `void *CModelAnimActor_Ctor(void *arg0)` | `0x02011c20` | Constructeur de CModelAnimActor appelé par ses classes dérivées ; initialise modèle (+0x14C), lumières (+0x138) et alpha. | sûr, original |
| `void CActorPhysics_Update(u8 *arg0)` | `0x020150f4` | Physique d'un acteur : met en file les acteurs mobiles et solides (32 au plus par écran), sinon applique la vitesse +0x10, puis replace ses collisions. | sûr, original |
| `M2C_UNK **CActorPhysics_BaseDtor(M2C_UNK **arg0)` | `0x02015284` | Destructeur de base de CActorPhysics : libère collisions animées et formes, puis appelle celui de CActor. | sûr, original |
| `M2C_UNK **CActorPhysics_DeletingDtor(M2C_UNK **arg0)` | `0x020152bc` | Destructeur de CActorPhysics avec suppression : libère les collisions de l'acteur puis sa mémoire. | sûr, original |
| `M2C_UNK **CActorPhysics_Dtor(M2C_UNK **arg0)` | `0x020152fc` | Destructeur complet de CActorPhysics : libère les collisions de l'acteur, sans libérer sa mémoire. | sûr, original |
| `void *CActorPhysics_Ctor(void *arg0)` | `0x020153a8` | Constructeur de CActorPhysics : vitesse nulle (+0x10), position (+0x78), rotation (+0x84), échelle (+0x90) et ensemble de collisions (+0x24). | sûr, original |
