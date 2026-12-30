# Textes

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Un texte = un numéro (2716 textes, cinq langues). `Text_GetString` (`0x02052258`) rend le texte, `Text_ExpandParams` (`0x02051980`) remplace `@1`, `@2`..., `Text_Draw...` dessine. La langue vient de `Text_GetLanguage` (`0x02052288`) et de `Text_LoadLanguage` (`0x02052298`).

### Pour un mod

- **Changer un texte** : accrochez `Text_GetString` (`0x02052258`). Le plus simple est de rendre un autre numéro ; pour un texte neuf, rendez l'adresse d'un tampon à vous dans la mémoire du DS.
- **Repères** : 0x43 + salle = nom de la salle, 0x143 + PNJ = nom du personnage, 0x65B + n = objectif, 0x735 + n = action (« Pick up », « Sit »...), 0x853 à 0x905 = appels des clients.
- **Traduire tout le jeu** : l'app exporte et réimporte les textes ; le mod `mod-langue` est un exemple complet.

```lua
-- le Hotel Lobby (texte 0x50) prend le nom du Penthouse (0x57)
nds.hook(0x02052258, function(id, r1, r2, r3, original)
	if id == 0x50 then id = 0x57 end
	return original(id, r1, r2, r3)
end)
```

## Toutes les fonctions

55 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 55 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void CActorSprite_RenderText(Obj *o, void **args)` | `0x020181e4` | Dessine une chaîne dans les tuiles d'un sprite de texte, limité à 240 x 16 pixels. | sûr |
| `void CActorSprite_SetTextPosition(void *arg0, M2C_UNK arg1, s16 arg2, s16 arg3, s32 arg4)` | `0x02018458` | Place un sprite de texte selon l'alignement : 1 centré en X, 2 à droite, 4 centré en Y, 8 en bas. | sûr |
| `void CActorSprite_CenterTextAt(u8 *arg0, s32 arg1, s32 arg2)` | `0x02018520` | Place un sprite de texte en le centrant sur le point donné. | sûr |
| `void CActorSprite_SetText(s32 a0, s32 a1, s32 a2, s32 a3)` | `0x02018554` | Remplace la chaîne d'un sprite de texte existant et redessine ses tuiles. | sûr |
| `void *CActorSprite_CreateText(M2C_UNK arg0)` | `0x02018578` | Crée un sprite qui affiche une chaîne ; arg0 pointe vers l'adresse de la chaîne. | sûr |
| `u32 Text_DecodeString(s32 id, u8 *out, u32 max)` | `0x0204505c` | Décode le texte Huffman d'id arg0 dans arg1 (arg2 octets au plus) ; renvoie 0 réussi, 1 sans table, 2 tampon trop petit. | sûr |
| `s32 Text_SetTextFile(s32 *arg0)` | `0x02045194` | Définit le fichier de textes courant arg0 : arbre Huffman en +4 et table des positions à l'adresse donnée par son premier mot. | sûr |
| `void Text_RestoreFont(void)` | `0x02050390` | Rétablit la police, les couleurs et l'interligne de texte enregistrés par Text_SaveFont pour l'écran courant. | sûr |
| `void Text_SaveFont(void)` | `0x02050448` | Enregistre la police, les couleurs et l'interligne de texte de l'écran courant dans data_0213dbb8. | sûr |
| `void Text_RestoreLayer(void)` | `0x02050500` | Rétablit la carte, les tuiles et le mode de couleurs du calque de texte enregistrés par Text_SaveLayer. | sûr |
| `void Text_SaveLayer(void)` | `0x02050598` | Enregistre la carte, les tuiles et le mode de couleurs du calque de texte de l'écran courant. | sûr |
| `void Text_LoadInkPalette(s32 ch, s32 idx, s32 mode)` | `0x02050630` | Charge l'encre de texte arg0 (fichier 0xD2C) à la couleur arg1+1, palette sprites si arg2 ; 0x1D = couleur favorite de la console. | sûr |
| `void Text_LoadInkPalettes(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x0205077c` | Charge jusqu'à quatre encres de texte arg0 à arg3 aux couleurs 0, 3, 6 et 9 ; 0x2E = aucune, arg4 = palette des sprites. | sûr |
| `void Text_CopyTilesToVram(u32 *arg0, s32 arg1, u8 *arg2, u8 *arg3, s32 arg4)` | `0x02050804` | Copie arg1 tuiles de texte dessinées en arg0 vers la VRAM et inscrit leur numéro dans la carte arg2. | sûr |
| `void Text_FlipTile(u8 *arg0)` | `0x020508cc` | Retourne horizontalement les pixels d'une tuile 8 x 8, en 16 ou 256 couleurs selon le calque de texte. | sûr |
| `void Text_SetThirdNumber(M2C_UNK arg0)` | `0x020509ac` | Met le nombre arg0 dans le paramètre @3 des textes (gTextParam3 (0x0213dd48)). | sûr |
| `void Text_SetSecondNumber(M2C_UNK arg0)` | `0x020509c0` | Met le nombre arg0 dans le paramètre @2 des textes (gTextParam2 (0x0213dd08)). | sûr |
| `void Text_SetFirstNumber(M2C_UNK arg0)` | `0x020509d4` | Met le nombre arg0 dans le paramètre @1 des textes (gTextParam1 (0x0213dcc8)). | sûr |
| `void Text_SetNumberParam(M2C_UNK arg0, s32 arg1)` | `0x020509e8` | Met le nombre arg0 dans le paramètre de texte d'indice arg1 (0 = @1), 64 octets chacun dès gTextParam1 (0x0213dcc8). | sûr |
| `void Text_SetFourthString(u8 *arg0)` | `0x02050a00` | Copie la chaîne arg0 dans le paramètre @4 des textes (gTextParam4 (0x0213dd88)). | sûr |
| `void Text_SetThirdString(u8 *arg0)` | `0x02050a3c` | Copie la chaîne arg0 dans le paramètre @3 des textes (gTextParam3 (0x0213dd48)). | sûr |
| `void Text_SetSecondString(u8 *arg0)` | `0x02050a78` | Copie la chaîne arg0 dans le paramètre @2 des textes (gTextParam2 (0x0213dd08)). | sûr |
| `void Text_SetFirstString(u8 *arg0)` | `0x02050ab4` | Copie la chaîne arg0 dans le paramètre @1 des textes (gTextParam1 (0x0213dcc8)). | sûr |
| `void Text_SetStringParam(u8 *arg0, s32 arg1)` | `0x02050af0` | Copie la chaîne arg0 dans le paramètre de texte d'indice arg1 (0 = @1), 64 octets chacun. | sûr |
| `void Text_ClearMapRow(s32 arg0, s32 arg1, s32 arg2)` | `0x02050b30` | Efface les cases de arg0 à arg2 de la ligne arg1 de la carte du calque de texte. | sûr |
| `void Text_FillMapRow(s32 arg0, s32 arg1, s32 arg2, M2C_UNK arg3)` | `0x02050b9c` | Remplit de la valeur arg3 les cases de arg0 à arg2 de la ligne arg1 de la carte du calque de texte. | sûr |
| `s32 Text_DrawString(s32 pos, s32 x, s32 y, u8 *s)` | `0x02050c08` | Dessine la chaîne arg3 au pixel (arg1, arg2) avec des tuiles dès arg0, en remplaçant les paramètres @1 à @5 ; renvoie la tuile suivante. | sûr |
| `void Text_DrawLine(M2C_UNK arg0, s32 arg1, s32 arg2, u8 *arg3, s32 arg4)` | `0x02051338` | Dessine la chaîne arg3 sur une ligne au pixel (arg1, arg2), tuiles dès arg0 ; arg4 : 1 centré, 2 à droite, 4 milieu vertical, 8 bas. | sûr |
| `s32 Text_DrawNextLine(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 **arg4, s32 arg5, s32 *arg6)` | `0x02051424` | Dessine la prochaine ligne de *arg4 coupée à la largeur arg3, alignement arg5, *arg6 caractères au plus ; renvoie la tuile suivante. | sûr |
| `void Text_DrawWrappedAdvance(s32 arg0, M2C_UNK arg1, s32 *arg2, M2C_UNK arg3, u8 *arg4, s32 arg5)` | `0x020515c8` | Comme Text_DrawWrapped, mais *arg2 reçoit la position verticale située après la dernière ligne. | sûr |
| `void Text_DrawWrapped(s32 arg0, M2C_UNK arg1, s32 arg2, M2C_UNK arg3, u8 *arg4, s32 arg5)` | `0x0205166c` | Dessine la chaîne arg4 sur plusieurs lignes de arg3 pixels de large depuis (arg1, arg2), tuiles dès arg0, alignement arg5. | sûr |
| `s32 Text_CountLines(s32 arg0, M2C_UNK arg1)` | `0x02051708` | Renvoie le nombre de lignes de la chaîne arg0 coupée à la largeur arg1 pixels. | sûr |
| `u8 *Text_FindLineBreak(u8 *arg0, s32 arg1)` | `0x02051770` | Renvoie l'endroit où couper la chaîne arg0 pour tenir dans arg1 pixels : espace, tiret, saut de ligne ou fin. | sûr |
| `u8 Text_GetHeight(u8 *arg0)` | `0x0205186c` | Renvoie la hauteur en pixels de la police courante, ou 0 si la chaîne arg0 est vide. | sûr |
| `s32 Text_MeasureWidth(u8 *s)` | `0x020518a4` | Renvoie la largeur en pixels de la chaîne arg0 avec la police courante, paramètres @1 à @5 compris. | sûr |
| `s32 Text_ExpandParams(u8 *arg0, u8 *arg1)` | `0x02051980` | Copie la chaîne arg0 dans arg1 en remplaçant les paramètres @1, @2… et renvoie la longueur obtenue. | sûr |
| `void Text_SetLineHeight(s32 arg0)` | `0x02051a2c` | Règle à arg0 pixels l'interligne du texte de l'écran courant (+0x1C de l'état du texte). | sûr |
| `void Text_SetFont(s32 idx, s32 a, s32 b)` | `0x02051a50` | Choisit la police arg0 (0 à 8), la couleur d'encre arg1 et la couleur de fond arg2 (-1 = transparent) de l'écran courant. | sûr |
| `void Text_SetDrawBuffers(s32 arg0, s32 arg1, s32 arg2)` | `0x02051b1c` | Dirige le texte vers des tampons en mémoire : carte arg0, tuiles arg1, arg2 = 256 couleurs. | sûr |
| `void Text_SetLayer(BgCnt cnt)` | `0x02051b80` | Choisit le calque où écrire le texte d'après son registre BGxCNT arg0 : carte, tuiles et nombre de couleurs. | sûr |
| `s32 Font_IsLoaded(s32 arg0, s32 arg1)` | `0x02051c20` | Renvoie 1 si la police arg0 est chargée ; arg1 = 1 désigne sa variante à caractères étendus. | sûr |
| `void Font_Load(s32 arg0, s32 arg1)` | `0x02051c4c` | Charge de rom.bin la police arg0 (variante arg1) : premier et dernier caractère, hauteur, tables des positions, largeurs et images. | sûr |
| `void Font_Init(void)` | `0x02051d18` | Vide l'état du texte et charge les neuf polices du jeu (fichiers de la table gFontFiles (0x0211e78c)). | sûr |
| `u8 *Text_FormatNumber(s32 value, u8 *buf)` | `0x02051d90` | Écrit le nombre arg0 en décimal dans arg1, avec le séparateur de milliers de la langue, et renvoie arg1. | sûr |
| `u8 *String_Append(u8 *arg0, u8 *arg1)` | `0x02052214` | Ajoute la chaîne arg1 à la fin de la chaîne arg0 et renvoie arg0 (équivalent de strcat). | sûr |
| `M2C_UNK *Text_GetString(M2C_UNK arg0)` | `0x02052258` | Renvoie le texte d'id arg0 dans la langue courante, décodé dans un tampon commun de 0x400 octets. | sûr |
| `u8 Text_GetLanguage(void)` | `0x02052288` | Renvoie la langue des textes : 1 anglais, 2 français, 3 allemand, 4 italien, 5 espagnol. | sûr |
| `void Text_LoadLanguage(void)` | `0x02052298` | Choisit la langue de la console (anglais par défaut), charge son fichier de textes (table gLanguageFiles (0x0211e7d4)) et règle le séparateur de milliers. | sûr |
| `void Text_FormatGroupedNumber(char *out, s32 value)` | `0x020745c4` | Écrit dans arg0 le nombre arg1 avec un séparateur tous les trois chiffres, virgule ou point selon la langue (table gTextThousandSeparators (0x0211fb00)). | sûr |
| `void Keyboard_TypeChar(void *arg0, u8 *arg1)` | `0x0208930c` | Ajoute le caractère *arg1 au texte saisi (+0x5C) si la longueur maximale +0xBD n'est pas atteinte, et crée son sprite à la suite. | sûr |
| `void Keyboard_SetText(u8 *p, volatile u8 *s)` | `0x02089420` | Efface tout le texte saisi puis tape un par un les caractères de la chaîne arg1. | sûr |
| `s32 Keyboard_Update(O *o)` | `0x020894fc` | Gère le stylet sur le clavier : pages, lettres et effacement ; renvoie l'id de texte de la lettre, 0xC37 + page, 0xC3A = effacer, 0xC3B = rien. | sûr |
| `void Keyboard_Open(Obj *o, u32 a1, u8 a2, Pt p4, Pt p5, BgCnt bg, u16 id, u8 a8, u8 a9)` | `0x02089a68` | Prépare et dessine le clavier tactile (9 colonnes, cases de 19 x 30) : arg1 = onglets, arg2 = longueur maximale, arg3 = position du texte saisi, arg4 = position du clavier. | sûr |
| `u8 *Keyboard_Dtor(u8 *arg0)` | `0x02089d54` | Destructeur du clavier tactile : supprime la touche d'effacement et les 16 sprites de lettres s'il a été ouvert. | sûr |
| `void *Keyboard_Ctor(void *arg0)` | `0x02089dc0` | Constructeur du clavier tactile : texte vide, aucune touche enfoncée (+0xBF = -1), pas encore ouvert (+0xC4 = 0). | sûr |
