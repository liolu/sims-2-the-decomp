# Les Sims 2 (Japon) : les fonctions du jeu

*Version `ASJJ`.*

Les 5 060 fonctions de cette version portent les mêmes noms que dans la version Europe (4 971 s'appelaient encore `func_xxxxxxxx` ou portaient un nom emprunté à un autre jeu).

- **[modding.md](modding.md)** : chaque sujet (argent, personnages, hôtel, caméra...) avec les recettes de mods et les adresses de cette version.
- **[fonctions.tsv](fonctions.tsv)** : toutes les fonctions dans un tableau : adresse ici, adresse en Europe, catégorie, ancien nom, rôle.
- **[Fiches détaillées](../../../../docs/fonctions/README.md)** (version Europe) : la liste commentée des fonctions par catégorie, la légende et les règles à suivre dans un mod.

**Attention :** les adresses changent d'une version à l'autre. Un mod écrit pour l'Europe ne marche pas ici sans remplacer ses adresses :

```shell
grep Pocket_AddItem docs/fonctions/fonctions.tsv   # adresse ici, puis adresse en Europe
```

## Les structures à connaître

| Structure | Europe | Ici |
| --- | --- | --- |
| State, toute la partie (pointeur) | `0x0213e434` | `0x0213df5c` |
| World, la salle affichée (pointeur) | `0x0213e580` | `0x0213e0a8` |
| Game, messages et menus (pointeur) | `0x02139fa4` | `0x02139a84` |
| Caméra | `0x02139fb4` | `0x02139a94` |
| Stylet (pointeur) | `0x0213d95c` | `0x0213d43c` |
| Moteur 3D (pointeur) | `0x0213f98c` | `0x0213f4b4` |
| Fiches des objets | `0x02122a00` | `0x0212252c` |
| Descriptions des salles | `0x021332e0` | `0x02132dcc` |
| Commandes de script | `0x0211e4f0` | `0x0211dfdc` |
| Départ des overlays | `0x02149b40` | `0x02149660` |

**Particularité du Japon** : le nom du joueur prend 8 octets de plus. Dans la structure State, tout ce qui se trouve après lui (à partir de +0x5B en Europe) est décalé de 8 : l’argent est à +0x2F68 au lieu de +0x2F60.
