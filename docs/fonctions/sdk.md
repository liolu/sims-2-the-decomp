# Bibliothèque Nintendo

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Le SDK de Nintendo : fils et interruptions (`OS_...`), graphisme (`GX_...`), cartouche (`CARD_...`), sans fil (`WM_...`), horloge (`RTC_...`), et NitroSystem (`NNS_...`). Ces noms sont publics et les mêmes dans beaucoup de jeux DS.

### Pour un mod

- Le runtime natif remplace déjà une partie de ces fonctions : une accroche sur l'une d'elles peut ne jamais être appelée. Accrochez plutôt la fonction du jeu qui s'en sert.
- N'appelez pas une fonction qui attend (`OS_WaitIrq`, `OS_Sleep`...) depuis `nds.on_frame` : le jeu se bloquerait.

## Toutes les fonctions

555 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [itcm](#itcm).

### main

Module principal, toujours chargé, 550 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void IntrWait(void)` | `0x02000096` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void HuffUnCompReadByCallback(void)` | `0x02000100` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void VBlankIntrWait(void)` | `0x02000178` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void CpuSet(void)` | `0x020001e8` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void GetCRC16(void)` | `0x020002c8` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void CpuFastSet(void)` | `0x0200034a` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void SoftReset(void)` | `0x020003f6` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void LZ77UnCompReadNormalWrite8bit(void)` | `0x0200044e` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void IsDebugger(void)` | `0x020004b6` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void BitUnPack(void)` | `0x02000504` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void Halt(void)` | `0x0200056c` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void LZ77UnCompReadByCallbackWrite16bit(void)` | `0x020005d8` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void RLUnCompReadByCallbackWrite16bit(void)` | `0x0200063e` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void WaitByLoop(void)` | `0x020006b8` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void RLUnCompReadNormalWrite8bit(void)` | `0x0200078c` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `void INITi_CpuClear32(void)` | `0x02000900` | Routine de démarrage qui remplit de la valeur r0 une zone mémoire commençant à r1 sur r2 octets, mot par mot. | probable |
| `s32 NNS_FndGetNextListObject(Func020EC4F4Obj *arg0, s32 arg1)` | `0x020ec4f4` | Parcourt une liste chaînée NNSFndList : renvoie l'objet qui suit `arg1`, ou le premier objet de la liste `arg0` si `arg1` vaut 0 (décalage du lien en +0xA). | sûr, bibliothèque |
| `void NNS_FndAppendListObject(NNSFndList *list, void *object)` | `0x020ec50c` | Fonction de bibliothèque : tas et listes (NitroSystem). | probable, bibliothèque |
| `void SetFirstObject(NNSFndList *list, void *object)` | `0x020ec578` | Insère le tout premier objet dans une liste vide : tête et queue pointent sur `object`, ses liens passent à NULL et le compteur augmente de 1. | sûr, bibliothèque |
| `void NNS_FndInitList(void *arg0, s16 arg1)` | `0x020ec5b8` | Fonction de bibliothèque : tas et listes (NitroSystem). | sûr, bibliothèque |
| `void NNSi_FndInitHeapHead(void *arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4)` | `0x020ec5d0` | Fonction de bibliothèque : tas et listes (NitroSystem). | sûr, bibliothèque |
| `u16 NNS_FndGetGroupIDForMBlockExpHeap(const void *memBlock)` | `0x020ec6fc` | Renvoie l'identifiant de groupe d'un bloc alloué dans un tas étendu, lu dans l'en-tête placé juste avant `memBlock`. | sûr, bibliothèque |
| `s32 NNS_FndGetSizeForMBlockExpHeap(void *arg0)` | `0x020ec710` | Renvoie la taille en octets d'un bloc alloué dans un tas étendu, lue dans l'en-tête placé avant le pointeur `arg0`. | sûr, bibliothèque |
| `u16 NNS_FndSetGroupIDForExpHeap(u32 arg0, u16 arg1)` | `0x020ec718` | Fixe le groupe `arg1` donné aux prochains blocs alloués dans le tas étendu `arg0` (champ +0x34) et renvoie l'ancien groupe. | sûr, bibliothèque |
| `u16 NNS_FndSetAllocModeForExpHeap(NNSFndHeapHandle heap, u16 mode)` | `0x020ec728` | Fonction de bibliothèque : tas et listes (NitroSystem). | sûr, bibliothèque |
| `void NNS_FndFreeToExpHeap(NNSFndHeapHandle heap, void *memBlock)` | `0x020ec758` | Fonction de bibliothèque : tas et listes (NitroSystem). | sûr, bibliothèque |
| `u32 NNS_FndResizeForMBlockExpHeap(HeapHandle heap, void *memBlock, u32 size)` | `0x020ec798` | Agrandit ou rétrécit sur place le bloc `memBlock` d'un tas étendu, en prenant ou rendant l'espace libre voisin ; renvoie la nouvelle taille, 0 en cas d'échec. | sûr, bibliothèque |
| `void *NNS_FndAllocFromExpHeapEx(UnkExpHeap *heap, u32 size, int alignment)` | `0x020ec920` | Fonction de bibliothèque : tas et listes (NitroSystem). | sûr, bibliothèque |
| `UnkExpHeap *NNS_FndCreateExpHeapEx(void *start, u32 size, u16 option)` | `0x020ec964` | Fonction de bibliothèque : tas et listes (NitroSystem). | sûr, bibliothèque |
| `void NNS_FndInitAllocatorForExpHeap(void *arg0, s32 arg1, s32 arg2)` | `0x020ecf00` | Fonction de bibliothèque : tas et listes (NitroSystem). | sûr, bibliothèque |
| `void NNS_FndFreeToAllocator(void **arg0, s32 arg1)` | `0x020ecf20` | Fonction de bibliothèque : tas et listes (NitroSystem). | sûr, bibliothèque |
| `void *NNS_FndAllocFromAllocator(UnkFndAllocator *allocator, u32 size)` | `0x020ecf40` | Fonction de bibliothèque : tas et listes (NitroSystem). | sûr, bibliothèque |
| `s32 FreeTexVram_(void)` | `0x020ecf88` | Fonction de libération de VRAM de texture par défaut (pointeur data_02138a6c) : aucun gestionnaire n'est installé, elle renvoie toujours l'erreur -1. | sûr, bibliothèque |
| `s32 AllocTexVram_(void)` | `0x020ecf90` | Fonction d'allocation de VRAM de texture par défaut (pointeur gAllocTexVramFunc (0x02138a68)) : aucun gestionnaire n'est installé, elle renvoie toujours la clé d'erreur 0. | sûr, bibliothèque |
| `s32 FreePlttVram_(void)` | `0x020ecf98` | Fonction de libération de VRAM de palette par défaut (pointeur gFreePlttVramFunc (0x02138a74)) : aucun gestionnaire n'est installé, elle renvoie toujours l'erreur -1. | sûr, bibliothèque |
| `s32 AllocPlttVram_(void)` | `0x020ecfa0` | Fonction d'allocation de VRAM de palette par défaut (pointeur gAllocPlttVramFunc (0x02138a70)) : aucun gestionnaire n'est installé, elle renvoie toujours la clé d'erreur 0. | sûr, bibliothèque |
| `BOOL NNS_GfdRegisterNewVramTransferTask(u32 type, u32 dstAddr, const void *pSrc, u32 szByte)` | `0x020ecfa8` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `void NNS_GfdDoVramTransfer(void)` | `0x020ed028` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `void NNS_GfdInitVramTransferManager(s32 arg0, s32 arg1)` | `0x020ed094` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `s32 NNSi_GfdPopVramTransferTaskQueue(Func020ed0b4Obj *arg0)` | `0x020ed0b4` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `s32 NNSi_GfdGetEndVramTransferTaskQueue(Func020ed0f8Obj *arg0)` | `0x020ed0f8` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | probable, bibliothèque |
| `s32 NNSi_GfdGetFrontVramTransferTaskQueue(void *arg0)` | `0x020ed108` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `s32 NNSi_GfdPushVramTransferTaskQueue(Func020ed118Obj *arg0)` | `0x020ed118` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `void DoTransfer2dObjCharSub(void)` | `0x020ed1bc` | Tâche de la file de transferts VRAM : copie les tuiles des sprites de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadOBJ. | sûr, bibliothèque |
| `void DoTransfer2dObjOamSub(void)` | `0x020ed1c8` | Tâche de la file de transferts VRAM : copie les attributs OAM des sprites de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadOAM. | sûr, bibliothèque |
| `void DoTransfer2dBGExtPlttSub(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020ed1d4` | Tâche de la file de transferts VRAM : copie une palette étendue de fond de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadBGExtPltt entre ouverture et fermeture de la banque. | sûr, bibliothèque |
| `void DoTransfer2dObjExtPlttSub(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020ed204` | Tâche de la file de transferts VRAM : copie une palette étendue de sprites de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadOBJExtPltt entre ouverture et fermeture de la banque. | sûr, bibliothèque |
| `void DoTransfer2dBGPlttSub(void)` | `0x020ed234` | Tâche de la file de transferts VRAM : copie la palette des fonds de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadBGPltt. | sûr, bibliothèque |
| `void DoTransfer2dObjPlttSub(void)` | `0x020ed240` | Tâche de la file de transferts VRAM : copie la palette des sprites de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadOBJPltt. | sûr, bibliothèque |
| `void DoTransfer2dBG3BmpSub(void)` | `0x020ed24c` | Tâche de la file de transferts VRAM : copie l'image bitmap du fond 3 de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadBG3Bmp. | sûr, bibliothèque |
| `void DoTransfer2dBG2BmpSub(void)` | `0x020ed258` | Tâche de la file de transferts VRAM : copie l'image bitmap du fond 2 de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadBG2Bmp. | sûr, bibliothèque |
| `void DoTransfer2dBG3ScrSub(void)` | `0x020ed264` | Tâche de la file de transferts VRAM : copie la carte de tuiles du fond 3 de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadBG3Scr. | sûr, bibliothèque |
| `void DoTransfer2dBG2ScrSub(void)` | `0x020ed270` | Tâche de la file de transferts VRAM : copie la carte de tuiles du fond 2 de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadBG2Scr. | sûr, bibliothèque |
| `void DoTransfer2dBG1ScrSub(void)` | `0x020ed27c` | Tâche de la file de transferts VRAM : copie la carte de tuiles du fond 1 de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadBG1Scr. | sûr, bibliothèque |
| `void DoTransfer2dBG0ScrSub(void)` | `0x020ed288` | Tâche de la file de transferts VRAM : copie la carte de tuiles du fond 0 de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadBG0Scr. | sûr, bibliothèque |
| `void DoTransfer2dBG3CharSub(void)` | `0x020ed294` | Tâche de la file de transferts VRAM : copie les tuiles du fond 3 de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadBG3Char. | sûr, bibliothèque |
| `void DoTransfer2dBG2CharSub(void)` | `0x020ed2a0` | Tâche de la file de transferts VRAM : copie les tuiles du fond 2 de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadBG2Char. | sûr, bibliothèque |
| `void DoTransfer2dBG1CharSub(void)` | `0x020ed2ac` | Tâche de la file de transferts VRAM : copie les tuiles du fond 1 de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadBG1Char. | sûr, bibliothèque |
| `void DoTransfer2dBG0CharSub(void)` | `0x020ed2b8` | Tâche de la file de transferts VRAM : copie les tuiles du fond 0 de l'écran secondaire (source, décalage et taille reçus en arguments) par GXS_LoadBG0Char. | sûr, bibliothèque |
| `void DoTransfer2dObjCharMain(void)` | `0x020ed2c4` | Tâche de la file de transferts VRAM : copie les tuiles des sprites de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadOBJ. | sûr, bibliothèque |
| `void DoTransfer2dObjOamMain(void)` | `0x020ed2d0` | Tâche de la file de transferts VRAM : copie les attributs OAM des sprites de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadOAM. | sûr, bibliothèque |
| `void DoTransfer2dBGPlttMain(void)` | `0x020ed33c` | Tâche de la file de transferts VRAM : copie la palette des fonds de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadBGPltt. | sûr, bibliothèque |
| `void DoTransfer2dObjPlttMain(void)` | `0x020ed348` | Tâche de la file de transferts VRAM : copie la palette des sprites de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadOBJPltt. | sûr, bibliothèque |
| `void DoTransfer2dBG3BmpMain(void)` | `0x020ed354` | Tâche de la file de transferts VRAM : copie l'image bitmap du fond 3 de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadBG3Bmp. | sûr, bibliothèque |
| `void DoTransfer2dBG2BmpMain(void)` | `0x020ed360` | Tâche de la file de transferts VRAM : copie l'image bitmap du fond 2 de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadBG2Bmp. | sûr, bibliothèque |
| `void DoTransfer2dBG3ScrMain(void)` | `0x020ed36c` | Tâche de la file de transferts VRAM : copie la carte de tuiles du fond 3 de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadBG3Scr. | sûr, bibliothèque |
| `void DoTransfer2dBG2ScrMain(void)` | `0x020ed378` | Tâche de la file de transferts VRAM : copie la carte de tuiles du fond 2 de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadBG2Scr. | sûr, bibliothèque |
| `void DoTransfer2dBG1ScrMain(void)` | `0x020ed384` | Tâche de la file de transferts VRAM : copie la carte de tuiles du fond 1 de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadBG1Scr. | sûr, bibliothèque |
| `void DoTransfer2dBG0ScrMain(void)` | `0x020ed390` | Tâche de la file de transferts VRAM : copie la carte de tuiles du fond 0 de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadBG0Scr. | sûr, bibliothèque |
| `void DoTransfer2dBG3CharMain(void)` | `0x020ed39c` | Tâche de la file de transferts VRAM : copie les tuiles du fond 3 de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadBG3Char. | sûr, bibliothèque |
| `void DoTransfer2dBG2CharMain(void)` | `0x020ed3a8` | Tâche de la file de transferts VRAM : copie les tuiles du fond 2 de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadBG2Char. | sûr, bibliothèque |
| `void DoTransfer2dBG1CharMain(void)` | `0x020ed3b4` | Tâche de la file de transferts VRAM : copie les tuiles du fond 1 de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadBG1Char. | sûr, bibliothèque |
| `void DoTransfer2dBG0CharMain(void)` | `0x020ed3c0` | Tâche de la file de transferts VRAM : copie les tuiles du fond 0 de l'écran principal (source, décalage et taille reçus en arguments) par GX_LoadBG0Char. | sûr, bibliothèque |
| `void DoTransfer3dClearImageDepth(M2C_UNK arg0, s32 arg1, M2C_UNK arg2)` | `0x020ed3cc` | Tâche de la file de transferts VRAM : ouvre la banque, copie la profondeur de l'image de fond 3D par GX_LoadClearImageDepth, puis rend la banque à l'affichage. | sûr, bibliothèque |
| `void DoTransfer3dClearImageColor(M2C_UNK arg0, s32 arg1, M2C_UNK arg2)` | `0x020ed3fc` | Tâche de la file de transferts VRAM : ouvre la banque, copie les couleurs de l'image de fond 3D par GX_LoadClearImageColor, puis rend la banque à l'affichage. | sûr, bibliothèque |
| `void DoTransfer3dTexPltt(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020ed42c` | Tâche de la file de transferts VRAM : ouvre la banque, copie une palette de texture 3D par GX_LoadTexPltt, puis rend la banque à l'affichage. | sûr, bibliothèque |
| `void DoTransfer3dTex(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020ed45c` | Tâche de la file de transferts VRAM : ouvre la banque, copie une texture 3D par GX_LoadTex, puis rend la banque à l'affichage. | sûr, bibliothèque |
| `s32 IsVramTransferTaskQueueEmpty_(void *arg0)` | `0x020ed48c` | Fonction de bibliothèque du SDK Nintendo. | probable, bibliothèque |
| `s32 IsVramTransferTaskQueueFull_(Func020ED4A0Obj *arg0)` | `0x020ed4a0` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `BOOL NNSi_GfdFreeLnkVram(UnkLnkVramMan *pMgr, UnkLnkVramBlock **ppBlockPool, u32 baseAddr, u32 szByte)` | `0x020ed4e4` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `BOOL NNSi_GfdAllocLnkVramAligned(UnkLnkVramMan *pMgr, UnkLnkVramBlock **ppBlockPool, u32 *pRetAddr, u32 szByte, u32 alignment)` | `0x020ed640` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `BOOL NNSi_GfdAllocLnkVram(UnkLnkVramMan *pMgr, UnkLnkVramBlock **ppBlockPool, u32 *pRetAddr, u32 szByte)` | `0x020ed784` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `s32 NNSi_GfdAddNewFreeBlock(void **arg0, void **arg1, s32 arg2, s32 arg3)` | `0x020ed7a4` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `UnkLnkVramBlock *NNSi_GfdInitLnkVramBlockPool(UnkLnkVramBlock *pArray, u32 num)` | `0x020ed818` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `void NNSi_GfdInitLnkVramMan(s32 *arg0)` | `0x020ed868` | Vide un gestionnaire de VRAM à liste chaînée : met à zéro la tête de la liste des blocs libres pointée par `arg0`. | sûr, bibliothèque |
| `void NNS_GfdResetLnkTexVramState(void)` | `0x020ed874` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | probable, bibliothèque |
| `int NNS_GfdFreeLnkTexVram(u32 texKey)` | `0x020eda6c` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `u32 NNS_GfdAllocLnkTexVram(u32 szByte, BOOL is4x4comp, u32 opt)` | `0x020edafc` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `void NNS_GfdInitLnkTexVramManager(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x020edbb0` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `void NNS_GfdResetLnkPlttVramState(void)` | `0x020edc1c` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | probable, bibliothèque |
| `int NNS_GfdFreeLnkPlttVram(u32 plttKey)` | `0x020edc70` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `NNSGfdPlttKey NNS_GfdAllocLnkPlttVram(u32 szByte, BOOL b4Pltt, u32 opt)` | `0x020edcc8` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `void NNS_GfdInitLnkPlttVramManager(s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020eddac` | Fonction de bibliothèque : mémoire vidéo (NitroSystem). | sûr, bibliothèque |
| `void NNS_G3dPlttSetPlttKey(void *arg0, s32 arg1)` | `0x020ee3e8` | Enregistre dans la ressource de texture `arg0` (champ +0x2C) la clé VRAM `arg1` où sa palette sera chargée. | sûr, bibliothèque |
| `s32 NNS_G3dPlttGetRequiredSize(void *arg0)` | `0x020ee3f0` | Renvoie la taille en octets de la palette d'une ressource de texture : champ +0x30 multiplié par 8. | sûr, bibliothèque |
| `void NNS_G3dTexSetTexKey(Func020EE510Obj *arg0, s32 arg1, s32 arg2)` | `0x020ee510` | Enregistre dans la ressource de texture les clés VRAM non nulles : `arg1` pour les textures normales (+0x08), `arg2` pour les textures 4x4 (+0x18). | sûr, bibliothèque |
| `s32 NNS_G3dTex4x4GetRequiredSize(void *arg0)` | `0x020ee524` | Renvoie la taille en octets des textures compressées 4x4 d'une ressource : champ +0x1C multiplié par 8. | sûr, bibliothèque |
| `s32 NNS_G3dTexGetRequiredSize(void *arg0)` | `0x020ee530` | Renvoie la taille en octets des textures normales d'une ressource : champ +0x0C multiplié par 8. | sûr, bibliothèque |
| `void NNS_G3dRenderObjResetCallBack(void *arg0)` | `0x020ee53c` | Retire la fonction de rappel d'un objet de rendu 3D : met à zéro le pointeur +0x20, la commande +0x24 et le moment +0x25. | sûr, bibliothèque |
| `void NNS_G3dRenderObjSetCallBack(void *arg0, s32 arg1, s32 arg2, s8 arg3, s32 arg4)` | `0x020ee550` | Installe une fonction de rappel sur un objet de rendu 3D : pointeur +0x20, commande SBC visée +0x24, moment d'appel +0x25. | sûr, bibliothèque |
| `void NNS_G3dRenderObjInit(Mode *mode, void *resource)` | `0x020ee810` | Prépare un objet de rendu 3D de 0x54 octets pour le modèle `resource` : tout à zéro, puis les trois fonctions de mélange d'animation par défaut. | sûr, bibliothèque |
| `void NNS_G3dGlbSetBaseScale(Blk *arg0)` | `0x020eeb70` | Copie l'échelle de base de la scène 3D (x, y, z en fx32) dans data_027e1ef8 et marque les matrices calculées comme périmées. | sûr, bibliothèque |
| `void NNS_G3dGlbSetBaseTrans(Blk *arg0)` | `0x020eeb98` | Copie la translation de base de la scène 3D (x, y, z en fx32) dans data_027e1eec et marque les matrices calculées comme périmées. | sûr, bibliothèque |
| `s32 NNSi_G3dAnmBlendJnt(s32 *param_1, u8 *param_2, s32 param_3)` | `0x020eede0` | Mélange les animations d'articulation `param_2` pour l'os `param_3` selon leurs poids et écrit échelle, rotation et translation dans `param_1` ; renvoie 0 sans animation. | sûr, bibliothèque |
| `void NNSi_G3dFuncSbc_NODEMIX(u32 *P)` | `0x020ef94c` | Commande SBC NODEMIX : calcule une matrice d'os pondérée à partir de plusieurs os (peau souple) puis la range dans la pile de matrices. | sûr, bibliothèque |
| `void NNS_G3dDraw(u32 *param_1)` | `0x020f0690` | Dessine l'objet de rendu 3D `param_1` : met à jour ses listes d'animations si le drapeau 0x10 est posé, puis exécute les commandes du modèle. | sûr, bibliothèque |
| `void *NNS_G3dGetMdlSet(const UnkBinFileHeader *file)` | `0x020f0edc` | Renvoie le premier bloc d'un fichier de modèle NSBMD chargé en mémoire (l'ensemble de modèles), à partir de la taille d'en-tête et du décalage. | sûr, bibliothèque |
| `void NNSi_G3dAnmObjInitNsBca(AnimBlock *block, BcaBlock *bca, AnimCreateInfo *info)` | `0x020f2900` | Attache une animation d'articulations NSBCA à un objet d'animation : remplit la table qui relie chaque os du modèle à sa piste. | sûr, bibliothèque |
| `void NNSi_G3dAnmObjInitNsBma(u8 *param_1, u8 *param_2, u8 *param_3)` | `0x020f2a6c` | Attache une animation de couleurs de matériau NSBMA à un objet d'animation : relie par leur nom les matériaux du modèle à leurs pistes. | sûr, bibliothèque |
| `void NNSi_G3dAnmObjInitNsBta(u8 *param_1, u8 *param_2, u8 *param_3)` | `0x020f2e1c` | Attache une animation de coordonnées de texture NSBTA à un objet d'animation : relie par leur nom les matériaux du modèle à leurs pistes. | sûr, bibliothèque |
| `void NNSi_G3dAnmObjInitNsBtp(int param_1, P2 *param_2, int param_3)` | `0x020f33ac` | Attache une animation de changement de texture NSBTP à un objet d'animation : relie par leur nom les matériaux du modèle à leurs pistes. | sûr, bibliothèque |
| `void NNSi_G3dSendTexSRTMaya(const UnkMatAnmResult *anm)` | `0x020f35bc` | Calcule la matrice de texture au format Maya à partir de `anm`, avec la table gTexMtxMayaFuncs (0x02138cc4) selon les drapeaux 0 à 7, puis l'envoie au moteur 3D. | sûr, bibliothèque |
| `void NNSi_G3dSendTexSRT3dsMax(const UnkMatAnmResult *anm)` | `0x020f4344` | Calcule la matrice de texture au format 3ds Max à partir de `anm`, avec la table gTexMtx3dsMaxFuncs (0x02138ce4) selon les drapeaux 0 à 7, puis l'envoie au moteur 3D. | sûr, bibliothèque |
| `void texmtxCalc_3dsMax_flagTRS_(void *arg0)` | `0x020f4490` | Calcul de matrice de texture au format 3ds Max, cas « décalage, rotation et échelle sont neutres » de la table gTexMtx3dsMaxFuncs (0x02138ce4) : matrice identité. | sûr, bibliothèque |
| `void texmtxCalc_3dsMax_flagTR_(void *arg0, void *arg1)` | `0x020f44b4` | Calcul de matrice de texture au format 3ds Max, cas « décalage et rotation neutres » de la table gTexMtx3dsMaxFuncs (0x02138ce4) : applique seulement l'échelle. | sûr, bibliothèque |
| `void texmtxCalc_3dsMax_flagTS_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f4504` | Calcul de matrice de texture au format 3ds Max, cas « décalage et échelle neutres » de la table gTexMtx3dsMaxFuncs (0x02138ce4) : applique seulement la rotation. | sûr, bibliothèque |
| `void texmtxCalc_3dsMax_flagT_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f45e8` | Calcul de matrice de texture au format 3ds Max, cas « décalage neutre » de la table gTexMtx3dsMaxFuncs (0x02138ce4) : applique la rotation et l'échelle. | sûr, bibliothèque |
| `void texmtxCalc_3dsMax_flagRS_(void *arg0, void *arg1)` | `0x020f46ec` | Calcul de matrice de texture au format 3ds Max, cas « rotation et échelle neutres » de la table gTexMtx3dsMaxFuncs (0x02138ce4) : applique seulement le décalage. | sûr, bibliothèque |
| `void texmtxCalc_3dsMax_flagR_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f4734` | Calcul de matrice de texture au format 3ds Max, cas « rotation neutre » de la table gTexMtx3dsMaxFuncs (0x02138ce4) : applique le décalage et l'échelle. | sûr, bibliothèque |
| `void texmtxCalc_3dsMax_flagS_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f47bc` | Calcul de matrice de texture au format 3ds Max, cas « échelle neutre » de la table gTexMtx3dsMaxFuncs (0x02138ce4) : applique le décalage et la rotation. | sûr, bibliothèque |
| `void texmtxCalc_3dsMax_flag_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f48b4` | Calcul de matrice de texture au format 3ds Max, cas « aucun élément neutre » de la table gTexMtx3dsMaxFuncs (0x02138ce4) : applique décalage, rotation et échelle. | sûr, bibliothèque |
| `void texmtxCalc_Xsi_flagTRS_(void *arg0)` | `0x020f4b5c` | Calcul de matrice de texture au format Softimage XSI, cas « décalage, rotation et échelle sont neutres » de la table gTexMtxXsiFuncs (0x02138d04) : matrice identité. | sûr, bibliothèque |
| `void texmtxCalc_Xsi_flagTR_(void *arg0, void *arg1)` | `0x020f4b80` | Calcul de matrice de texture au format Softimage XSI, cas « décalage et rotation neutres » de la table gTexMtxXsiFuncs (0x02138d04) : applique seulement l'échelle. | sûr, bibliothèque |
| `void texmtxCalc_Xsi_flagTS_(void *arg0, void *arg1)` | `0x020f4bc0` | Calcul de matrice de texture au format Softimage XSI, cas « décalage et échelle neutres » de la table gTexMtxXsiFuncs (0x02138d04) : applique seulement la rotation. | sûr, bibliothèque |
| `void texmtxCalc_Xsi_flagT_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f4c70` | Calcul de matrice de texture au format Softimage XSI, cas « décalage neutre » de la table gTexMtxXsiFuncs (0x02138d04) : applique la rotation et l'échelle. | sûr, bibliothèque |
| `void texmtxCalc_Xsi_flagRS_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f4d48` | Calcul de matrice de texture au format Softimage XSI, cas « rotation et échelle neutres » de la table gTexMtxXsiFuncs (0x02138d04) : applique seulement le décalage. | sûr, bibliothèque |
| `void texmtxCalc_Xsi_flagR_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f4da8` | Calcul de matrice de texture au format Softimage XSI, cas « rotation neutre » de la table gTexMtxXsiFuncs (0x02138d04) : applique le décalage et l'échelle. | sûr, bibliothèque |
| `void texmtxCalc_Xsi_flagS_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f4e30` | Calcul de matrice de texture au format Softimage XSI, cas « échelle neutre » de la table gTexMtxXsiFuncs (0x02138d04) : applique le décalage et la rotation. | sûr, bibliothèque |
| `void texmtxCalc_Xsi_flag_(UnkMtxFx44 *m, const UnkMatAnmResult *anm)` | `0x020f4f1c` | Calcul de matrice de texture au format Softimage XSI, cas « aucun élément neutre » de la table gTexMtxXsiFuncs (0x02138d04) : applique décalage, rotation et échelle. | sûr, bibliothèque |
| `fx32 FX_ModS32(fx32 num, fx32 mod)` | `0x020f5cc0` | Renvoie le reste de la division entière signée de `num` par `mod`, calculé par le diviseur matériel (registres 0x04000280 à 0x040002A8). | sûr, bibliothèque |
| `fx32 FX_DivS32(fx32 num, fx32 mod)` | `0x020f5d18` | Renvoie le quotient de la division entière signée de `num` par `mod`, calculé par le diviseur matériel (résultat lu en 0x040002A0). | sûr, bibliothèque |
| `void FX_Init(void)` | `0x020f63f4` | Initialisation de la bibliothèque de virgule fixe : vide dans cette version, car la table des sinus est déjà constante. | sûr, bibliothèque |
| `u32 GX_SetDefaultDMA(u32 dmaNo)` | `0x020f63f8` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `int GXx_GetMasterBrightness_(vu16 *reg)` | `0x020f6444` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GXx_SetMasterBrightness_(s16 *arg0, s32 arg1)` | `0x020f6484` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GXS_SetGraphicsMode(s32 arg0)` | `0x020f64b0` | Choisit le mode des fonds (0 à 5) de l'écran secondaire : remplace les 3 bits bas de DISPCNT en 0x04001000 par `arg0`. | sûr, bibliothèque |
| `void GX_SetGraphicsMode(u32 dispMode, u32 bgMode, u32 bg0_2d3d)` | `0x020f64cc` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_DispOn(void)` | `0x020f6540` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_DispOff(void)` | `0x020f658c` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `s32 GX_VBlankIntr(BOOL enable)` | `0x020f65d4` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `s32 GX_HBlankIntr(BOOL enable)` | `0x020f6604` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_Init(void)` | `0x020f6634` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_InitGXState(void)` | `0x020f67cc` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_DisableBankForLCDC(void)` | `0x020f684c` | Coupe les banques VRAM données à l'accès direct du processeur (LCDC) et renvoie probablement leur ancien masque, lu dans gGxVramState (0x02145f28). | sûr, bibliothèque |
| `void GX_ResetBankForSubOBJExtPltt(void)` | `0x020f6944` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_ResetBankForSubBGExtPltt(void)` | `0x020f696c` | Retire la banque VRAM des palettes étendues de fond de l'écran secondaire : efface le bit 0x40000000 de 0x04001000 et la rend au processeur. | sûr, bibliothèque |
| `void GX_ResetBankForClearImage(void)` | `0x020f6994` | Fonction de bibliothèque : écrans. | probable, bibliothèque |
| `void GX_ResetBankForTexPltt(void)` | `0x020f69a8` | Fonction de bibliothèque : écrans. | probable, bibliothèque |
| `void GX_ResetBankForTex(void)` | `0x020f69bc` | Fonction de bibliothèque : écrans. | probable, bibliothèque |
| `void GX_ResetBankForOBJExtPltt(void)` | `0x020f69d0` | Fonction de bibliothèque : écrans. | probable, bibliothèque |
| `void GX_ResetBankForBGExtPltt(void)` | `0x020f69f4` | Fonction de bibliothèque : écrans. | probable, bibliothèque |
| `void GX_SetBankForSubOBJExtPltt(s32 subObjExtPltt)` | `0x020f6a50` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_SetBankForSubBGExtPltt(s32 subBgExtPltt)` | `0x020f6adc` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_SetBankForSubOBJ(s32 subObj)` | `0x020f6b68` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_SetBankForSubBG(s32 subBg)` | `0x020f6be4` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_SetBankForLCDC(s32 arg0)` | `0x020f6c90` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_SetBankForClearImage(s32 clearImage)` | `0x020f6cb0` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_SetBankForTexPltt(s32 texPltt)` | `0x020f6df0` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_SetBankForTex(s32 tex)` | `0x020f6ee4` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_SetBankForOBJExtPltt(s32 objExtPltt)` | `0x020f70e8` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_SetBankForBGExtPltt(s32 bgExtPltt)` | `0x020f71a0` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_SetBankForOBJ(s32 obj)` | `0x020f72b4` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_SetBankForBG(s32 bg)` | `0x020f7420` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_VRAMCNT_SetLCDC_(u32 lcdc)` | `0x020f76d8` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `s32 G2S_GetBG1CharPtr(void)` | `0x020f78e0` | Renvoie l'adresse VRAM des tuiles du fond 1 de l'écran secondaire, calculée depuis le registre 0x0400100a (pas de 0x4000 octets). | sûr, bibliothèque |
| `void *G2_GetBG1CharPtr(void)` | `0x020f7900` | Renvoie l'adresse VRAM des tuiles du fond 1 de l'écran principal, calculée depuis le registre 0x0400000a (pas de 0x4000 octets). | sûr, bibliothèque |
| `s32 G2S_GetBG0CharPtr(void)` | `0x020f7934` | Renvoie l'adresse VRAM des tuiles du fond 0 de l'écran secondaire, calculée depuis le registre 0x04001008 (pas de 0x4000 octets). | sûr, bibliothèque |
| `void *G2_GetBG0CharPtr(void)` | `0x020f7954` | Renvoie l'adresse VRAM des tuiles du fond 0 de l'écran principal, calculée depuis le registre 0x04000008 (pas de 0x4000 octets). | sûr, bibliothèque |
| `s32 G2S_GetBG1ScrPtr(void)` | `0x020f7ba0` | Renvoie l'adresse VRAM de la carte de tuiles du fond 1 de l'écran secondaire, calculée depuis le registre 0x0400100a (pas de 0x800 octets). | sûr, bibliothèque |
| `void *G2_GetBG1ScrPtr(void)` | `0x020f7bc0` | Renvoie l'adresse VRAM de la carte de tuiles du fond 1 de l'écran principal, calculée depuis le registre 0x0400000a (pas de 0x800 octets). | sûr, bibliothèque |
| `s32 G2S_GetBG0ScrPtr(void)` | `0x020f7bf4` | Renvoie l'adresse VRAM de la carte de tuiles du fond 0 de l'écran secondaire, calculée depuis le registre 0x04001008 (pas de 0x800 octets). | sûr, bibliothèque |
| `void *G2_GetBG0ScrPtr(void)` | `0x020f7c14` | Renvoie l'adresse VRAM de la carte de tuiles du fond 0 de l'écran principal, calculée depuis le registre 0x04000008 (pas de 0x800 octets). | sûr, bibliothèque |
| `void G3_MultMtx33(s32 arg0)` | `0x020f7c88` | Envoie au moteur 3D une matrice 3x3 `arg0` à multiplier avec la matrice courante : commande 0x1A suivie de 36 octets. | sûr, bibliothèque |
| `void GXi_NopClearFifo128_(register volatile void *fifo)` | `0x020f7cdc` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void G3X_SetFogTable(M2C_UNK arg0)` | `0x020f7ed8` | Copie les 32 octets de la table de densité du brouillard 3D de `arg0` vers le registre 0x04000360. | sûr, bibliothèque |
| `void GXS_EndLoadOBJExtPltt(void)` | `0x020f83d4` | Fonction de bibliothèque : écran secondaire. | sûr, bibliothèque |
| `void GXS_LoadOBJExtPltt(M2C_UNK arg0, s32 arg1, s32 arg2)` | `0x020f8420` | Copie une palette étendue de sprites de l'écran secondaire vers la VRAM (banque I, adresse 0x068A0000), par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GXS_BeginLoadOBJExtPltt(void)` | `0x020f8494` | Fonction de bibliothèque : écran secondaire. | sûr, bibliothèque |
| `void GXS_EndLoadBGExtPltt(void)` | `0x020f84b8` | Termine le chargement des palettes étendues de fond de l'écran secondaire : attend le DMA puis rend la banque VRAM à l'affichage. | sûr, bibliothèque |
| `void GXS_LoadBGExtPltt(M2C_UNK arg0, s32 arg1, s32 arg2)` | `0x020f8504` | Copie une palette étendue de fond de l'écran secondaire vers la VRAM (banque H, adresse 0x06898000), par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GXS_BeginLoadBGExtPltt(void)` | `0x020f8578` | Prépare le chargement des palettes étendues de fond de l'écran secondaire : reprend la banque VRAM à l'affichage et mémorise son numéro. | sûr, bibliothèque |
| `void GX_EndLoadOBJExtPltt(void)` | `0x020f859c` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_LoadOBJExtPltt(void *src, u32 offset, u32 size)` | `0x020f85f4` | Fonction de bibliothèque : écrans. | probable, bibliothèque |
| `void GX_BeginLoadOBJExtPltt(void)` | `0x020f8668` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_EndLoadBGExtPltt(void)` | `0x020f86d8` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_LoadBGExtPltt(void *src, u32 offset, u32 size)` | `0x020f873c` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_BeginLoadBGExtPltt()` | `0x020f87bc` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GXS_LoadBG3Char(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f88c0` | Copie les tuiles du fond 3 de l'écran secondaire vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GX_LoadBG3Char(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8928` | Copie les tuiles du fond 3 de l'écran principal vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GXS_LoadBG2Char(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8990` | Copie les tuiles du fond 2 de l'écran secondaire vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GX_LoadBG2Char(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f89f8` | Copie les tuiles du fond 2 de l'écran principal vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GXS_LoadBG1Char(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8a60` | Copie les tuiles du fond 1 de l'écran secondaire vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GX_LoadBG1Char(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8ac8` | Copie les tuiles du fond 1 de l'écran principal vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GXS_LoadBG0Char(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8b30` | Copie les tuiles du fond 0 de l'écran secondaire vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GX_LoadBG0Char(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8b98` | Copie les tuiles du fond 0 de l'écran principal vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GXS_LoadBG3Scr(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8c00` | Copie la carte de tuiles du fond 3 de l'écran secondaire vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GX_LoadBG3Scr(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8c68` | Copie la carte de tuiles du fond 3 de l'écran principal vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GXS_LoadBG2Scr(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8cd0` | Copie la carte de tuiles du fond 2 de l'écran secondaire vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GX_LoadBG2Scr(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8d38` | Copie la carte de tuiles du fond 2 de l'écran principal vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GXS_LoadBG1Scr(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8da0` | Copie la carte de tuiles du fond 1 de l'écran secondaire vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GX_LoadBG1Scr(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8e08` | Copie la carte de tuiles du fond 1 de l'écran principal vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GXS_LoadBG0Scr(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8e70` | Copie la carte de tuiles du fond 0 de l'écran secondaire vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GX_LoadBG0Scr(M2C_UNK arg0, s32 arg1, u32 arg2)` | `0x020f8ed8` | Copie la carte de tuiles du fond 0 de l'écran principal vers la VRAM : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GXS_LoadOBJ(void)` | `0x020f8f40` | Fonction de bibliothèque : écran secondaire. | sûr, bibliothèque |
| `void GX_LoadOBJ(void)` | `0x020f8fa0` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GXS_LoadOAM(s32 arg0, s32 arg1, s32 arg2)` | `0x020f9000` | Fonction de bibliothèque : écran secondaire. | sûr, bibliothèque |
| `void GX_LoadOAM(s32 arg0, s32 arg1, s32 arg2)` | `0x020f9068` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GXS_LoadOBJPltt(s32 arg0, s32 arg1, s32 arg2)` | `0x020f90c4` | Copie une palette de sprites de l'écran secondaire en 0x05000600 : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GX_LoadOBJPltt(s32 arg0, s32 arg1, s32 arg2)` | `0x020f912c` | Copie une palette de sprites de l'écran principal en 0x05000200 : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GXS_LoadBGPltt(s32 arg0, s32 arg1, s32 arg2)` | `0x020f9194` | Copie une palette de fonds de l'écran secondaire en 0x05000400 : `arg0` source, `arg1` décalage, `arg2` taille, par DMA si un canal est choisi. | sûr, bibliothèque |
| `void GX_LoadBGPltt(s32 arg0, s32 arg1, s32 arg2)` | `0x020f91fc` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_EndLoadClearImage(void)` | `0x020f9258` | Termine le chargement de l'image de fond 3D (clear image) : attend le DMA, rend la banque VRAM gGxClearImageBank (0x02145f60) à l'affichage et oublie l'adresse. | sûr, bibliothèque |
| `void GX_LoadClearImageDepth(void *src, u32 size)` | `0x020f92b0` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_LoadClearImageColor(u32 arg0, u32 arg1)` | `0x020f9324` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_BeginLoadClearImage()` | `0x020f9394` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_EndLoadTexPltt(void)` | `0x020f945c` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_LoadTexPltt(void *src, u32 offset, u32 size)` | `0x020f94b4` | Fonction de bibliothèque : écrans. | probable, bibliothèque |
| `void GX_BeginLoadTexPltt(void)` | `0x020f9528` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_EndLoadTex(void)` | `0x020f9570` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_LoadTex(void *src, u32 offset, u32 size)` | `0x020f95e0` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_BeginLoadTex()` | `0x020f9744` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_SendFifo48B(register const void *src, register volatile void *fifo)` | `0x020f97c4` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void GX_SendFifo128B(register const void *pSrc, register void *pDest)` | `0x020f97e8` | Fonction de bibliothèque : écrans. | sûr, bibliothèque |
| `void OSi_IrqTimer3(void)` | `0x020f9814` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_IrqTimer2(void)` | `0x020f9824` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_IrqTimer1(void)` | `0x020f9834` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_IrqTimer0(void)` | `0x020f9844` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_IrqDma3(void)` | `0x020f9854` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_IrqDma2(void)` | `0x020f9864` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_IrqDma1(void)` | `0x020f9874` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_IrqDma0(void)` | `0x020f9884` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_IrqCallback(int index)` | `0x020f9894` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_IrqDummy(void)` | `0x020f9930` | Gestionnaire d'interruption vide, mis par défaut dans la table pour les interruptions qui n'ont pas de fonction. | sûr, bibliothèque |
| `u32 OS_ResetRequestIrqMask(u32 mask)` | `0x020f9934` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `u32 OS_DisableIrqMask(u32 mask)` | `0x020f9968` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `u32 OS_EnableIrqMask(u32 arg0)` | `0x020f99b0` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `s32 OS_SetIrqMask(s32 arg0)` | `0x020f99e8` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_EnterTimerCallback(int timer, DMACompletionCallback callback, int userdata)` | `0x020f9a1c` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_EnterDmaCallback(u32 dmaNo, void (*func)(void *), void *arg)` | `0x020f9a68` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `InterruptHandlerProc OS_GetIrqFunction(unsigned int mask)` | `0x020f9ab4` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_SetIrqFunction(u32 mask, UnkIrqFunction func)` | `0x020f9b40` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_InitIrqTable(void)` | `0x020f9bd0` | Remet à zéro la file des fils d'exécution en attente d'une interruption (gOsIrqThreadQueue (0x027e2070)) ; appelée par OS_Init. | sûr, bibliothèque |
| `void OS_UnLockCartridge_Alias(void)` | `0x020f9be4` | Ancien nom conservé par le SDK (OS_UnLockCartridge) : saute simplement à OS_UnlockCartridge, qui libère le bus cartouche. | sûr, bibliothèque |
| `s32 OS_GetLockID(void)` | `0x020f9bf0` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_ReleaseLockID(int nLockId)` | `0x020f9c48` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_WaitByLoop(void)` | `0x020f9c78` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `u16 OS_ReadOwnerOfLockWord(void *arg0)` | `0x020f9c88` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OSi_FreeCardBus(void)` | `0x020f9c90` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OSi_AllocateCardBus(void)` | `0x020f9ca8` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OS_UnlockCard(M2C_UNK arg0)` | `0x020f9cc0` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_LockCard(M2C_UNK arg0)` | `0x020f9cdc` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_FreeCartridgeBus(void)` | `0x020f9cf8` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OSi_AllocateCartridgeBus(void)` | `0x020f9d10` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OS_TryLockCartridge(M2C_UNK arg0)` | `0x020f9d28` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_UnlockCartridge(M2C_UNK arg0)` | `0x020f9d48` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `s32 OSi_DoTryLockByWord(s16 arg0, Func020f9d68LockWord *arg1, M2C_UNK (*arg2)(), s32 arg3)` | `0x020f9d68` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_UnlockByWord(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020f9de8` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `s32 OSi_DoUnlockByWord(s32 arg0, void *arg1, M2C_UNK (*arg2)(), s32 arg3)` | `0x020f9df8` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_LockByWord(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020f9e88` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_DoLockByWord(s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020f9e98` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_InitLock(void)` | `0x020f9ef0` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_IdleThreadProc(void *arg)` | `0x020f9fe0` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `ThreadSwapHook OS_SetSwitchThreadCallback(ThreadSwapHook callback)` | `0x020f9ff4` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_SleepAlarmCallback(void)` | `0x020fa028` | Rappel de l'alarme posée par OS_Sleep : réveille directement le fil d'exécution endormi reçu en argument. | sûr, bibliothèque |
| `void OS_Sleep(s32 arg0)` | `0x020fa034` | Endort le fil d'exécution courant pendant `arg0` millisecondes, avec une alarme temporaire qui le réveille. | sûr, bibliothèque |
| `s32 OS_GetThreadPriority(void *arg0)` | `0x020fa0a4` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `BOOL OS_SetThreadPriority(OSThread *thread, u32 priority)` | `0x020fa0ac` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_RescheduleThread(void)` | `0x020fa160` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `OSThread *OS_SelectThread(void)` | `0x020fa240` | Cherche dans la liste triée par priorité le premier fil d'exécution prêt à tourner ; renvoie son pointeur ou NULL. | sûr, bibliothèque |
| `void OS_WakeupThreadDirect(Func020fa26cObj *arg0)` | `0x020fa26c` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_WakeupThread(OSThreadQueue *queue)` | `0x020fa2a0` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_SleepThread(u16 *arg0)` | `0x020fa314` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_ExitThread(void)` | `0x020fa37c` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_CreateThread(OSThread *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize, u32 priority)` | `0x020fa3d8` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_InitThread(void)` | `0x020fa4e0` | Initialise le système de fils d'exécution une seule fois : crée le fil principal (priorité 16), le fil d'attente et la structure gOsThreadInfo (0x02145ff4). | sûr, bibliothèque |
| `void OSi_RemoveThreadFromList(OSThread *thread)` | `0x020fa660` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_InsertThreadToList(OSThread *thread)` | `0x020fa6a8` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `int OSi_GetUnusedThreadId(void)` | `0x020fa710` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_InitContext(OSContext *context, u32 pc, u32 sp)` | `0x020fa740` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OS_SaveContext(void)` | `0x020fa7a4` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_LoadContext(void)` | `0x020fa7f0` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `s32 OSi_IsRunOnDebugger(void)` | `0x020fa834` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `int OSi_GetDeviceType(void)` | `0x020fa868` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `s32 OS_GetConsoleType(void)` | `0x020fa93c` | Détermine le type de console (vraie DS, émulateur ou débogueur), garde le résultat dans gOsConsoleType (0x02138d3c) et le renvoie. | sûr, bibliothèque |
| `s32 OS_IsRunOnEmulator(void)` | `0x020fa9b4` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `s32 OS_JamMessage(void *arg0, s32 arg1, s32 arg2)` | `0x020fa9bc` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `int OS_ReceiveMessage(OsMessageQueue *queue, void **message, int flags)` | `0x020faa70` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `int OS_SendMessage(OsMessageQueue *queue, void *message, int flags)` | `0x020fab1c` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_InitMessageQueue(void *arg0, s32 arg1, s32 arg2)` | `0x020fabc4` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `OSMutex *OSi_DequeueHead(OSThread *thread)` | `0x020fabe4` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_DequeueItem(void *arg0, void *arg1)` | `0x020fac0c` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_EnqueueTail(void *arg0, void *arg1)` | `0x020fac30` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `int OS_TryLockMutex(OsMutex *mutex)` | `0x020fac54` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OSi_UnlockAllMutex(void *arg0)` | `0x020facc8` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_UnlockMutex(OSMutex *mutex)` | `0x020fad18` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_LockMutex(void *arg0)` | `0x020fad88` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_InitMutex(Func020fae14Obj *arg0)` | `0x020fae14` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OS_Init(void)` | `0x020faee0` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_SetArenaLo(s32 arg0, s32 arg1)` | `0x020faf2c` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_SetArenaHi(s32 arg0, s32 arg1)` | `0x020faf40` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `u32 OS_GetInitArenaLo(s32 id)` | `0x020faf54` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void *OS_GetInitArenaHi(s32 id)` | `0x020fb03c` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `s32 OS_GetArenaLo(s32 arg0)` | `0x020fb168` | Renvoie l'adresse basse de l'arène mémoire `arg0`, lue dans la table système en 0x027FFDA0. | sûr, bibliothèque |
| `s32 OS_GetArenaHi(s32 arg0)` | `0x020fb17c` | Renvoie l'adresse haute de l'arène mémoire `arg0`, lue dans la table système en 0x027FFDC4. | sûr, bibliothèque |
| `void OS_InitArenaEx(void)` | `0x020fb190` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_InitArena(void)` | `0x020fb224` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_FreeToHeap(u32 id, s32 heap, void *ptr)` | `0x020fb33c` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void *OS_AllocFromHeap(OSArenaId id, OSHeapHandle heap, u32 size)` | `0x020fb3b0` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_GetDTCMAddress(void)` | `0x020fb5e8` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OS_EnableProtectionUnit(void)` | `0x020fb5fc` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OS_DisableProtectionUnit(void)` | `0x020fb60c` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OS_SetProtectionRegion1(void)` | `0x020fb61c` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OS_SetProtectionRegion2(void)` | `0x020fb624` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OS_GetProtectionRegion2(void)` | `0x020fb62c` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OSi_ExceptionHandler(void)` | `0x020fb634` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_GetAndDisplayContext(void)` | `0x020fb6a8` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_SetExContext(void)` | `0x020fb6bc` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_DisplayExContext(void)` | `0x020fb74c` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_InitException(void)` | `0x020fb7b8` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_SetTimerReserved(s32 arg0)` | `0x020fb848` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `u64 OS_GetTick(void)` | `0x020fb864` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_CountUpTick(void)` | `0x020fb914` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_InitTick(void)` | `0x020fb99c` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_AlarmHandler(void)` | `0x020fba38` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_ArrangeTimer(void)` | `0x020fba48` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_SetAlarm(OSAlarm *alarm, OSTick tick, OSAlarmHandler handler, void *arg)` | `0x020fbb60` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_InsertAlarm(OSAlarm *alarm, OSTick fire)` | `0x020fbbd8` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_CreateAlarm(void *arg0)` | `0x020fbd18` | Prépare une alarme avant son usage : met à zéro la fonction de rappel (+0x00) et l'étiquette (+0x08). | sûr, bibliothèque |
| `void OS_InitAlarm(void)` | `0x020fbd28` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_SetTimer(OSAlarm *alarm)` | `0x020fbd80` | Règle le minuteur 1 pour qu'il se déclenche à l'heure de l'alarme `alarm`, en limitant le délai à ce que le compteur peut tenir. | sûr, bibliothèque |
| `void OS_InitVAlarm(void)` | `0x020fbe1c` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_EnableInterrupts(void)` | `0x020fbe8c` | Fonction de bibliothèque : système et fils. | probable, bibliothèque |
| `void OS_DisableInterrupts(void)` | `0x020fbea0` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_RestoreInterrupts(void)` | `0x020fbeb4` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_DisableInterrupts_IrqAndFiq(void)` | `0x020fbecc` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_RestoreInterrupts_IrqAndFiq(void)` | `0x020fbee0` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_GetProcMode(void)` | `0x020fbef8` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_Halt(void)` | `0x020fbf04` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_SpinWait(register u32 count)` | `0x020fbf10` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_Terminate(void)` | `0x020fbf1c` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_CommonCallback(s32 arg0, s32 arg1)` | `0x020fbf30` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_InitReset(void)` | `0x020fbf74` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `s64 OS_GetOwnerRtcOffset(void)` | `0x020fbfdc` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_GetOwnerInfo(OSOwnerInfo *info)` | `0x020fbff0` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_GetMacAddress(M2C_UNK arg0)` | `0x020fc06c` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_UnlockVram(u32 bank, u16 lockID)` | `0x020fc090` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OSi_InitVramExclusive(void)` | `0x020fc118` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `s32 IsCommandAvailable(void)` | `0x020fd490` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |
| `s32 SNDi_GetFinishedCommandTag(void)` | `0x020fdea4` | Renvoie le numéro de la dernière commande sonore terminée par l'ARM7, lu dans la zone partagée gSndSharedWork (0x02147ec0) après avoir vidé le cache. | sûr, bibliothèque |
| `void PXI_Init(void)` | `0x020fdf0c` | Fonction de bibliothèque : dialogue entre processeurs. | sûr, bibliothèque |
| `void PXIi_HandlerRecvFifoNotEmpty(void)` | `0x020fdf18` | Fonction de bibliothèque : dialogue entre processeurs. | sûr, bibliothèque |
| `s32 PXI_SendWordByFifo(u32 tag, u32 data, BOOL err)` | `0x020fe03c` | Fonction de bibliothèque : dialogue entre processeurs. | sûr, bibliothèque |
| `s32 PXI_IsCallbackReady(s32 arg0, s32 arg1)` | `0x020fe0f0` | Fonction de bibliothèque : dialogue entre processeurs. | sûr, bibliothèque |
| `void PXI_SetFifoRecvCallback(u32 tag, PxiCallback callback)` | `0x020fe118` | Fonction de bibliothèque : dialogue entre processeurs. | sûr, bibliothèque |
| `void PXI_InitFifo(void)` | `0x020fe184` | Fonction de bibliothèque : dialogue entre processeurs. | sûr, bibliothèque |
| `void DGT_Hash2CalcHmac(void *out, void *msg, int msglen, u8 *key, int keylen)` | `0x021006ac` | Fonction de bibliothèque : empreintes SHA-1 et MD5. | sûr, bibliothèque |
| `void DGTi_Hash2PadMessage(SVCSHA1Context *context)` | `0x02100838` | Fonction de bibliothèque : empreintes SHA-1 et MD5. | sûr, bibliothèque |
| `void DGTi_Hash2ProcessMessageBlock(DgtHash2Context *context)` | `0x02100984` | Fonction de bibliothèque : empreintes SHA-1 et MD5. | sûr, bibliothèque |
| `int DGT_Hash2SetSource(SVCSHA1Context *context, const u8 *data, u32 length)` | `0x02100c84` | Fonction de bibliothèque : empreintes SHA-1 et MD5. | sûr, bibliothèque |
| `int DGT_Hash2GetDigest(unsigned int *thiz, unsigned char *out)` | `0x02100d70` | Fonction de bibliothèque : empreintes SHA-1 et MD5. | sûr, bibliothèque |
| `s32 DGT_Hash2Reset(void *arg0)` | `0x02100e2c` | Fonction de bibliothèque : empreintes SHA-1 et MD5. | probable, bibliothèque |
| `s32 MIC_StopAutoSampling(void)` | `0x02101cc0` | Fonction de bibliothèque : micro. | sûr, bibliothèque |
| `s32 MIC_StopAutoSamplingAsync(s32 arg0, s32 arg1)` | `0x02101d04` | Fonction de bibliothèque : micro. | sûr, bibliothèque |
| `s32 MIC_StartAutoSampling(M2C_UNK arg0)` | `0x02101d74` | Lance l'enregistrement continu du micro avec les réglages `arg0`, attend la réponse de l'ARM7 et renvoie le code de résultat. | sûr, bibliothèque |
| `MICResult MIC_StartAutoSamplingAsync(const MICAutoParam *param, MICCallback callback, void *arg)` | `0x02101db8` | Fonction de bibliothèque : micro. | sûr, bibliothèque |
| `void MIC_Init(void)` | `0x02101f28` | Fonction de bibliothèque : micro. | sûr, bibliothèque |
| `void PMi_ExecuteList(void *arg0)` | `0x02101fb4` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `s32 PM_GetLCDPower(void)` | `0x02101fe4` | Fonction de bibliothèque : alimentation. | probable, bibliothèque |
| `BOOL PMi_SetLCDPower(u32 sw, u32 backLight, BOOL skipWait, BOOL isSync)` | `0x02102000` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `void PM_GoSleepMode(u32 trigger, u16 logic, u16 keyPattern)` | `0x021020f0` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `void PMi_SendPxiData(M2C_UNK arg0)` | `0x02102328` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `u32 PM_GetBackLight(BOOL *top, BOOL *bottom)` | `0x02102358` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `void PM_SetAmpGain(s32 arg0)` | `0x021023d0` | Règle le gain de l'amplificateur du micro : écrit `arg0` dans le registre 3 du circuit d'alimentation. | sûr, bibliothèque |
| `void PM_SetAmp(s32 arg0)` | `0x021023e8` | Allume ou éteint l'amplificateur du micro : écrit `arg0` dans le registre 2 du circuit d'alimentation. | sûr, bibliothèque |
| `s32 PM_ForceToPowerOff(void)` | `0x02102400` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `void PM_ForceToPowerOffAsync(M2C_UNK arg0, M2C_UNK arg1)` | `0x0210243c` | Fonction de bibliothèque : alimentation. | probable, bibliothèque |
| `s32 PM_SetBackLight(M2C_UNK arg0, M2C_UNK arg1)` | `0x02102454` | Fonction de bibliothèque : alimentation. | probable, bibliothèque |
| `u32 PM_SetBackLightAsync(u32 target, u32 on, UnkPmCallback callback, void *arg)` | `0x02102490` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `s32 PMi_SetLED(M2C_UNK arg0)` | `0x02102520` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `s32 PMi_SetLEDAsync(s32 arg0)` | `0x0210255c` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `s32 PMi_WriteRegister(M2C_UNK arg0, M2C_UNK arg1)` | `0x021025c4` | Écrit la valeur `arg1` dans le registre `arg0` du circuit d'alimentation via l'ARM7 et attend la fin ; renvoie le code de résultat. | sûr, bibliothèque |
| `u32 PMi_WriteRegisterAsync(u16 registerAddr, u16 data, PMCallback callback, void *arg)` | `0x02102600` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `s32 PMi_ReadRegister(M2C_UNK arg0, M2C_UNK arg1)` | `0x02102680` | Fonction de bibliothèque : alimentation. | probable, bibliothèque |
| `u32 PMi_ReadRegisterAsync(u16 registerAddr, u16 *buffer, PMCallback callback, void *arg)` | `0x021026bc` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `u32 PM_SendUtilityCommandAsync(u32 number, PMCallback callback, void *arg)` | `0x02102734` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `int PMi_SendSleepStart(unsigned int a, unsigned int b)` | `0x021027a8` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `void PMi_CommonCallback(int a0, unsigned int msg, int flag)` | `0x02102860` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `void PM_Init(void)` | `0x0210294c` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `void PMi_CallCallbackAndUnlock(u32 result)` | `0x02102a10` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `void PMi_DummyCallback(s32 arg0, s32 *arg1)` | `0x02102a64` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `void PMi_WaitBusy(void)` | `0x02102a6c` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `s32 PMi_Lock(void)` | `0x02102a84` | Fonction de bibliothèque : alimentation. | sûr, bibliothèque |
| `s32 RTC_GetDateTime(M2C_UNK arg0, M2C_UNK arg1)` | `0x02103110` | Lit la date dans `arg0` et l'heure dans `arg1` depuis l'horloge de la console, en attendant la réponse ; renvoie le code de résultat. | sûr, bibliothèque |
| `s32 RTC_GetDateTimeAsync(s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x02103154` | Fonction de bibliothèque : horloge. | sûr, bibliothèque |
| `s32 RTC_GetTime(M2C_UNK arg0)` | `0x021031e4` | Fonction de bibliothèque : horloge. | sûr, bibliothèque |
| `s32 RTC_GetTimeAsync(s32 arg0, s32 arg1, s32 arg2)` | `0x02103228` | Fonction de bibliothèque : horloge. | sûr, bibliothèque |
| `s32 RTC_GetDate(M2C_UNK arg0)` | `0x021032a4` | Lit la date dans `arg0` depuis l'horloge de la console, en attendant la réponse de l'ARM7 ; renvoie le code de résultat. | sûr, bibliothèque |
| `s32 RTC_GetDateAsync(s32 arg0, s32 arg1, s32 arg2)` | `0x021032e8` | Fonction de bibliothèque : horloge. | sûr, bibliothèque |
| `void RTC_Init(void)` | `0x02103360` | Fonction de bibliothèque : horloge. | sûr, bibliothèque |
| `void RTCi_WriteRawStatus2Async(void)` | `0x0210341c` | Fonction de bibliothèque : horloge. | sûr, bibliothèque |
| `void RTCi_ReadRawTimeAsync(void)` | `0x0210342c` | Fonction de bibliothèque : horloge. | sûr, bibliothèque |
| `void RTCi_ReadRawDateAsync(void)` | `0x0210343c` | Fonction de bibliothèque : horloge. | sûr, bibliothèque |
| `void RTCi_ReadRawDateTimeAsync(void)` | `0x0210344c` | Fonction de bibliothèque : horloge. | sûr, bibliothèque |
| `void CARD_UnlockBackup(M2C_UNK arg0)` | `0x0210345c` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARD_LockBackup(M2C_UNK arg0)` | `0x0210346c` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARD_UnlockRom(M2C_UNK arg0)` | `0x0210347c` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARD_LockRom(M2C_UNK arg0)` | `0x0210349c` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `s32 CARD_GetResultCode(void)` | `0x021034bc` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `int CARDi_WaitAsync(void)` | `0x021034d0` | Attend la fin de l'opération de cartouche en cours (drapeau 4 en +0x34) ; renvoie 1 si elle a réussi, 0 sinon. | sûr, bibliothèque |
| `void CARD_Enable(s32 arg0)` | `0x0210352c` | Fonction de bibliothèque : cartouche et sauvegarde. | probable, bibliothèque |
| `void CARD_CheckEnabled(void)` | `0x0210353c` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `s32 CARD_IsEnabled(void)` | `0x02103568` | Fonction de bibliothèque : cartouche et sauvegarde. | probable, bibliothèque |
| `void CARDi_InitCommon(void)` | `0x02103578` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARDi_UnlockResource(int owner, int target)` | `0x0210368c` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARDi_LockResource(int a0, int a1)` | `0x02103730` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARDi_SetTask(GameCardTaskStep task)` | `0x021037cc` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARDi_TaskThread(void *argument)` | `0x0210385c` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARDi_FifoCallback(int a, int b, int c)` | `0x021038b0` | Fonction de bibliothèque : cartouche et sauvegarde. | probable, bibliothèque |
| `void CARDi_SetBackupSpec(int type)` | `0x02103900` | Fonction de bibliothèque : cartouche et sauvegarde. | probable, bibliothèque |
| `int CARD_IdentifyBackup(int type)` | `0x02103ad8` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `int CARD_WriteAndVerifyBackup(int a, int b, int c, int d, int e, int f)` | `0x02103bc0` | Écrit `c` octets de `b` à l'adresse `a` de la sauvegarde et les relit pour contrôle ; `f` non nul rend l'opération asynchrone ; renvoie 1 si réussi. | probable, bibliothèque |
| `int CARD_ReadBackup(u32 source, void *destination, u32 length, CardCallback callback, void *argument, int asynchronous)` | `0x02103c90` | Lit `length` octets de la sauvegarde à l'adresse `source` vers `destination` ; mode asynchrone avec rappel possible ; renvoie 1 si réussi. | probable, bibliothèque |
| `void CARDi_WriteAndVerifyBackup(s32 arg0)` | `0x02103d60` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARDi_ReadBackup(Func02103e40Obj *arg0)` | `0x02103e40` | Travail de lecture de la sauvegarde : lit par pages de 0x100 octets (commande 6) dans un tampon, puis copie vers la destination jusqu'à la fin. | probable, bibliothèque |
| `void CARDi_EndBackupTask(CARDiCommon *common)` | `0x02103efc` | Fonction de bibliothèque : cartouche et sauvegarde. | probable, bibliothèque |
| `void CARD_Init(void)` | `0x02103f6c` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARD_WaitRomAsync(void)` | `0x02103ff4` | Fonction de bibliothèque : cartouche et sauvegarde. | probable, bibliothèque |
| `void CARDi_ReadRom(u32 dma, u32 source, void *destination, u32 size, CardCallback callback, void *argument, int asynchronous)` | `0x02104000` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARDi_ReadRomSyncCore(CARDiCommon *common)` | `0x02104128` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `s32 CARDi_ReadRomID(void)` | `0x0210415c` | Renvoie l'identifiant de 32 bits de la puce de la cartouche, après avoir attendu que la cartouche soit libre. | sûr, bibliothèque |
| `u32 CARDi_ReadRomIDCore(void)` | `0x021041cc` | Envoie la commande 0xB8 à la cartouche, attend la donnée et renvoie l'identifiant de puce lu au port 0x04100010. | sûr, bibliothèque |
| `int CARDi_ReadCard(char *self)` | `0x02104230` | Fonction de bibliothèque : cartouche et sauvegarde. | probable, bibliothèque |
| `s32 CARDi_TryReadCardDma(u8 *arg0)` | `0x02104330` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARDi_OnReadCard(void)` | `0x02104484` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARDi_SetCardDma(void)` | `0x021044f8` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARDi_SetRomOp(u32 hi, u32 lo)` | `0x02104550` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARDi_EndTask(void)` | `0x021045f0` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `BOOL CARDi_ReadFromCache(CARDiRomPage *page)` | `0x02104670` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `s32 CARDi_Request(Func02104708Obj *obj, s32 *buf, s32 tries)` | `0x02104708` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void CARDi_SendtoPxi(M2C_UNK arg0, M2C_UNK arg1)` | `0x02104844` | Envoie le message `arg0` à l'ARM7 sur le canal 0xE (cartouche) et recommence après une pause `arg1` tant que la file est pleine. | sûr, bibliothèque |
| `void CARD_TerminateForPulledOut(void)` | `0x021048a8` | Arrête tout quand la cartouche est retirée : éteint la console si elle est refermée, prévient l'ARM7, puis bloque le programme. | sûr, bibliothèque |
| `void CARD_SetPulledOutCallback(s32 arg0)` | `0x021048e8` | Enregistre dans gCardPulledOutCallback (0x02148a84) la fonction appelée quand le joueur retire la cartouche. | sûr, bibliothèque |
| `void CARDi_PulledOutCallback(s32 arg0, s32 arg1)` | `0x021048f8` | Fonction de bibliothèque : cartouche et sauvegarde. | probable, bibliothèque |
| `void CARD_InitPulledOutCallback(void)` | `0x02104964` | Fonction de bibliothèque : cartouche et sauvegarde. | sûr, bibliothèque |
| `void WmClearFifoRecvFlag(void)` | `0x0210499c` | Fonction de bibliothèque : sans fil. | probable, bibliothèque |
| `void WmReceiveFifo(u32 tag, u32 fifo_buf_adr, BOOL err)` | `0x021049b8` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `u32 WMi_CheckStateEx(s32 paramNum, ...)` | `0x02104d58` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WMi_CheckIdle(void)` | `0x02104e00` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WMi_CheckInitialized(void)` | `0x02104e5c` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WMi_GetSystemWork(void)` | `0x02104e78` | Fonction de bibliothèque : sans fil. | probable, bibliothèque |
| `int WMi_SendCommand(int apiid, u16 argCount, ...)` | `0x02104e88` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `void WMi_SetCallbackTable(s32 arg0, s32 arg1)` | `0x02104fdc` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_Finish(void)` | `0x02104ff4` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `int WmInitCore(void *workArea, u16 dmaNo, u32 size)` | `0x02105068` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `int WM_Init(void *workArea, u16 dmaNo)` | `0x02105250` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `u16 WM_GetDispersionScanPeriod(void)` | `0x02105284` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `u16 WM_GetDispersionBeaconPeriod(void)` | `0x02105328` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `u16 WM_GetLinkLevel(void)` | `0x021053cc` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `u16 WM_GetAllowedChannel(void)` | `0x02105474` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_GetMPReceiveBufferSize(void)` | `0x021054a0` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_GetMPSendBufferSize(void)` | `0x0210558c` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `int WM_SetPortCallback(int port, WMCallbackFunc callback, void *arg)` | `0x02105610` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `int WM_Disconnect(int self, unsigned int idx)` | `0x0210566c` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_StartConnectEx(M2C_UNK arg0, u16 *arg1, s32 arg2, s32 arg3, u16 arg4)` | `0x02105774` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_EndScan(M2C_UNK arg0)` | `0x02105844` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_StartScan(M2C_UNK arg0, void *arg1)` | `0x0210588c` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_EndParent(M2C_UNK arg0)` | `0x02105990` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `void WM_StartParent(M2C_UNK arg0)` | `0x021059d8` | Démarre la console comme hôte de la partie sans fil, avec l'accusé de réception activé ; `arg0` est la fonction de rappel. | sûr, bibliothèque |
| `s32 WMi_StartParentEx(M2C_UNK arg0, M2C_UNK arg1)` | `0x021059e8` | Vérifie que le sans-fil est au repos, enregistre le rappel `arg0` et envoie à l'ARM7 la commande 8 (démarrer l'hôte) avec `arg1`. | sûr, bibliothèque |
| `s32 WmCheckParentParameter(void *arg0)` | `0x02105a44` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `u32 WM_SetParentParameter(UnkWmCallbackFunc callback, UnkWmParentParam *param)` | `0x02105a94` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_End(M2C_UNK arg0)` | `0x02105b9c` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_Reset(M2C_UNK arg0)` | `0x02105be4` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_PowerOn(M2C_UNK arg0)` | `0x02105c24` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_Enable(M2C_UNK arg0)` | `0x02105c6c` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_EndMP(M2C_UNK arg0)` | `0x02105cd8` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_SetMPDataToPortEx(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4, u16 arg5, u16 arg6)` | `0x02105d64` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_StartMPEx(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u16 param_5, u16 param_6, u16 param_7, u32 param_8, u32 param_9, u32 param_10, u32 param_11)` | `0x02105eec` | Démarre l'échange de données multijoueur (MP) sans fil avec les tampons d'envoi et de réception et les réglages reçus ; renvoie un code d'erreur WM. | probable, bibliothèque |
| `s32 WmGetSharedDataAddress(void *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x0210606c` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `u16 *WM_GetSharedDataAddress(UnkWmDataSharingInfo *dsInfo, UnkWmDataSet *receiveData, u16 aid)` | `0x021060a8` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `void WmDataSharingSendDataSet(WMDataSharingInfo *dsInfo, BOOL delayed)` | `0x02106114` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `void WmDataSharingReceiveData(WMDataSharingInfo *dsInfo, u16 aid, u16 *data)` | `0x021062a0` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `void WmDataSharingReceiveCallback_Child(void *arg)` | `0x021063ac` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `void WmDataSharingReceiveCallback_Parent(void *arg)` | `0x021064dc` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `void WmDataSharingSetDataCallback(void *arg)` | `0x021065f0` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `int WM_StepDataSharing(WMDataSharingInfo *dsInfo, u16 *sendData, WMDataSet *receiveData)` | `0x021066f8` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `int WM_EndDataSharing(WMDataSharingInfo *dsInfo)` | `0x02106abc` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `int WM_StartDataSharing(WMDataSharingInfo *dsInfo, u16 port, u16 aidBitmap, u16 dataLength, BOOL doubleMode)` | `0x02106b78` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_EndKeySharing(M2C_UNK (*arg0)(s16 *))` | `0x02106e40` | Arrête le partage des touches entre consoles sans fil, puis appelle `arg0` avec un message de type 0x16 ; renvoie 2 si accepté. | probable, bibliothèque |
| `s32 WM_StartKeySharing(void (*arg0)(s16 *))` | `0x02106ec0` | Démarre le partage des touches entre consoles sur le port 8 (2 octets par joueur), puis appelle `arg0` avec un message de type 0x15. | probable, bibliothèque |
| `s32 WM_SetEntry(M2C_UNK arg0, M2C_UNK arg1)` | `0x02106f68` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `s32 WM_MeasureChannel(M2C_UNK arg0, s16 arg1, s16 arg2, s16 arg3, u16 arg4)` | `0x02106fc8` | Fonction de bibliothèque : sans fil. | sûr, bibliothèque |
| `void CTRDGi_SendtoPxi(M2C_UNK arg0)` | `0x02107040` | Fonction de bibliothèque : port GBA. | probable, bibliothèque |
| `void CTRDGi_UnlockByProcessor(s32 arg0, void *arg1)` | `0x021070a4` | Fonction de bibliothèque : port GBA. | sûr, bibliothèque |
| `void CTRDGi_LockByProcessor(void *arg0, u32 *arg1)` | `0x021070cc` | Fonction de bibliothèque : port GBA. | probable, bibliothèque |
| `void CTRDGi_RestoreAccessCycle(const UnkCtrdgCycles *cycles)` | `0x0210714c` | Fonction de bibliothèque : port GBA. | sûr, bibliothèque |
| `void CTRDGi_ChangeLatestAccessCycle(void *arg0)` | `0x02107180` | Fonction de bibliothèque : port GBA. | sûr, bibliothèque |
| `BOOL CTRDG_IsExisting(void)` | `0x021071c8` | Fonction de bibliothèque : port GBA. | sûr, bibliothèque |
| `u32 CTRDGi_GetAgbGameCodeAtInit(void)` | `0x021072e4` | Fonction de bibliothèque : port GBA. | sûr, bibliothèque |
| `s32 CTRDG_GetAgbGameCode(void)` | `0x0210730c` | Renvoie le code de 4 lettres du jeu GBA inséré dans le port 2, ou 0 si aucune cartouche n'est présente. | sûr, bibliothèque |
| `u32 CTRDGi_IsAgbCartridgeAtInit(void)` | `0x02107334` | Fonction de bibliothèque : port GBA. | sûr, bibliothèque |
| `s32 CTRDG_IsAgbCartridge(void)` | `0x0210734c` | Fonction de bibliothèque : port GBA. | sûr, bibliothèque |
| `void CTRDGi_InitCommon(void)` | `0x02107388` | Fonction de bibliothèque : port GBA. | sûr, bibliothèque |
| `void CTRDG_TerminateForPulledOut(void)` | `0x021073c8` | Fonction de bibliothèque : port GBA. | sûr, bibliothèque |
| `void CTRDGi_PulledOutCallback(s32 arg0, s32 arg1)` | `0x021073e8` | Fonction de bibliothèque : port GBA. | sûr, bibliothèque |
| `void CTRDGi_CallbackForInitModuleInfo(s32 arg0, s32 arg1)` | `0x02107448` | Fonction de bibliothèque : port GBA. | sûr, bibliothèque |
| `void CTRDGi_InitModuleInfo(void)` | `0x02107484` | Fonction de bibliothèque : port GBA. | sûr, bibliothèque |
| `void CTRDG_Init(void)` | `0x02107650` | Fonction de bibliothèque : port GBA. | sûr, bibliothèque |
| `u32 __fwrite(u8 *arg0, s32 arg1, s32 arg2, u8 *arg3)` | `0x02107a2c` | Cœur de fwrite sans verrou : écrit `arg2` éléments de `arg1` octets de `arg0` dans le fichier `arg3` et renvoie le nombre d'éléments écrits. | sûr, bibliothèque |
| `s32 __wctomb_noconv(s8 *arg0, s8 arg1)` | `0x02108024` | Convertit un caractère large en un octet sans conversion : écrit `arg1` dans `arg0` et renvoie 1, ou 0 si le pointeur est nul. | sûr, bibliothèque |
| `void *memmove(void *dest, const void *src, size_t n)` | `0x02108120` | Copie `n` octets de `src` vers `dest` dans le bon sens même si les zones se recouvrent ; renvoie `dest`. | sûr, bibliothèque |
| `void __stdio_atexit(void)` | `0x02108238` | Fonction vide appelée à la première écriture dans un fichier ; dans la bibliothèque C elle enregistre le vidage des fichiers à la sortie. | probable, bibliothèque |
| `s32 printf(volatile s32 sp8, volatile s32 a1, volatile s32 a2, volatile s32 a3)` | `0x021082e4` | Écrit un texte formaté sur la sortie standard sous la protection de son verrou ; renvoie le nombre de caractères ou -1 en cas d'erreur. | sûr, bibliothèque |
| `char *float2str(double x, char *buff_end, print_format format)` | `0x02108d00` | Convertit un nombre à virgule `x` en texte pour printf (formats f, e et g), écrit à reculons depuis `buff_end` ; renvoie le début du texte. | sûr, bibliothèque |
| `char *double2hex(double num, char *buff_end, print_format format)` | `0x02109488` | Convertit un nombre à virgule `num` en texte hexadécimal pour printf (format a), écrit à reculons depuis `buff_end`. | sûr, bibliothèque |
| `char *longlong2str(long long num, char *buff_end, print_format format)` | `0x02109848` | Convertit un entier de 64 bits en texte pour printf (bases 8, 10 et 16), écrit à reculons depuis `buff_end`. | sûr, bibliothèque |
| `char *long2str(long num, char *buff_end, print_format format)` | `0x02109b30` | Convertit un entier de 32 bits en texte pour printf (bases 8, 10 et 16), écrit à reculons depuis `buff_end`. | sûr, bibliothèque |
| `unsigned char *parse_format(unsigned char *format_string, char **arg, print_format *format)` | `0x02109d94` | Analyse une séquence % de printf (drapeaux, largeur, précision, type) et remplit la structure `format` ; renvoie la suite de la chaîne. | sûr, bibliothèque |
| `char *strcpy(char *dst, const char *src)` | `0x0210a69c` | Copie la chaîne `src` dans `dst`, zéro final compris, par mots de 4 octets quand l'alignement le permet ; renvoie `dst`. | sûr, bibliothèque |
| `s32 strlen(u8 *arg0)` | `0x0210a774` | Renvoie la longueur en octets de la chaîne `arg0`, sans compter le zéro final. | sûr, bibliothèque |
| `s32 Float_ReturnMaxInt(void)` | `0x0210e4d0` | Renvoie toujours 0x7FFFFFFF ; probablement une fonction d'appui du calcul flottant logiciel, rôle exact inconnu. | à vérifier |
| `void Float_CompareCode(void)` | `0x0210e4d8` | Compare deux flottants de 32 bits et renvoie un code : 0 égal, 1 plus petit, 2 plus grand, 3 non comparable (NaN). | probable |
| `void Float_CompareCodeNanAlt(void)` | `0x0210e520` | Même comparaison de flottants de 32 bits que func_0210e4d8 (codes 0 à 3), avec un autre test des valeurs NaN. | probable |
| `void _fneq(void)` | `0x0210e560` | Compare deux nombres flottants de 32 bits et renvoie 1 s'ils sont différents, 0 s'ils sont égaux. | sûr, bibliothèque |
| `void _feq(void)` | `0x0210e59c` | Compare deux nombres flottants de 32 bits et renvoie 1 s'ils sont égaux, 0 sinon ; +0 et -0 sont égaux. | sûr, bibliothèque |
| `void _fcmpeq(void)` | `0x0210e5d8` | Compare l'égalité de deux nombres flottants de 32 bits et laisse le résultat dans les drapeaux du processeur. | probable, bibliothèque |
| `void _fls(void)` | `0x0210e610` | Compare deux nombres flottants de 32 bits et renvoie 1 si le premier est strictement plus petit que le second. | sûr, bibliothèque |
| `void _fleq(void)` | `0x0210e64c` | Compare deux nombres flottants de 32 bits et renvoie 1 si le premier est plus petit ou égal au second. | sûr, bibliothèque |
| `void _fcmple(void)` | `0x0210e688` | Compare deux nombres flottants de 32 bits (plus petit ou égal) et laisse le résultat dans les drapeaux du processeur. | probable, bibliothèque |
| `void _fgr(void)` | `0x0210e6cc` | Compare deux nombres flottants de 32 bits et renvoie 1 si le premier est strictement plus grand que le second. | sûr, bibliothèque |
| `void _fgeq(void)` | `0x0210e708` | Compare deux nombres flottants de 32 bits et renvoie 1 si le premier est plus grand ou égal au second. | sûr, bibliothèque |
| `void _fcmpge(void)` | `0x0210e744` | Compare deux nombres flottants de 32 bits (plus grand ou égal) et laisse le résultat dans les drapeaux du processeur. | probable, bibliothèque |
| `void Float_IsUnordered(void)` | `0x0210e780` | Renvoie 1 si l'un des deux flottants de 32 bits est un NaN, donc non comparable, sinon 0. | probable |
| `void Float_IsOrdered(void)` | `0x0210e7a4` | Renvoie 1 si aucun des deux flottants de 32 bits n'est un NaN, donc s'ils sont comparables, sinon 0. | probable |
| `void Double_CompareCode(void)` | `0x0210e7c8` | Compare deux flottants de 64 bits et renvoie un code : 0 égal, 1 plus petit, 2 plus grand, 3 non comparable (NaN). | probable |
| `void Double_CompareCodeTwin(void)` | `0x0210e858` | Copie identique de func_0210e7c8 : compare deux flottants de 64 bits et renvoie 0 égal, 1 plus petit, 2 plus grand, 3 NaN. | probable |
| `void _dneq(void)` | `0x0210e8e8` | Compare deux nombres flottants de 64 bits et renvoie 1 s'ils sont différents, 0 s'ils sont égaux. | sûr, bibliothèque |
| `void _dcmpeq(void)` | `0x0210e9f8` | Compare l'égalité de deux nombres flottants de 64 bits et laisse le résultat dans les drapeaux du processeur. | probable, bibliothèque |
| `void Double_CmpEqEntryAlias(void)` | `0x0210ea78` | Simple saut vers _dcmpeq (func_0210e9f8) : compare l'égalité de deux flottants de 64 bits par les drapeaux du processeur. | probable |
| `void _dls(void)` | `0x0210ea7c` | Compare deux nombres flottants de 64 bits et renvoie 1 si le premier est strictement plus petit que le second. | sûr, bibliothèque |
| `void _dleq(void)` | `0x0210eb04` | Compare deux nombres flottants de 64 bits et renvoie 1 si le premier est plus petit ou égal au second. | sûr, bibliothèque |
| `void _dcmple(void)` | `0x0210eb8c` | Compare deux nombres flottants de 64 bits (plus petit ou égal) et laisse le résultat dans les drapeaux du processeur. | probable, bibliothèque |
| `void Double_CmpLeEntryAlias(void)` | `0x0210ec20` | Simple saut vers _dcmple (func_0210eb8c) : comparaison plus petit ou égal de deux flottants de 64 bits par les drapeaux. | probable |
| `void _dcmpge(void)` | `0x0210ed34` | Compare deux nombres flottants de 64 bits (plus grand ou égal) et laisse le résultat dans les drapeaux du processeur. | probable, bibliothèque |
| `void Double_CmpGeEntryAlias(void)` | `0x0210edc8` | Simple saut vers _dcmpge (func_0210ed34) : comparaison plus grand ou égal de deux flottants de 64 bits par les drapeaux. | probable |
| `void Double_IsUnordered(void)` | `0x0210edcc` | Renvoie 1 si l'un des deux flottants de 64 bits est un NaN, donc non comparable, sinon 0. | probable |
| `void Double_IsOrdered(void)` | `0x0210ee1c` | Renvoie 1 si aucun des deux flottants de 64 bits n'est un NaN, donc s'ils sont comparables, sinon 0. | probable |
| `void _fsqrt(void)` | `0x0210f558` | Calcule la racine carrée d'un nombre flottant de 32 bits par logiciel et renvoie le résultat. | probable, bibliothèque |
| `void _ll_mod(void)` | `0x0210f8f8` | Renvoie le reste de la division signée de deux entiers de 64 bits, avec la division logicielle commune. | sûr, bibliothèque |
| `int IsInSpecification(void *a, List *list)` | `0x02110c38` | Fonction de bibliothèque du SDK Nintendo. | sûr, bibliothèque |

### itcm

ITCM (mémoire rapide), toujours chargé, 5 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void NNSi_G3dFuncSbc_NODEDESC(NNSG3dRS *rs, u32 opt)` | `0x01ffcf38` | Commande NODEDESC de l'affichage 3D NitroSystem : calcule la matrice d'un nœud du modèle et la combine avec celle de son parent. | probable |
| `void G3d_UpdateHintVecItcm(u32 *bits, UnkAnmObj *anm)` | `0x01ffdc7c` | Met à jour les bits d'indication d'un objet de rendu NitroSystem d'après ses listes d'animations ; copie placée en mémoire rapide ITCM. | probable |
| `void G3dDrawInternal_(u32 *param_1, u32 *param_2)` | `0x01ffdcf4` | Cœur du dessin d'un modèle NitroSystem : initialise l'état de rendu de 392 octets puis exécute la suite de commandes SBC. | probable |
| `void OS_IrqHandler(void)` | `0x01ffded8` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
| `void OS_IrqHandler_ThreadSwitch(void)` | `0x01ffdf30` | Fonction de bibliothèque : système et fils. | sûr, bibliothèque |
