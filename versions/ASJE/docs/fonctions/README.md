# Les Sims 2 (USA) : les fonctions du jeu

*Version `ASJE`.*

Les 5 059 fonctions de cette version portent les mêmes noms que dans la version Europe (4 970 s'appelaient encore `func_xxxxxxxx` ou portaient un nom emprunté à un autre jeu).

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
| State, toute la partie (pointeur) | `0x0213e434` | `0x0213e2f4` |
| World, la salle affichée (pointeur) | `0x0213e580` | `0x0213e440` |
| Game, messages et menus (pointeur) | `0x02139fa4` | `0x02139e64` |
| Caméra | `0x02139fb4` | `0x02139e74` |
| Stylet (pointeur) | `0x0213d95c` | `0x0213d81c` |
| Moteur 3D (pointeur) | `0x0213f98c` | `0x0213f84c` |
| Fiches des objets | `0x02122a00` | `0x021228c4` |
| Descriptions des salles | `0x021332e0` | `0x021331a0` |
| Commandes de script | `0x0211e4f0` | `0x0211e3b4` |
| Départ des overlays | `0x02149b40` | `0x02149a00` |
