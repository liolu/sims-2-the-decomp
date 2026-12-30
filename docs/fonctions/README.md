# Les Sims 2 (DS) : les fonctions du jeu, par catégorie

*Version Europe `ASJP`. Mode d'emploi des mods : [guide de modding](../modding.fr.md).*

Les 5 060 fonctions du jeu ont toutes un nom (4 971 s'appelaient encore `func_xxxxxxxx` ou portaient un nom emprunté à un autre jeu). Ces fiches les rangent par sujet : à quoi elles servent, où elles sont, et comment s'en servir dans un mod.

Versions [USA](../../versions/ASJE/docs/fonctions/README.md) et [Japon](../../versions/ASJJ/docs/fonctions/README.md) : mêmes noms, autres adresses.

## Par où commencer

| Je veux... | Fiche |
| --- | --- |
| de l'argent, un objet dans mes poches | [Poches, argent et boutique](pockets-items.md) |
| garder la santé mentale, monter les compétences | [Joueur](player.md) |
| devenir ami avec tout le monde | [Personnages](npc-social.md) |
| changer le prix des chambres, les factures | [Hôtel](hotel.md) |
| choisir la météo | [Heure et météo](time-weather.md) |
| changer la musique, jouer un bruitage | [Son](sound.md) |
| changer un texte | [Textes](text.md) |
| voir de plus loin | [Caméra](camera.md) |
| modifier un mini-jeu | [Mini-jeux](minigames.md) |
| comprendre l'histoire et les scripts | [Objectifs](missions-goals.md), [Scripts](scripts.md) |

## Le jeu

| Catégorie | Fonctions |
| --- | --- |
| [Boucle principale](main-loop.md) | 19 |
| [Joueur : santé mentale, compétences](player.md) | 69 |
| [Personnages, humeurs et téléphone](npc-social.md) | 292 |
| [Conversations](conversation.md) | 26 |
| [Objets et meubles](objects.md) | 345 |
| [Poches, argent et boutique](pockets-items.md) | 52 |
| [Hôtel : chambres, clients, factures](hotel.md) | 100 |
| [Monde et salles](world-rooms.md) | 103 |
| [Objectifs et missions](missions-goals.md) | 116 |
| [Scripts des salles](scripts.md) | 125 |
| [Mini-jeux](minigames.md) | 486 |
| [Création du Sim](create-a-sim.md) | 145 |
| [Heure et météo](time-weather.md) | 30 |

## Personnages et mouvements

| Catégorie | Fonctions |
| --- | --- |
| [Acteurs](actors.md) | 32 |
| [Contrôleurs](controllers.md) | 166 |
| [Collisions et déplacements](collision.md) | 94 |
| [Animations](animation.md) | 52 |
| [Caméra](camera.md) | 34 |

## Image, son, commandes

| Catégorie | Fonctions |
| --- | --- |
| [Images 2D : fonds et sprites](gfx-2d.md) | 163 |
| [Images 3D](gfx-3d.md) | 209 |
| [Fondus et palettes](fade-palette.md) | 49 |
| [Vidéos](video.md) | 119 |
| [Textes](text.md) | 55 |
| [Menus et messages](menu-ui.md) | 290 |
| [Manette de jeu (écran du bas)](hud-gamepad.md) | 125 |
| [Son et musique](sound.md) | 197 |
| [Boutons et stylet](input.md) | 43 |

## Données et technique

| Catégorie | Fonctions |
| --- | --- |
| [Fichiers et archive rom.bin](files.md) | 88 |
| [Sauvegarde](save.md) | 80 |
| [Mémoire et listes](memory.md) | 78 |
| [Calcul et hasard](math.md) | 122 |
| [Copies mémoire et caches](cpu-dma.md) | 54 |
| [Sans fil local](multiplayer-local.md) | 119 |
| [Bibliothèque Nintendo](sdk.md) | 555 |
| [Bibliothèque C, C++ et démarrage](cpp-runtime.md) | 428 |

## Se servir d'une fonction dans un mod

Un mod vise une **adresse**, pas un nom : les noms servent à trouver la bonne. En script Luau, sans compilateur :

```lua
-- remplacer une fonction : « original » fait tourner le code du jeu
nds.hook(0x02077c88, function(salle, r1, r2, r3, original)
	local prix, r = original(salle, r1, r2, r3)
	return prix * 2, r
end)

-- appeler une fonction du jeu (quatre arguments au plus)
nds.call(0x020d59bc, 0x15A)
```

Règles à suivre :

- **Rendez deux valeurs** (`r0, r1`) à la fin d'une accroche, comme `original`.
- **`nds.call` s'arrête à quatre arguments.** Pour une fonction qui en demande plus, écrivez directement dans la structure du jeu (exemple dans [Menus et messages](menu-ui.md)) ou faites un mod natif en C.
- **Pas d'appel avant que le jeu soit prêt** : vérifiez que le pointeur de la partie n'est pas nul.
- **Retenez l'appui avant d'appeler le jeu** : pendant `nds.call`, `nds.on_frame` peut être rappelé ; sans cela, l'action part deux fois.
- **Essayez sur une copie de votre sauvegarde.** Objectifs, drapeaux et salles construites restent dans la partie.
- **À deux, en sans fil** : le même mod des deux côtés, ou aucun.

La marche à suivre complète (installer, essayer, publier) est dans le [guide de modding](../modding.fr.md).

## Adresses et overlays

Le module principal est toujours en mémoire. Les 19 **overlays** (`ov000` à `ov018`) se chargent tous à `0x02149b40`, **un seul à la fois** : deux fonctions de deux overlays peuvent avoir la même adresse.

Une accroche vise une adresse. Sur un overlay, vérifiez d'abord que le bon est chargé : comparez le mot lu au début de la fonction (`nds.read32(adresse)`) avec celui que vous attendez, et appelez `original` sinon. **Aucune accroche sur un overlay n'a été essayée.** Toutes les recettes de ces fiches visent le module principal.

## Les structures à connaître

| Pointeur ou table | Contenu | Fiche |
| --- | --- | --- |
| `[0x0213e434]` | **State**, toute la partie : joueur +0x18, santé mentale +0x2164, personnages +0x21DC, argent +0x2F60, objectifs +0x2F78, factures +0x41E4, hôtel +0x41F8, drapeaux +0x4814 | [Joueur](player.md), [Hôtel](hotel.md) |
| `[0x0213e580]` | **World**, la salle affichée : numéro +0xF4, joueur +0xF8, décor +0xFC | [Monde](world-rooms.md) |
| `[0x02139fa4]` | **Game** : messages, menus ouverts (+0xDF0) | [Menus](menu-ui.md) |
| `0x02139fb4` | caméra | [Caméra](camera.md) |
| `[0x0213d95c]` | stylet | [Boutons et stylet](input.md) |
| `[0x0213f98c]` | moteur 3D | [Images 3D](gfx-3d.md) |
| `0x02122a00` | fiches des objets et des personnages, 0x12 octets | [Objets](objects.md) |
| `0x021332e0` | descriptions des 33 salles | [Monde](world-rooms.md) |
| `0x0211e4f0` | commandes de script | [Scripts](scripts.md) |

`[adresse]` veut dire : lire d'abord le pointeur rangé à cette adresse, puis ajouter le décalage.

## Légende

| Fiabilité | Sens | Nombre |
| --- | --- | --- |
| sûr | le code ne laisse pas de doute | 4 779 |
| probable | le sens général est bon, un détail peut manquer | 262 |
| à vérifier | supposition : essayez avant de compter dessus | 19 |

D'où vient le nom :

| Origine | Sens | Nombre |
| --- | --- | --- |
| original | vient du jeu : nom de classe écrit dans la ROM (`CVacuumMGMenu`, `GPMenu`), complété par le rôle de la fonction | 1 515 |
| bibliothèque | le nom connu de la fonction dans le SDK Nintendo, NitroSystem, Bink ou la bibliothèque C | 1 130 |
| (rien) | un nom **choisi** d'après ce que fait le code ; ce n'est pas celui des développeurs | 2 415 |

Même « original », seul le nom de la classe est sûr d'être celui des développeurs : la partie après `_` décrit la fonction. Les rôles viennent de la lecture du code ; la plupart n'ont pas été essayés en jeu. `arg0`, `arg1`... sont les arguments dans l'ordre. Les types des prototypes sont ceux de la décompilation : `M2C_UNK` = type inconnu, et un `void` peut cacher un résultat.

## Chercher une fonction, ou un ancien nom

[`fonctions.tsv`](fonctions.tsv) contient tout dans un seul tableau (à ouvrir avec un tableur ou `grep`) : nom, adresse, module, taille, catégorie, fiabilité, origine, **ancien nom**, prototype, rôle.

```shell
grep func_02077c88 docs/fonctions/fonctions.tsv   # quel est le nouveau nom ?
grep -i camera docs/fonctions/fonctions.tsv       # tout ce qui parle de caméra
```

Le code C d'une fonction est dans `src/`, dans un fichier du même nom (`src/auto/Room_GetBasePrice.c`).
