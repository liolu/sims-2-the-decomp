# Poches, argent et boutique

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

L'argent est à State+0x2F60 (0 à 999999), le total gagné à +0x2F64, le total dépensé à +0x2F68. Les six poches : objets u16 à State+0x28, nombre à State+0x215C.

### Pour un mod

- **Donner un objet** : `Pocket_AddItem` (`0x02083dc8`) avec State+0x18 et le numéro ; vérifiez d'abord qu'il y a moins de six objets, la fonction ne le fait pas.
- **Retirer, chercher** : `Pocket_RemoveItemAt` (`0x02083d60`), `Pocket_FindItem` (`0x02083d1c`) (6 = absent).
- **Contenu des boutiques** : `CBuyMenu_FillGeneralStore` (`0x0214adfc`) (douze objets tirés selon la date) et `CBuyMenu_FillFoodShop` (`0x0214b33c`).
- **Objets à ramasser** (plaques, gourdes, barres, pièces de vaisseau) : octets à State+0x24 à +0x27.

```lua
-- argent au maximum, et F10 donne une potion de croissance (objet 0x51)
local function lire(adresse)  -- pointeur global, nil si le jeu n'est pas prêt
	local p = nds.read32(adresse)
	if p >= 0x02000000 and p < 0x02400000 then return p end
end
local avant = false
nds.on_frame(function()
	local state = lire(0x0213e434)
	if not state then return end
	nds.write32(state + 0x2F60, 999999)
	local appui = nds.key_down(0x43)
	local nouveau = appui and not avant
	avant = appui
	if nouveau and nds.read8(state + 0x215C) < 6 then
		nds.call(0x02083dc8, state + 0x18, 0x51)
	end
end)
```

## Toutes les fonctions

52 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 52 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `s32 CPocketableObjectController_GetParams(s32 arg0)` | `0x0202c184` | Renvoie l'adresse des paramètres du contrôleur d'objet empochable, rangés en +0x18. | sûr, original |
| `s32 CPocketableObjectController_OnMessage(void *arg0, s32 arg1)` | `0x0202c18c` | Message 10 : s'il y a moins de 6 objets en poche (State+0x215C), ajoute l'objet +0x28 à la poche et supprime l'acteur de la salle. | sûr, original |
| `void CPocketableObjectController_Update(void *arg0)` | `0x0202c1ec` | Si l'indicateur +0x34 est actif, termine le contrôleur et détruit son acteur ; sinon ne fait rien. | sûr, original |
| `void CPocketableObjectController_SetParams(s32 arg0, s32 arg1)` | `0x0202c23c` | Copie les paramètres communs et range en +0x28 l'identifiant de l'objet à empocher (paramètre +0x10). | sûr, original |
| `M2C_UNK **IPocketable_DeletingDtor(M2C_UNK **arg0)` | `0x0202c268` | Destructeur de l'interface IPocketable avec suppression : remet sa table virtuelle puis libère la mémoire. | sûr, original |
| `void *CPocketableObjectController_DeletingDtor(void *arg0)` | `0x0202c28c` | Destructeur avec suppression : détruit l'interaction créée pour l'objet (+0x2C), puis libère la mémoire du contrôleur. | sûr, original |
| `void *CPocketableObjectController_Dtor(void *arg0)` | `0x0202c2dc` | Destructeur complet : détruit l'interaction créée pour l'objet (+0x2C) puis la base CController, sans libérer la mémoire. | sûr, original |
| `void *CPocketableObjectController_Ctor(void *arg0, void *arg1)` | `0x0202c324` | Constructeur du contrôleur 21 : crée avec Interactable_Create l'interaction de l'objet +0x28 et la garde en +0x2C. | sûr |
| `void *CPocketableObjectControllerParams_Ctor(void *arg0)` | `0x0202c3a4` | Prépare les paramètres du contrôleur 21 (objet empochable) ; le champ +0x10, identifiant de l'objet, est mis à 0. | sûr |
| `void GuestEvent_SpilledBagFlirty(void)` | `0x0205fdd4` | Appel d'un client amoureux (texte 0x8E1) : éparpille des objets dans l'hôtel ; ne fait qu'appeler GuestEvent_StartSpilledBag. | sûr |
| `void GuestEvent_SpilledBagLoopy(void)` | `0x0205ff50` | Appel d'un client dérangé (texte 0x8BF) : éparpille des objets dans l'hôtel ; ne fait qu'appeler GuestEvent_StartSpilledBag. | sûr |
| `void GuestEvent_SpilledBagAngry(void)` | `0x020600cc` | Appel d'un client en colère (texte 0x8A1) : éparpille des objets dans l'hôtel ; ne fait qu'appeler GuestEvent_StartSpilledBag. | sûr |
| `void GuestEvent_SpilledBagSad(void)` | `0x02060248` | Appel d'un client triste (texte 0x883) : éparpille des objets dans l'hôtel ; ne fait qu'appeler GuestEvent_StartSpilledBag. | sûr |
| `void GuestEvent_StartSpilledBag(s32 a0, s16 a1)` | `0x02061758` | Événement « j'ai perdu un sac plein d'objets » : effet 0x864 pendant 3 heures ; arg1 = objet éparpillé dans l'hôtel, que le joueur peut ramasser. | sûr |
| `s32 Pocket_FindItem(u8 *arg0, u32 arg1)` | `0x02083d1c` | Cherche l'objet arg1 dans les poches (u16 en State+0x28) ; renvoie sa place de 0 à 5, ou 6 s'il est absent. | sûr |
| `void Pocket_RemoveItemAt(u8 *arg0, s32 arg1)` | `0x02083d60` | Retire l'objet à la place arg1 des poches, décale les suivants et diminue le nombre d'objets (State+0x215C). | sûr |
| `void Pocket_AddItem(s32 arg0, s32 arg1)` | `0x02083dc8` | Ajoute l'objet arg1 à la fin des poches, sans vérifier la limite de six, et valide une éventuelle demande d'objet volé. | sûr |
| `void IPocketable_Dtor(M2C_UNK **arg0)` | `0x0208c13c` | Destructeur complet de la base des objets de poche ; remet seulement la table virtuelle IPocketable. | sûr, original |
| `void IPocketable_UseFromPocket(u8 *arg0, s32 arg1)` | `0x0208c14c` | Utilise un meuble depuis la poche arg1 : ouvre CPlacementMenu (0x14) pour le poser, sauf si la pièce a des débris, un objet utilisé, un feu ou un occupant du penthouse. | sûr, original |
| `s32 IPocketable_CanUseFromPocket(u8 *arg0)` | `0x0208c348` | Indique si l'objet de poche est utilisable : un meuble (+0xD) demande une pièce modifiable (State +0x44D8 différent de -1), sinon renvoie le drapeau +0xC. | sûr, original |
| `void *Interactable_Create(u32 arg0, s32 arg1)` | `0x0208c384` | Fabrique la partie « poche » d'un objet selon son id arg0 (acteur arg1 ou 0) : nourriture 0x132-0x148, meubles 0x53-0xF4, téléphone 0xFD... Renvoie la base IPocketable, à +0x20 ou +0x4C de l'objet. | sûr |
| `void CPocketableDoNothing_Dtor(M2C_UNK **arg0)` | `0x0208d1f4` | Destructeur complet de un objet de poche sans usage (CPocketableDoNothing) : remet la table virtuelle IPocketable, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CPocketableDoNothing_DeletingDtor(M2C_UNK **arg0)` | `0x0208d210` | Destructeur de un objet de poche sans usage (CPocketableDoNothing), avec libération de sa mémoire. | sûr, original |
| `void CPocketableLipstick_Dtor(M2C_UNK **arg0)` | `0x0208d240` | Destructeur complet de le rouge à lèvres (CPocketableLipstick) : remet la table virtuelle IPocketable, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CPocketableLipstick_DeletingDtor(M2C_UNK **arg0)` | `0x0208d25c` | Destructeur de le rouge à lèvres (CPocketableLipstick), avec libération de sa mémoire. | sûr, original |
| `void CPocketableWrigglingChest_Dtor(M2C_UNK **arg0)` | `0x0208d28c` | Destructeur complet de le coffre remuant (CPocketableWrigglingChest) : remet la table virtuelle IPocketable, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CPocketableWrigglingChest_DeletingDtor(M2C_UNK **arg0)` | `0x0208d2a8` | Destructeur de le coffre remuant (CPocketableWrigglingChest), avec libération de sa mémoire. | sûr, original |
| `M2C_UNK **CInteractableCountable_Dtor(M2C_UNK **arg0)` | `0x0208d2f8` | Destructeur complet de l'interaction pour un objet compté (CInteractableCountable) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableCountable_DeletingDtor(M2C_UNK **arg0)` | `0x0208d328` | Destructeur de l'interaction pour un objet compté (CInteractableCountable) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableCountable_DoAction(u8 *arg0)` | `0x0208d360` | Ramasse un objet compté : augmente le compteur State +0x24 + type (0 barre, 1 plaque, 2 courge, 3 pièce de vaisseau, maximum 250). Une plaque nouvelle coche State +0x20 ; 12 et 24 plaques débloquent une chanson. | sûr, original |
| `s32 CInteractableCountable_IsActionEnabled(void *arg0)` | `0x0208d724` | Autorise le ramassage tant que le compteur State +0x24 + type (+0x20) est inférieur à 250. | sûr, original |
| `void CInteractableCountable_GetActionText(void *arg0)` | `0x0208d74c` | Renvoie « Pick Up » (0x736), ou « Can't pick up » (0x737) quand le compteur de ce type a atteint 250. | sûr, original |
| `void CInteractableCountable_Ctor(u8 *arg0, s32 arg1, s32 arg2)` | `0x0208d7a4` | Crée l'objet compté avec l'action ramasser (1) ; arg2, gardé en +0x20, choisit le compteur : barre de combustible, plaque, courge ou pièce de vaisseau. | sûr, original |
| `M2C_UNK **CInteractableBlueprints_Dtor(M2C_UNK **arg0)` | `0x0208e984` | Destructeur complet de l'interaction pour les plans (CInteractableBlueprints) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableBlueprints_DeletingDtor(M2C_UNK **arg0)` | `0x0208e9a8` | Destructeur de l'interaction pour les plans (CInteractableBlueprints) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableBlueprints_DoAction(u8 *arg0)` | `0x0208e9d4` | Ramasse les plans (objet 0x27) : les ajoute aux poches et joue l'animation de ramassage 0x51 ; popup 0x98B si les 6 poches sont pleines. | sûr, original |
| `void CInteractableBlueprints_Ctor(u8 *arg0, s32 arg1)` | `0x0208eb30` | Crée l'interaction des plans (objet 0x27) avec l'action unique « Pick Up » (1). | sûr, original |
| `M2C_UNK **CInteractableBrandingIron_Dtor(M2C_UNK **arg0)` | `0x0208ebc0` | Destructeur complet de l'interaction pour le fer à marquer (CInteractableBrandingIron) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableBrandingIron_DeletingDtor(M2C_UNK **arg0)` | `0x0208ebe4` | Destructeur de l'interaction pour le fer à marquer (CInteractableBrandingIron) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableBrandingIron_DoAction(u8 *arg0)` | `0x0208ec10` | Ramasse le fer à marquer (objet 0x26) : l'ajoute aux poches et joue l'animation de ramassage ; popup 0x98B si les 6 poches sont pleines. | sûr, original |
| `void CInteractableBrandingIron_Ctor(u8 *arg0, s32 arg1)` | `0x0208ed6c` | Crée l'interaction du fer à marquer (objet 0x26) avec l'action unique « Pick Up » (1). | sûr, original |
| `void *CInteractableCellphone_Dtor(void *arg0)` | `0x0208f6bc` | Destructeur complet de l'interaction pour le téléphone perdu (CInteractableCellphone) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `void *CInteractableCellphone_DeletingDtor(void *arg0)` | `0x0208f6f8` | Destructeur de l'interaction pour le téléphone perdu (CInteractableCellphone) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableCellphone_DoAction(u8 *a0, s32 a1)` | `0x0208f73c` | Ramasse un téléphone perdu ; si la demande 0x867 (téléphone d'un PNJ) est active, l'objet 0xFD va en poche avec une animation. Popup 0x98B si les poches sont pleines. | sûr, original |
| `void *CInteractableCellphone_Ctor(void *arg0, s32 arg1, s32 arg2)` | `0x0208f95c` | Crée le téléphone perdu (objet 0xFD) avec l'action « Pick Up » (1) ; la partie IPocketable est en +0x20. | sûr, original |
| `void CPocketableFood_Dtor(M2C_UNK **arg0)` | `0x02091fb8` | Destructeur complet de un aliment de poche (CPocketableFood) : remet la table virtuelle IPocketable, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CPocketableFood_DeletingDtor(M2C_UNK **arg0)` | `0x02091fd4` | Destructeur de un aliment de poche (CPocketableFood), avec libération de sa mémoire. | sûr, original |
| `void CPocketableFood_UseFromPocket(u8 *arg0)` | `0x02092004` | Consomme l'aliment choisi : le retire des poches, joue l'animation de manger (+0xE = 1) ou de boire (+0xE = 0), et referme la liste des poches. | sûr, original |
| `M2C_UNK **CInteractableVacuum_Dtor(M2C_UNK **arg0)` | `0x0209aa3c` | Destructeur complet de l'interaction pour l'aspirateur (CInteractableVacuum) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableVacuum_DeletingDtor(M2C_UNK **arg0)` | `0x0209aa60` | Destructeur de l'interaction pour l'aspirateur (CInteractableVacuum) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `s32 CInteractableVacuum_DoAction(void *arg0)` | `0x0209aa8c` | Ramasse l'aspirateur : met le drapeau 4 et le bit 2 de State, qui marquent probablement sa possession, puis supprime l'objet de la pièce. | probable, original |
| `void CInteractableVacuum_Ctor(u8 *arg0, s32 arg1)` | `0x0209ab10` | Crée l'aspirateur à ramasser (objet 4) avec l'action « Pick Up » (1). | sûr, original |
