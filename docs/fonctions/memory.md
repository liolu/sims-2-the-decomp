# Mémoire et listes

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Le jeu a cinq tas créés par `Mem_InitHeaps` (`0x02046668`) ; `Mem_New` (`0x0204688c`) et `Mem_Alloc` (`0x020464d8`) réservent, `Mem_Delete` (`0x02046844`) et `Mem_Free` (`0x0204649c`) libèrent. Les acteurs, contrôleurs et effets sont rangés dans des listes chaînées (`CListManager_...`).

### Pour un mod

- Ne gardez jamais une adresse d'acteur ou de menu d'une image à l'autre : relisez le pointeur global, l'objet a pu être détruit.
- Un mod n'a presque jamais besoin de mémoire du DS : gardez vos données dans vos propres variables. Il en faut seulement pour donner un nouveau texte ou une nouvelle image au jeu ; prenez-la alors avec `Mem_Alloc` (`0x020464d8`).
- `Mem_Copy` (`0x020462cc`) et `Mem_Set` (`0x02046384`) sont les copies et remplissages les plus utilisés du jeu.

## Toutes les fonctions

78 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [itcm](#itcm).

### main

Module principal, toujours chargé, 77 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `u32 BitStream_ReadBits32(BitStream *bs, s32 count)` | `0x0203d3e0` | Lit arg1 bits (32 au plus) dans le flux de bits arg0 par mots de 32 bits et avance la position. | sûr |
| `u8 BitStream_ReadBits8(BitStream *bs, s32 count)` | `0x0203d438` | Lit arg1 bits (8 au plus) dans le flux de bits arg0 et avance la position. | sûr |
| `u32 BitStream_ReadBit(BitStream *bs)` | `0x0203d484` | Lit un seul bit du flux de bits arg0 (position +0, taille +4, tampon +8) et avance la position. | sûr |
| `void BitStream_WriteBits32(BitStream *bs, u32 val, s32 count)` | `0x0203d4a8` | Écrit les arg2 bits de poids faible de arg1 dans le flux arg0, par mots de 32 bits. | sûr |
| `void BitStream_WriteBits8(BitStream *bs, s32 val, s32 count)` | `0x0203d514` | Écrit les arg2 bits (8 au plus) de arg1 dans le flux de bits arg0. | sûr |
| `void BitStream_WriteBit(Bits *s, s32 arg1)` | `0x0203d584` | Écrit le bit arg1 dans le flux de bits arg0 et avance la position. | sûr |
| `void BitStream_Free(void *arg0)` | `0x0203d5c4` | Libère le tampon du flux de bits arg0 et remet position et taille à zéro. | sûr |
| `void BitStream_Alloc(void *arg0, s32 arg1, M2C_UNK arg2)` | `0x0203d5f8` | Alloue dans le tas arg2 un tampon vide de arg1 bits pour le flux arg0, après avoir libéré l'ancien. | sûr |
| `void *BitStream_Dtor(void *arg0)` | `0x0203d674` | Destructeur du flux de bits : libère son tampon et remet ses champs à zéro. | sûr |
| `void BitStream_Ctor(void *arg0)` | `0x0203d6ac` | Constructeur du flux de bits : position, taille et tampon à zéro. | sûr |
| `u16 CListManager_CountNodes(void *arg0, void *arg1)` | `0x02045344` | Compte les éléments en parcourant la liste depuis la tête et renvoie leur nombre. | sûr, original |
| `s32 CListManager_InsertIfEmpty(void *arg0, void *arg1)` | `0x0204536c` | Place le nœud arg1 comme seul élément si la liste arg0 est vide, et renvoie 1 dans ce cas. | sûr |
| `void CListManager_InsertLast(void *arg0, void *arg1, void *arg2)` | `0x020453a4` | Accroche le nœud arg1 à la fin de la liste arg0, en cherchant la fin depuis le nœud arg2. | sûr |
| `s32 CListManager_InitNodeBlock(void *arg0, s32 arg1)` | `0x02045438` | Chaîne entre eux les nœuds d'un nouveau bloc et les ajoute à la réserve de nœuds libres (+0x20). | sûr, original |
| `void CListManager_Grow(void *arg0)` | `0x020454a4` | Alloue dans le tas de la liste (+0x30) un bloc de nœuds supplémentaire quand la réserve est vide. | sûr, original |
| `void CListManager_NodeCtor(void *arg0)` | `0x02045530` | Constructeur d'un nœud de liste : valeur, suivant et précédent à zéro. | sûr |
| `void CListManager_ResetCounters(void *arg0)` | `0x02045544` | Remet à zéro tête, queue, réserve et compteurs de la liste arg0. | sûr, original |
| `s32 CListManager_GetNodeAt(void *arg0, u32 arg1)` | `0x02045570` | Renvoie le nœud de rang arg1 de la liste arg0, en avançant depuis la tête. | sûr |
| `s32 CListManager_GetPrev(void *arg0, void *arg1, s32 arg2)` | `0x020455cc` | Renvoie le nœud précédant arg1 ; arg2 non nul reboucle sur la queue de la liste. | sûr, original |
| `s32 CListManager_GetNext(void *arg0, void *arg1, s32 arg2)` | `0x020455e8` | Renvoie le nœud suivant arg1 ; arg2 non nul reboucle sur la tête de la liste. | sûr, original |
| `void CListManager_SetBlockSize(Func02045604Obj *arg0, s8 arg1)` | `0x02045604` | Règle le nombre de nœuds réservés par bloc (+0x32) de la liste arg0. | sûr |
| `u16 CListManager_GetCount(void *arg0)` | `0x0204560c` | Renvoie le nombre d'éléments (+0x2A) de la liste arg0. | sûr |
| `s32 CListManager_GetTail(void *arg0)` | `0x02045614` | Renvoie le dernier nœud (+8) de la liste arg0, ou zéro si elle est vide. | sûr, original |
| `s32 CListManager_GetHead(void *arg0)` | `0x0204561c` | Renvoie le premier nœud (+4) de la liste arg0, ou zéro si elle est vide. | sûr, original |
| `void CListManager_Clear(u8 *arg0)` | `0x02045624` | Vide la liste arg0 et libère tous ses blocs de nœuds. | sûr, original |
| `void CListManager_UnlinkNode(Func020456acList *list, Func020456acNode *node)` | `0x020456ac` | Décroche le nœud arg1 de la liste arg0 et le rend à la réserve de nœuds libres. | sûr, original |
| `void CListManager_RemoveNode(void *arg0, s32 arg1)` | `0x02045728` | Retire le nœud arg1 de la liste arg0 au moyen de la fonction virtuelle UnlinkNode. | sûr, original |
| `void CListManager_Remove(void *arg0, s32 arg1)` | `0x02045750` | Cherche la valeur arg1 dans la liste arg0 et retire son nœud. | sûr, original |
| `void *CListManager_Find(void *arg0, s32 arg1)` | `0x020457b8` | Renvoie le nœud qui contient la valeur arg1 dans la liste arg0, ou zéro. | sûr, original |
| `void CListManager_AddHead(VA *arg0, void *arg1)` | `0x020457e8` | Ajoute la valeur arg1 au début de la liste arg0, en agrandissant la réserve au besoin. | sûr, original |
| `void CListManager_Add(List *l, u32 v)` | `0x02045894` | Ajoute la valeur arg1 à la fin de la liste arg0, en agrandissant la réserve au besoin. | sûr, original |
| `M2C_UNK **CListManager_BaseDtor(M2C_UNK **arg0)` | `0x02045970` | Destructeur de base appelé par les classes dérivées de CListManager : vide la liste. | sûr, original |
| `BattleModel *CListManager_DeletingDtor(BattleModel *model)` | `0x0204599c` | Destructeur de CListManager qui vide la liste puis libère l'objet lui-même. | sûr, original |
| `M2C_UNK **CListManager_Dtor(M2C_UNK **arg0)` | `0x020459d0` | Destructeur de CListManager : vide la liste et libère ses blocs de nœuds. | sûr, original |
| `void CListManager_CtorWithBlockSize(void *arg0, s8 arg1)` | `0x020459fc` | Constructeur de CListManager avec arg1 nœuds par bloc au lieu de la valeur par défaut. | sûr, original |
| `void CListManager_CtorStatic(void *arg0)` | `0x02045a3c` | Constructeur complet de CListManager, avec 20 nœuds par bloc, utilisé pour les listes globales ou membres. | sûr, original |
| `void CListManager_Ctor(void *arg0)` | `0x02045a80` | Constructeur de base de CListManager, avec 20 nœuds par bloc, appelé par les classes dérivées. | sûr, original |
| `u16 CListManagerParallel_CountNodes(void *arg0, s32 arg1)` | `0x02045ac4` | Compte tous les éléments de la liste, y compris les nœuds accrochés en parallèle. | sûr, original |
| `void *CListManagerParallel_GetEndNode(s32 dummy, void *arg1, u32 arg2)` | `0x02045b10` | Renvoie le premier (arg2 = 0) ou dernier (1) nœud de la chaîne de arg1 ; 2 et 3 font de même côté parallèle. | sûr |
| `s32 CListManagerParallel_GetPrev(void *arg0, void *arg1, s32 arg2)` | `0x02045ba8` | Renvoie le nœud précédant arg1 en tenant compte des chaînes parallèles (+0x10). | sûr, original |
| `s32 CListManagerParallel_GetNext(void *arg0, void *arg1, s32 arg2)` | `0x02045c04` | Renvoie le nœud suivant arg1 en tenant compte des chaînes parallèles (+0xC). | sûr, original |
| `s32 *CListManagerParallel_FindParallel(void *arg0, s32 arg1)` | `0x02045c60` | Cherche la valeur arg1 dans toute la liste, chaînes parallèles comprises, et renvoie son nœud, ou zéro. | sûr, original |
| `void CListManagerParallel_UnlinkNode(void *arg0, void *arg1)` | `0x02045cb4` | Décroche le nœud arg1 de ses quatre liens, met à jour la chaîne parallèle et le rend à la réserve. | sûr, original |
| `void CListManagerParallel_InsertParallel(void *arg0, s32 arg1, void *arg2, s32 arg3)` | `0x02045e10` | Ajoute la valeur arg1 par rapport au nœud arg2 : arg3 = 0 à la suite, 1 en parallèle. | sûr, original |
| `s32 CListManagerParallel_InitNodeBlock(void *arg0, s32 arg1)` | `0x02045ee8` | Chaîne les nœuds de 0x14 octets d'un nouveau bloc et les ajoute à la réserve libre. | sûr, original |
| `void CListManagerParallel_Grow(void *arg0)` | `0x02045f64` | Alloue un bloc supplémentaire de nœuds à liens parallèles quand la réserve est vide. | sûr, original |
| `void CListManagerParallel_NodeCtor(void *arg0)` | `0x02045ff0` | Constructeur d'un nœud de liste parallèle : valeur et quatre liens (+0 à +0x10) à zéro. | sûr |
| `void CListManagerParallel_ClearCounters(void)` | `0x0204600c` | Remet à zéro les compteurs de la liste en appelant CListManager_ResetCounters. | sûr, original |
| `void CListManagerParallel_Remove(void *arg0, s32 arg1)` | `0x02046018` | Cherche la valeur arg1 dans la liste, chaînes parallèles comprises, et retire son nœud. | sûr, original |
| `void CListManagerParallel_Clear(VA *arg0)` | `0x0204605c` | Vide la liste parallèle arg0 et libère tous ses blocs de nœuds. | sûr, original |
| `void CListManagerParallel_AddParallel(void *arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020460d4` | Ajoute une valeur en parallèle d'un nœud existant, au moyen de la fonction virtuelle InsertParallel. | sûr, original |
| `void CListManagerParallel_Add(void **arg0, M2C_UNK arg1)` | `0x020460fc` | Ajoute la valeur arg1 à la suite de la liste, au moyen de la fonction virtuelle InsertParallel. | sûr, original |
| `BattleModel *CListManagerParallel_BaseDtor(BattleModel *model)` | `0x02046120` | Destructeur de base appelé par CControllerManager : vide la liste parallèle. | sûr, original |
| `BattleModel *CListManagerParallel_DeletingDtor(BattleModel *model)` | `0x02046154` | Destructeur de CListManagerParallel qui vide la liste puis libère l'objet. | sûr, original |
| `BattleModel *CListManagerParallel_Dtor(BattleModel *model)` | `0x02046190` | Destructeur de CListManagerParallel : vide la liste et libère ses blocs. | sûr, original |
| `M2C_UNK **CListManagerParallel_Ctor(M2C_UNK **arg0)` | `0x020461c4` | Constructeur de CListManagerParallel : construit la liste de base puis pose sa table virtuelle. | sûr, original |
| `u8 *Mem_Copy(u8 *arg0, u8 *arg1, u32 arg2)` | `0x020462cc` | Copie arg2 octets de arg1 vers arg0, quel que soit l'alignement, et renvoie arg0. | sûr |
| `s32 Mem_Set(s32 arg0, s32 arg1, u32 arg2)` | `0x02046384` | Remplit arg2 octets à arg0 avec la valeur arg1 et renvoie arg0. | sûr |
| `s32 Mem_Resize(s32 arg0, M2C_UNK arg1)` | `0x02046454` | Change à arg1 octets la taille du bloc arg0 dans son propre tas et renvoie arg0. | probable |
| `M2C_UNK *Mem_GetMainAllocator(void)` | `0x02046490` | Renvoie l'allocateur NNS du tas principal (tas 3). | sûr |
| `s32 Mem_Free(M2C_UNK arg0)` | `0x0204649c` | Libère le bloc arg0 dans son propre tas et renvoie sa taille en octets. | sûr |
| `s32 Mem_Alloc(M2C_UNK arg0, s32 arg1, s32 arg2)` | `0x020464d8` | Alloue arg0 octets dans le tas arg1 (0 à 4, 3 = principal) avec l'alignement arg2 ; l'écran secondaire alloue par le haut. | sûr |
| `void *Mem_AllocZeroed(u32 size, s32 id, s32 align)` | `0x02046548` | Alloue arg0 octets dans le tas arg1 avec l'alignement arg2 et les met à zéro. | sûr |
| `s32 Mem_AllocRaw(s32 arg0, s32 arg1, s32 arg2)` | `0x020465f8` | Alloue arg0 octets dans le tas arg1 avec l'alignement arg2, sans les effacer ; copie de Mem_Alloc. | sûr |
| `void Mem_InitHeaps(void)` | `0x02046668` | Crée les cinq tas du jeu (gHeaps (0x02139ea0)) : 0xA000, 0x4800 et 0x4F38 octets, le reste de la mémoire principale, puis la DTCM. | sûr |
| `void Mem_DeleteArray(s32 arg0)` | `0x0204681c` | Libère un tableau alloué par Mem_NewArray (opérateur delete[] du jeu) ; ne fait rien si arg0 est nul. | sûr |
| `void Mem_Delete(s32 arg0)` | `0x02046844` | Opérateur delete du jeu : libère l'objet arg0 s'il n'est pas nul. | sûr |
| `void Mem_NewDefault(M2C_UNK arg0)` | `0x0204686c` | Alloue arg0 octets dans le tas 2 avec un alignement de 4 (opérateur new par défaut). | sûr |
| `void Mem_NewArray(void)` | `0x02046880` | Opérateur new[] du jeu : alloue arg0 octets dans le tas arg1 avec l'alignement arg2. | sûr |
| `void Mem_New(void)` | `0x0204688c` | Opérateur new du jeu : alloue arg0 octets dans le tas arg1 avec l'alignement arg2. | sûr |
| `void radmemset16(s32 *arg0, s32 arg1, u32 arg2)` | `0x020daf48` | Remplit la mémoire arg0 avec la valeur 16 bits arg1, répétée arg2 fois ; fonction de la bibliothèque RAD utilisée par Bink. | sûr, bibliothèque |
| `void radfree(u8 *arg0)` | `0x020de890` | Libère un bloc donné par radmalloc, avec la fonction du jeu ou le tas du système selon l'octet placé avant le bloc. | sûr, bibliothèque |
| `void *radmalloc(u32 size)` | `0x020de8e4` | Alloue arg0 octets alignés sur 32 pour Bink, avec la fonction donnée par le jeu ou le tas du système. Renvoie 0 si échec ou taille nulle. | sûr, bibliothèque |
| `void RADSetMemory_Internal(void *a, void *b)` | `0x020de990` | Enregistre les fonctions d'allocation (gRadAlloc (0x02143008)) et de libération (gRadFree (0x0214300c)) utilisées par radmalloc et radfree. | sûr |
| `s32 Bink_PushMallocCommit(s32 arg0)` | `0x020e3bac` | Alloue en un seul bloc arg0 octets et toutes les zones notées d'avance, puis écrit l'adresse de chacune dans son pointeur. Renvoie le bloc ou 0. | sûr |
| `s32 Bink_PushMallocGetTotal(void)` | `0x020e3c4c` | Renvoie la taille totale des zones notées d'avance et pas encore allouées par Bink. | sûr |
| `void Bink_PushMallocAdd(s32 arg0, u32 arg1)` | `0x020e3c5c` | Note une zone à allouer plus tard : arg0 = adresse du pointeur à remplir, arg1 = taille arrondie à 32 ; agrandit la liste si elle est pleine. | sûr |

### itcm

ITCM (mémoire rapide), toujours chargé, 1 fonction.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void Mem_UncompressEscapeLz(void)` | `0x01ff8000` | Décompresse une ressource de type 6 (LZ à code d'échappement) : arg0 = source après l'en-tête de 4 octets, arg1 = destination écrite en 16 bits, arg2 = taille. | probable |
