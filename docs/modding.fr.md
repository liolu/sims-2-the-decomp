# Les Sims 2 (DS) : guide de modding

*À jour au 2026-12-30.*

Ce guide explique comment modifier Les Sims 2 sur Nintendo DS, en version Europe, USA ou Japon. Aucun fichier du jeu n'est fourni : il faut votre propre ROM.

**Vous cherchez une fonction ?** Les [fiches par catégorie](fonctions/README.md) donnent toutes les fonctions du jeu, avec leur adresse, leur rôle et des recettes. Pour les autres versions : [USA](../versions/ASJE/docs/fonctions/README.md), [Japon](../versions/ASJJ/docs/fonctions/README.md).

## Trois façons de modifier le jeu

| Méthode | Pour quoi | Il faut |
| --- | --- | --- |
| [Script Luau](#un-mod-en-script) | changer une règle, un nombre, une touche | un éditeur de texte |
| [Images, sons, textes](#images-sons-et-textes) | remplacer un fichier du jeu | l'app Nds Game Studio |
| [Code C](#modifier-le-code-c) | changer une fonction et reconstruire la ROM | Python, ninja, la ligne de commande |

Les deux premières marchent avec la version PC du jeu dans [Nds Game Studio](https://github.com/liolu/nds-game-studio) : votre ROM n'est pas modifiée.

## Un mod en script

Un mod est un dossier avec deux fichiers :

```
mon-mod/
  nds-mod.json
  scripts/main.luau
```

`nds-mod.json` décrit le mod. Listez le SHA-1 de **chaque version** que vous prenez en charge :

```json
{
  "format": 2, "id": "argent-max", "version": "1.0.0", "type": "script", "api": "1.0",
  "script": "scripts/main.luau",
  "games": { "ASJP": ["7148355a2006184a34446433f0b1cfe8f38cdf0a"] }
}
```

| Version | Code | SHA-1 de la ROM |
| --- | --- | --- |
| Europe | `ASJP` | `7148355a2006184a34446433f0b1cfe8f38cdf0a` |
| USA | `ASJE` | `6fb4405fe12914df8618bc13f4eee96c7630f854` |
| Japon | `ASJJ` | `844fe1a7f2d32cb6144585a50a20bf411169a81e` |

`scripts/main.luau` contient le code. Celui-ci garde l'argent au maximum (version Europe) :

```lua
nds.on_frame(function()
	local state = nds.read32(0x0213e434)  -- pointeur vers la partie
	if state < 0x02000000 or state >= 0x02400000 then return end  -- le jeu n'est pas prêt
	nds.write32(state + 0x2F60, 999999)
end)
```

L'essentiel de la table `nds` :

| Fonction | Effet |
| --- | --- |
| `nds.on_frame(fonction)` | appelée à chaque image |
| `nds.hook(adresse, fonction)` | remplace une fonction du jeu ; `original(r0, r1, r2, r3)` lance celle du jeu |
| `nds.call(adresse, r0, r1, r2, r3)` | appelle une fonction du jeu, quatre arguments au plus |
| `nds.read8/16/32`, `nds.write8/16/32` | lit et écrit la mémoire du DS |
| `nds.key_down(code)` | touche du clavier (codes HID : F1 = 0x3A ... F12 = 0x45) |
| `nds.log(...)`, `nds.notice(texte)` | écrit dans le journal, affiche un avis à l'écran |

### Trouver la bonne adresse

1. Ouvrez la [fiche](fonctions/README.md) du sujet, ou cherchez un mot dans [fonctions.tsv](fonctions/fonctions.tsv).
2. Lisez le rôle, puis le code C du même nom : il est dans le dossier de sa catégorie, comme sa fiche (`camera.md` décrit `src/camera/`).
3. Accrochez la fonction avec un simple `nds.log` pour voir quand elle passe et avec quels arguments.
4. Changez ensuite un argument ou le résultat.

### Lire le code

- **Un dossier par catégorie** : `src/npc-social/`, `src/sound/`, `src/objects/`... portent le nom des fiches. Chaque fonction a son rôle en commentaire au-dessus, en anglais ; les fiches donnent le même rôle en français.
- **Les structures** sont dans `include/game.h` : `gState` (toute la partie), `gWorld` (la salle affichée), `gGame` (menus et messages), `CActor` (personnage ou objet), `CController` (comportement). Le commentaire devant chaque champ est son décalage : `/* 0x2F60 */ s32 money;` se lit `state + 0x2F60` dans un mod.
- **Une structure par classe** est dans `include/classes.h` (menus, comportements, mini-jeux...). Elle commence par les champs de sa classe de base, indiquée au-dessus : `CClothingController` contient d'abord ceux de `CController`.
- **Les registres de la console** ont leur nom dans `include/nds_regs.h` (`REG_BLDCNT`, `HW_OAM`...).
- **Ce qui reste brut** : `unk_XX` dans une structure, `data_XXXXXXXX` ou `arg1` veulent dire que le sens n'est pas encore connu. `*(u16 *) (params + 0x68)` et `M2C_FIELD(x, type, décalage)` sont des accès par décalage que le compilateur d'origine n'a pas acceptés autrement, ou dont la structure n'est pas connue.

### Un mod pour les trois versions

Les fonctions ont le même nom partout, mais pas la même adresse. Choisissez avec `nds.game_code` :

```lua
local PARTIE = ({ ASJP = 0x0213e434, ASJE = 0x0213e2f4, ASJJ = 0x0213df5c })[nds.game_code]
local ARGENT = nds.game_code == "ASJJ" and 0x2F68 or 0x2F60  -- voir « Ce qui a été essayé »
```

Les colonnes `adresse` et `adresse_europe` des tableaux USA et Japon donnent la correspondance.

### Un mod natif

Pour dessiner en 3D ou aller plus vite, un mod peut aussi être écrit en C. Partez du modèle [`native/sdk/template`](../native/sdk/README.md) ; il se sert des mêmes adresses.

## Ce qui a été essayé

Les recettes des fiches ont été lancées le 2026-12-30 sur la version PC, sans fenêtre, en version Europe. Le tableau dit ce qui a été vraiment constaté.

| Recette | Résultat |
| --- | --- |
| argent au maximum, objet dans les poches | constaté |
| santé mentale et compétences | constaté |
| amitié avec tous | points montés à 100 ; pas de suite de l'histoire jouée |
| prix des chambres, factures à zéro | la fonction rend la nouvelle valeur ; pas de facture attendue en jeu |
| pluie permanente | constaté |
| caméra éloignée | constaté |
| message à l'écran, aller au Hotel Lobby | constaté |
| personnages géants | constaté |
| nom de salle remplacé | la fonction rend le nouveau texte ; pas vu à l'écran |
| pistolet à eau plein | réserve pleine en mémoire ; pas de tir essayé |
| journal des salles, du hasard et des scripts | constaté |
| musique imposée, bruitage | la fonction répond ; **son non écouté** |

**USA et Japon** : mêmes recettes, avec les adresses de chaque version, lancées au début d'une partie neuve. Argent, poches, santé mentale, compétences, amitié, caméra et personnages géants marchent. Le message à l'écran et le trajet vers l'hôtel n'y ont pas été constatés.

**Au Japon, la structure de la partie est décalée** : le nom du joueur y prend 8 octets de plus, donc tout ce qui suit +0x5B est 8 octets plus loin (l'argent est à +0x2F68). La version USA a les mêmes décalages que l'Europe.

Tout le reste des fiches (les listes « Pour un mod » sans recette) vient de la lecture du code et **n'a pas été essayé**. C'est aussi le cas des accroches sur un overlay et des parties sans fil.

## Images, sons et textes

Dans Nds Game Studio, l'onglet **Moding** du jeu exporte les fichiers dans des formats courants (images PNG, sons WAV, vidéos MP4, textes TXT), puis réimporte ceux que vous avez changés dans une **copie** de la ROM.

- Presque tout vient de l'archive `rom.bin` : voir la fiche [Fichiers](fonctions/files.md).
- Pour traduire, l'export des textes suffit ; voir aussi la fiche [Textes](fonctions/text.md).

## Modifier le code C

1. Préparez le projet et votre ROM comme dans le [README](../README.md#build).
2. Trouvez la fonction dans `src/` : le fichier porte son nom.
3. Modifiez-la, puis lancez `ninja`. La vérification SHA-1 de la fin échoue : c'est normal, la ROM n'est plus celle d'origine.
4. Essayez la ROM obtenue (`sims_2_the_eu.nds`).

Le C compile exactement comme l'original, mais il n'est pas toujours agréable à lire : beaucoup de variables s'appellent encore `arg0`, `temp_r4` ou `gState (0x0213e434)`. Gardez `src/` et `include/` sans accents : le compilateur lit ces fichiers en japonais.

## Règles de prudence

- **Copiez votre sauvegarde** avant d'essayer. Objectifs, drapeaux et salles construites y restent.
- **N'écrivez pas dans la mémoire de la cartouche** : le jeu efface les pages abîmées au démarrage.
- **À deux en sans fil**, mettez le même mod des deux côtés, ou aucun.
- Ne partagez que votre mod, jamais la ROM ni les fichiers extraits.
