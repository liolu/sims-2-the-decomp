# Calcul et hasard

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Les nombres à virgule sont en virgule fixe : 0x1000 = 1,0. Vecteurs `Vec3_...`, matrices `MTX_...`, trigonométrie `FX_...`. Le hasard vient de `Random_GetUpTo` (`0x0204ca70`), `Random_GetRange` (`0x0204cbb4`) et `Random_Chance` (`0x0204c928`) (en pour cent).

### Pour un mod

- Toutes les loteries du jeu passent par ces trois fonctions, mais les changer pour tout le jeu a beaucoup d'effets : visez plutôt la fonction qui les appelle.

```lua
-- observer les tirages « en pour cent »
nds.hook(0x0204c928, function(pourcent, r1, r2, r3, original)
	local oui, r = original(pourcent, r1, r2, r3)
	nds.log("tirage", pourcent, oui)
	return oui, r
end)
```

## Toutes les fonctions

122 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [itcm](#itcm).

### main

Module principal, toujours chargé, 111 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void Sqrt(void)` | `0x0200025e` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void Div(void)` | `0x020003ae` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void Mod(void)` | `0x02000722` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void Mtx_CtorEmpty(void)` | `0x02015334` | Constructeur vide de matrice : renvoie simplement l'adresse reçue sans rien initialiser. | sûr |
| `void Vec3_Set(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3)` | `0x02015338` | Remplit un Vec3 avec les trois composantes Fx32 reçues : arg1 = x, arg2 = y, arg3 = z. | sûr |
| `void Fx_FromInt(s32 *arg0, s32 arg1)` | `0x02015354` | Convertit un entier en virgule fixe Fx32 (décalage de 12 bits) et le range dans arg0. | sûr |
| `void Vec3_CtorZero(s32 *arg0)` | `0x02015360` | Constructeur de Vec3 qui met les trois composantes à zéro et renvoie son adresse. | sûr |
| `void Vec3_Clear(void *arg0)` | `0x02015394` | Met à zéro les trois composantes d'un Vec3 existant. | sûr |
| `s32 Fx_GetRaw(s32 *arg0)` | `0x02015efc` | Renvoie la valeur brute contenue dans un nombre à virgule fixe Fx32. | sûr |
| `s32 Fx_GetShift(void)` | `0x02017214` | Renvoie 12, le nombre de bits de la partie décimale des nombres Fx32. | sûr |
| `void Fx_CopyCtor(s32 *arg0, s32 *arg1)` | `0x0201f128` | Constructeur de copie d’un nombre à virgule fixe : copie le mot de arg1 dans arg0. | sûr |
| `void Vec3_CopyCtor(void *arg0, void *arg1)` | `0x0201f134` | Constructeur de copie de Vec3 : copie les trois composantes de arg1 dans arg0. | sûr |
| `void Rot3_CopyCtor(Func0202a408Vec *arg0, Func0202a408Vec *arg1)` | `0x0202a408` | Constructeur de copie d’une rotation de trois angles Fx32 : copie arg1 dans arg0 ; sert au champ rotation des transformations. | probable |
| `u32 Random_Reload(void)` | `0x0204c76c` | Régénère les 624 mots de la table du générateur aléatoire Mersenne Twister (gRandomTable (0x0213d7a0)). | sûr |
| `s32 Random_Chance(u32 n)` | `0x0204c928` | Renvoie 1 avec arg0 % de chances, d'après un tirage entre 0 et 100. | sûr |
| `u32 Random_GetUpToFast(s32 arg0)` | `0x0204c9c4` | Renvoie un nombre entre 0 et arg0 inclus, tiré du flux secondaire rapide utilisé notamment par les sons. | sûr |
| `u16 Random_GetUpTo(u16 n)` | `0x0204ca70` | Renvoie un nombre aléatoire entre 0 et arg0 inclus (Mersenne Twister). | sûr |
| `s32 Random_GetRangeFast(s32 arg0, s32 arg1)` | `0x0204cb08` | Renvoie un nombre entre arg0 et arg1 inclus, tiré du flux secondaire rapide utilisé par les particules. | sûr |
| `s32 Random_GetRange(s32 arg0, s32 arg1)` | `0x0204cbb4` | Renvoie un nombre aléatoire entre arg0 et arg1 inclus (Mersenne Twister). | sûr |
| `void Random_SetSeed(u32 seed)` | `0x0204cc68` | Initialise la table du Mersenne Twister (624 mots) avec la graine arg0. | sûr |
| `void Random_Init(void)` | `0x0204ccf8` | Crée le générateur aléatoire et prend pour graine la date et l'heure de la console. | sûr |
| `s32 Fx_IsLess(s32 *arg0, Fx v)` | `0x020670e4` | Compare deux nombres à virgule fixe : renvoie 1 si *arg0 est plus petit que arg1. | sûr |
| `void Fx_Negate(s32 *arg0, s32 *arg1)` | `0x02067104` | Écrit dans arg0 l'opposé du nombre à virgule fixe lu dans arg1. | sûr |
| `s32 Fx_IsGreater(s32 *arg0, Fx v)` | `0x02067114` | Compare deux nombres à virgule fixe : renvoie 1 si *arg0 est plus grand que arg1. | sûr |
| `void Fx_Mul(s32 *arg0, s32 *arg1, Fx v)` | `0x02067134` | Multiplie deux nombres à virgule fixe 20.12 (*arg1 par arg2) avec arrondi et écrit le résultat dans arg0. | sûr |
| `void Fx_SetRaw(s32 *arg0, s32 arg1)` | `0x02067164` | Écrit dans arg0 la valeur brute arg1, sans conversion (0x1000 vaut 1.0). | sûr |
| `void Fx_Assign(s32 *arg0, Fx v)` | `0x0206716c` | Copie le nombre à virgule fixe arg1 dans arg0 (opérateur d'affectation). | sûr |
| `void Fx_Sub(s32 *arg0, s32 *arg1, Fx v)` | `0x02067180` | Écrit dans arg0 la différence des nombres à virgule fixe *arg1 et arg2. | sûr |
| `void Vec2_Copy(s32 *arg0, s32 *arg1)` | `0x0206e2d8` | Copie un vecteur à deux composantes (X puis Y) de arg1 vers arg0 ; sert à placer les sprites. | sûr |
| `void Vec2_SetFromFx(void *arg0, s32 *arg1, s32 *arg2)` | `0x0206fa7c` | Construit dans arg0 un vecteur à deux composantes à partir de deux nombres à virgule fixe pointés par arg1 et arg2. | sûr |
| `void Vec3_Copy(s32 *arg0, s32 *arg1)` | `0x02085fa0` | Copie les trois composantes Fx32 du vecteur arg1 dans arg0. | sûr |
| `void Vec2_SetZero(s32 *arg0)` | `0x020ae128` | Met à zéro les deux composantes Fx32 du vecteur 2D arg0. | sûr |
| `void Vec2_Scale(s32 *arg0, s32 *arg1)` | `0x020ae150` | Multiplie sur place le vecteur 2D arg0 par le nombre Fx32 pointé par arg1. | sûr |
| `void Fx_Divide(s32 *arg0, s32 *arg1, Fx v)` | `0x020ae1c0` | Divise le nombre Fx32 pointé par arg1 par arg2 et range le quotient dans arg0, avec le diviseur matériel. | sûr |
| `void Fx_FromDouble(s32 *arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020ae1e8` | Convertit un nombre à virgule flottante double en Fx32 (multiplié par 4096) et le range dans arg0. | sûr |
| `Fx32 Vec2_Length(const Vec2 *v)` | `0x020ae21c` | Renvoie la longueur du vecteur 2D arg0 en Fx32, par la racine carrée de x² + y². | sûr |
| `s32 Vec3_NotEqual(s32 *arg0, s32 *arg1)` | `0x020b28e8` | Renvoie 1 si les Vec3 arg0 et arg1 diffèrent par au moins une composante, sinon 0. | sûr |
| `void Transform_SetPosition(u8 *arg0, u32 *arg1)` | `0x020b2940` | Copie la position arg1 dans la transformation arg0 si elle a changé, et lève alors +0x64 pour faire recalculer la matrice. | sûr |
| `void Vec3_Subtract(s32 *arg0, s32 *arg1, s32 *arg2)` | `0x020b29cc` | Range dans arg0 la différence des Vec3 arg1 - arg2, composante par composante. | sûr |
| `void Fx_Add(s32 *arg0, s32 *arg1, Fx v)` | `0x020b2a1c` | Range dans arg0 la somme du nombre Fx32 pointé par arg1 et de arg2. | sûr |
| `void Fx_MulAssign(s32 *arg0, Fx v)` | `0x020b2a38` | Multiplie sur place le nombre Fx32 pointé par arg0 par arg1, avec arrondi. | sûr |
| `void Vec3_Add(s32 *arg0, s32 *arg1, s32 *arg2)` | `0x020b2a78` | Range dans arg0 la somme des Vec3 arg1 et arg2, composante par composante. | sûr |
| `void Rot3_Sub(s32 *arg0, s32 *arg1, s32 *arg2)` | `0x020c159c` | Soustrait deux rotations de 3 angles Fx32 : arg0 = arg1 - arg2. | sûr |
| `void Rot3_Copy(s32 *arg0, s32 *arg1)` | `0x020c15ec` | Copie une rotation de 3 angles Fx32 de arg1 vers arg0. | sûr |
| `s32 Music_GetHwDivResult(void)` | `0x020d4138` | Attend la fin du diviseur matériel de la DS (registre 0x04000280) puis renvoie le quotient 32 bits lu en 0x040002A0 ; aide du calcul de tempo. | sûr |
| `void Music_StartHwDiv(u32 arg0, u32 arg1)` | `0x020d415c` | Lance une division 32 bits sur 32 bits du diviseur matériel : arg0 = numérateur, arg1 = dénominateur ; le résultat se lit ensuite séparément. | sûr |
| `fx32 Music_HwDivide(fx32 num, fx32 mod)` | `0x020d418c` | Divise arg0 par arg1 avec le diviseur matériel de la DS, attend la fin du calcul et renvoie le quotient 32 bits ; aide du calcul de tempo. | sûr |
| `void Plane_Copy(s32 *arg0, s32 *arg1)` | `0x020da00c` | Copie un plan de quatre mots (normale x, y, z et distance) de arg1 vers arg0. | sûr |
| `Vec3 Vec3_ProjectOnPlane(const Vec3 *a, const Vec3 *n)` | `0x020da758` | Renvoie le vecteur arg0 sans sa composante le long de la normale arg1, ce qui donne un glissement parallèle au plan. | sûr |
| `u32 mult64andshift(u32 a, u32 b, s32 n)` | `0x020daf74` | Multiplie arg0 par arg1 sur 64 bits puis décale le résultat de arg2 bits vers la droite ; aide de calcul de Bink. | sûr |
| `u32 mult64anddiv(u32 a, u32 b, u32 c)` | `0x020daf90` | Multiplie arg0 par arg1 sur 64 bits puis divise par arg2, sans débordement ; Bink s'en sert pour les temps et les tailles. | sûr, bibliothèque |
| `void fftsg_dctsub(s32 n, s32 *a, s32 nc, s32 *c)` | `0x020e4868` | Étape propre à la DCT : combine les éléments symétriques du tableau arg1 avec la table de cosinus arg3. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_rftbsub(s32 n, s32 *a, s32 nc, s32 *c)` | `0x020e4938` | Passage du format réel au format complexe avant la FFT réelle inverse ; arg0 = taille, arg1 = données, arg3 = table de cosinus. | sûr, bibliothèque |
| `void fftsg_rftfsub(s32 n, s32 *a, s32 nc, s32 *c)` | `0x020e4a48` | Passage du format complexe au format réel après la FFT réelle directe ; arg0 = taille, arg1 = données, arg3 = table de cosinus. | sûr, bibliothèque |
| `void fftsg_cftx020(s32 *p)` | `0x020e4b58` | Papillon de FFT à deux points complexes, appliqué sur place aux quatre valeurs de arg0. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_cftb040(s32 *p)` | `0x020e4b98` | FFT complexe inverse à quatre points, calculée sur place sur les huit valeurs de arg0. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_cftf040(s32 *p)` | `0x020e4c28` | FFT complexe directe à quatre points, calculée sur place sur les huit valeurs de arg0. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_cftf082(s32 *a, s32 *w)` | `0x020e4cb8` | Bloc de FFT complexe à huit points avec rotations intégrées (arg1 = table), deuxième variante de l'algorithme split-radix. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_cftf081(s32 *a, s32 *w)` | `0x020e4fac` | Bloc de FFT complexe à huit points sans rotation d'entrée (arg1 = table), première variante de l'algorithme split-radix. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_cftf162(s32 *a, s32 *w)` | `0x020e519c` | Bloc de FFT complexe à seize points avec rotations intégrées (arg1 = table), deuxième variante de l'algorithme split-radix. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_cftf161(s32 *a, s32 *w)` | `0x020e5b00` | Bloc de FFT complexe à seize points sans rotation d'entrée (arg1 = table), première variante de l'algorithme split-radix. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_cftfx42(s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020e60f4` | Traite les quatre derniers sous-blocs d'une FFT en alternant les deux variantes à 16 points (arg0 = 0x80) ou à 8 points. Version en virgule fixe 8.24 de la bibliothèque Ooura. | probable |
| `void fftsg_cftfx41(s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020e6198` | Traite les quatre derniers sous-blocs d'une FFT avec la première variante, sauf le deuxième, à 16 points (arg0 = 0x80) ou à 8 points. | sûr, bibliothèque |
| `void fftsg_cftmdl2(s32 n, s32 *a, s32 *w)` | `0x020e6238` | Étage intermédiaire de la FFT split-radix avec rotations en entrée ; arg0 = taille, arg1 = données, arg2 = table. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_cftmdl1(s32 n, s32 *a, s32 *w)` | `0x020e6ab4` | Étage intermédiaire de la FFT split-radix avec rotations en sortie ; arg0 = taille, arg1 = données, arg2 = table. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_cftexp2(s32 n, s32 *a, s32 nw, s32 *w)` | `0x020e705c` | Parcourt sans récursion tous les étages restants d'un sous-bloc de FFT de deuxième type, jusqu'à 512 valeurs. Nom probable, tiré d'une version plus ancienne de la bibliothèque Ooura. | probable |
| `void fftsg_cftexp1(s32 n, s32 *a, s32 nw, s32 *w)` | `0x020e72e0` | Parcourt sans récursion tous les étages restants d'un sous-bloc de FFT de premier type, jusqu'à 512 valeurs. Nom probable, tiré d'une version plus ancienne de la bibliothèque Ooura. | probable |
| `void fftsg_cftrec2(s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020e7534` | Traite un sous-bloc de FFT de deuxième type : un étage, puis quatre quarts par récursion si la taille dépasse 512. Nom probable, tiré d'une version plus ancienne de la bibliothèque Ooura. | probable |
| `void fftsg_cftrec1(s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020e75d4` | Traite un sous-bloc de FFT de premier type : un étage, puis quatre quarts par récursion si la taille dépasse 512. Nom probable, tiré d'une version plus ancienne de la bibliothèque Ooura. | probable |
| `void fftsg_cftb1st(s32 n, s32 *a, s32 *w)` | `0x020e7684` | Premier étage de la FFT complexe inverse, avec conjugaison des données ; arg0 = taille, arg1 = données, arg2 = table. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_cftf1st(s32 n, s32 *a, s32 *w)` | `0x020e844c` | Premier étage de la FFT complexe directe ; arg0 = taille, arg1 = données, arg2 = table. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_bitrv208neg(s32 *p)` | `0x020e9200` | Remet dans l'ordre les huit résultats complexes d'une petite FFT inverse, par simples échanges dans arg0. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_bitrv208(s32 *arg0)` | `0x020e9288` | Remet dans l'ordre (bits inversés) les huit résultats complexes d'une petite FFT directe, par simples échanges dans arg0. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_bitrv216neg(s32 *d)` | `0x020e92d0` | Remet dans l'ordre les seize résultats complexes d'une petite FFT inverse, par simples échanges dans arg0. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_bitrv216(struct S *s)` | `0x020e9458` | Remet dans l'ordre (bits inversés) les seize résultats complexes d'une petite FFT directe, par simples échanges dans arg0. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_bitrv2conj(s32 n, s32 *ip, s32 *a)` | `0x020e9580` | Remet dans l'ordre et conjugue les résultats d'une FFT inverse de taille arg0 ; arg1 = table d'indices, arg2 = données. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_bitrv2(s32 n, s32 *ip, s32 *a)` | `0x020e9930` | Remet dans l'ordre (bits inversés) les résultats d'une FFT directe de taille arg0 ; arg1 = table d'indices, arg2 = données. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_cftbsub(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x020e9c38` | FFT complexe inverse : choisit les étages selon la taille arg0 puis remet les données dans l'ordre. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_cftfsub(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x020e9d9c` | FFT complexe directe : choisit les étages selon la taille arg0 puis remet les données dans l'ordre. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_makect(s32 arg0, void *arg1, s32 *arg2)` | `0x020e9f00` | Calcule la table de cosinus de taille arg0 dans arg2, pour la FFT réelle et la DCT ; note sa taille dans arg1. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_makewt(s32 nw, s32 *ip, s32 *w)` | `0x020ea004` | Calcule la table des rotations de la FFT pour la taille arg0 dans arg2 et note cette taille dans arg1. Version en virgule fixe 8.24 de la bibliothèque Ooura. | sûr, bibliothèque |
| `void fftsg_ddct(s32 n, s32 lvl, s32 *buf, s32 *st, s32 *tmp)` | `0x020ea308` | Transformée en cosinus de arg0 points : arg1 négatif = DCT, sinon DCT inverse ; les données arg2 sont remplacées. Utilisée par l'audio Bink. | sûr, bibliothèque |
| `void fftsg_rdft(s32 arg0, s32 arg1, void *arg2, void *arg3, s32 arg4)` | `0x020ea504` | Transformée de Fourier réelle de arg0 points : arg1 négatif = inverse, sinon directe ; les données arg2 sont remplacées. Utilisée par l'audio Bink. | sûr, bibliothèque |
| `void MTX_Identity33_(register Mtx33* m)` | `0x020f507c` | Fonction de bibliothèque : matrices. | sûr, bibliothèque |
| `void MTX_ScaleApply33(const Mtx33 *src, Mtx33 *dst, s32 x, s32 y, s32 z)` | `0x020f50a0` | Fonction de bibliothèque : matrices. | sûr, bibliothèque |
| `void MTX_Identity43_(register Mtx43* m)` | `0x020f5164` | Fonction de bibliothèque : matrices. | sûr, bibliothèque |
| `void MTX_Copy43To44_(register const Mtx43* src, register Mtx44* dst)` | `0x020f518c` | Fonction de bibliothèque : matrices. | sûr, bibliothèque |
| `void MTX_Concat43(const Mtx43 *a, const Mtx43 *b, Mtx43 *ab)` | `0x020f51c0` | Fonction de bibliothèque : matrices. | sûr, bibliothèque |
| `int MTX_Inverse43(const MtxFx43 *pSrc, MtxFx43 *pDst)` | `0x020f53e0` | Fonction de bibliothèque : matrices. | sûr, bibliothèque |
| `void MTX_ScaleApply43(const Mtx43 *src, Mtx43 *dst, s32 x, s32 y, s32 z)` | `0x020f5774` | Fonction de bibliothèque : matrices. | sûr, bibliothèque |
| `void MTX_Identity44_(register Mtx44* m)` | `0x020f57b4` | Fonction de bibliothèque : matrices. | sûr, bibliothèque |
| `void MTX_Copy44To33_(MtxFx44 *src, MtxFx33 *dest)` | `0x020f57e0` | Fonction de bibliothèque : matrices. | sûr, bibliothèque |
| `void MTX_Copy44To43_(register const Mtx44* src, register Mtx43* dst)` | `0x020f5808` | Fonction de bibliothèque : matrices. | sûr, bibliothèque |
| `void MTX_Transpose44_(register const MtxFx44 *pSrc, register MtxFx44 *pDst)` | `0x020f583c` | Fonction de bibliothèque : matrices. | sûr, bibliothèque |
| `void MTX_Concat44(const Mtx44 *a, const Mtx44 *b, Mtx44 *ab)` | `0x020f5870` | Fonction de bibliothèque : matrices. | sûr, bibliothèque |
| `void MTX_ScaleApply44(const MtxFx44 *source, MtxFx44 *result, fx32 x, fx32 y, fx32 z)` | `0x020f5b94` | Fonction de bibliothèque : matrices. | sûr, bibliothèque |
| `void FX_DivAsync(fx32 num, fx32 den)` | `0x020f5d70` | Fonction de bibliothèque : virgule fixe. | sûr, bibliothèque |
| `fx32 FX_GetSqrtResult(void)` | `0x020f5da8` | Fonction de bibliothèque : virgule fixe. | sûr, bibliothèque |
| `void FX_InvAsync(fx32 x)` | `0x020f5dd4` | Fonction de bibliothèque : virgule fixe. | sûr, bibliothèque |
| `fx32 FX_GetDivResult(void)` | `0x020f5e10` | Fonction de bibliothèque : virgule fixe. | sûr, bibliothèque |
| `s32 FX_Sqrt(s32 value)` | `0x020f5e4c` | Fonction de bibliothèque : virgule fixe. | sûr, bibliothèque |
| `void FX_Inv(void)` | `0x020f5e9c` | Fonction de bibliothèque : virgule fixe. | sûr, bibliothèque |
| `void FX_Div(void)` | `0x020f5eb8` | Fonction de bibliothèque : virgule fixe. | sûr, bibliothèque |
| `void VEC_Normalize(const Vec *src, Vec *dst)` | `0x020f5ed4` | Fonction de bibliothèque : vecteurs. | sûr, bibliothèque |
| `s32 VEC_Mag(const Vec *v)` | `0x020f6014` | Fonction de bibliothèque : vecteurs. | sûr, bibliothèque |
| `void VEC_CrossProduct(const Vec *a, const Vec *b, Vec *axb)` | `0x020f607c` | Fonction de bibliothèque : vecteurs. | sûr, bibliothèque |
| `fx16 FX_Atan2(fx32 y, fx32 x)` | `0x020f6118` | Fonction de bibliothèque : virgule fixe. | sûr, bibliothèque |
| `fx16 FX_Atan(fx32 x)` | `0x020f62f4` | Fonction de bibliothèque : virgule fixe. | sûr, bibliothèque |
| `void CPi_RestoreContext(const struct ARMMathState *s)` | `0x02100e94` | Fonction de bibliothèque : coprocesseur de calcul. | probable, bibliothèque |
| `void CP_SaveContext(struct ARMMathState *s)` | `0x02100f00` | Fonction de bibliothèque : coprocesseur de calcul. | sûr, bibliothèque |
| `u8 MATH_CountPopulation(u32 arg0)` | `0x021076ec` | Fonction de bibliothèque : calcul. | sûr, bibliothèque |

### itcm

ITCM (mémoire rapide), toujours chargé, 11 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void Mtx_TransformPoint44(Vec3 *out, const Mtx44 *m, const Vec3 *v)` | `0x01ffb98c` | Multiplie un point Vec3 par une matrice 4x4, translation comprise : arg0 = résultat, arg1 = matrice, arg2 = point. | sûr |
| `void Mtx_SetRotation(Mtx *m, const Vec3 *r)` | `0x01ffba84` | Remplit la partie rotation d'une matrice 4x4 à partir d'un Vec3 d'angles d'Euler en radians Fx32, avec la table de sinus gSinTable (0x0212b360). | sûr |
| `void Vec2_Rotate(Vec2 *v, const Fx32 &a)` | `0x01ffbe34` | Fait tourner un vecteur 2D d'un angle en radians Fx32 à l'aide de la table de sinus gSinTable (0x0212b360). | sûr |
| `void Vec3_RotateY(Vec3 *v, const Fx32 &a)` | `0x01ffbf5c` | Fait tourner un Vec3 autour de l'axe Y d'un angle en radians Fx32 ; la composante Y reste inchangée. | sûr |
| `void Vec3_RotateX(Vec3 *v, const Fx32 &a)` | `0x01ffc084` | Fait tourner un Vec3 autour de l'axe X d'un angle en radians Fx32 ; la composante X reste inchangée. | sûr |
| `void Vec3_LengthSqShifted(s32 *arg0, s32 *arg1, s32 arg2)` | `0x01ffc1ac` | Calcule la longueur au carré d'un Vec3 après un décalage arg2 qui évite les débordements sur les grandes distances. | sûr |
| `void Vec3_LengthSq(s32 *arg0, Vec *v)` | `0x01ffc22c` | Renvoie la longueur au carré d'un Vec3 en Fx32, somme arrondie des carrés de x, y et z. | sûr |
| `void Vec3_Length(s32 *out, const Vec *v)` | `0x01ffc270` | Renvoie la longueur d'un Vec3 en Fx32 au moyen de la racine carrée matérielle de la console. | sûr |
| `void Vec3_GetNormalized(s32 *arg0, s32 *arg1)` | `0x01ffc2ec` | Copie un Vec3 dans le résultat puis le ramène à la longueur 1, sans modifier l'original. | sûr |
| `void Vec3_Normalize(Vec3 *v)` | `0x01ffc328` | Ramène sur place un Vec3 à la longueur 1 avec le diviseur matériel ; un vecteur nul reste nul. | sûr |
| `void Vec3_Dot(s32 *arg0, s32 *arg1, s32 *arg2)` | `0x01ffc4fc` | Renvoie le produit scalaire de deux Vec3 en virgule fixe Fx32. | sûr |
