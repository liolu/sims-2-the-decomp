# Fichiers et archive rom.bin

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Presque tout est dans une seule archive, `rom.bin` : un fichier = un numéro. `RomBin_Load` (`0x020445d8`) charge le fichier tel quel, `RomBin_LoadUnpacked` (`0x020445a0`) le décompresse, `RomBin_Unload` (`0x020444f8`) le rend. Les fichiers restent dans un cache. Les vidéos et les sons (`SoundData.rom`) sont à part et passent par les fonctions `FS_...`.

### Pour un mod

- **Savoir quel fichier est lu** : accrochez `RomBin_LoadUnpacked` (`0x020445a0`) et `RomBin_Load` (`0x020445d8`), et notez leur numéro.
- **Remplacer un fichier** : le plus simple est l'export et la réimportation de l'app, sans code. En code, passez par `nds.on_rom_read`.
- Un fond d'écran commence par quatre u16 : palette, contenu, compression, numéro de palette.

## Toutes les fonctions

88 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 88 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `s32 Card_OnRemoved(void)` | `0x0203e370` | Rappel d'extraction de la carte : affiche une seule fois l'écran d'erreur et renvoie 1. | sûr |
| `void Card_ShowRemovedScreen(void)` | `0x0203e3a0` | Coupe les interruptions et affiche sur les deux écrans le texte 0xC1E « The DS Card has been removed. ». | sûr |
| `void Card_InitRemovalCheck(void)` | `0x0203e5fc` | Enregistre le rappel d'extraction, mémorise l'identifiant de la carte et active la vérification (drapeau 0x40000000). | sûr |
| `u32 File_Decompress(void *arg0, void *arg1)` | `0x020429e8` | Décompresse arg0 vers arg1 selon l'en-tête (0 brut, 1 LZ77, 3 RLE, 6 codec maison, +8 filtre delta 16 bits) et renvoie la taille. | sûr |
| `u32 File_DecompressResource(u8 *arg0, u16 *arg1)` | `0x02042adc` | Comme File_Decompress, avec Huffman (type 2) en plus ; utilisée par le chargeur de rom.bin. | sûr |
| `s32 RomBin_GetCacheUserValue(M2C_UNK arg0, s16 arg1)` | `0x02042be4` | Renvoie la valeur libre (+4) attachée au fichier arg1 du cache rom.bin arg0. | sûr |
| `void RomBin_SetCacheUserValue(M2C_UNK arg0, s16 arg1, s32 arg2)` | `0x02042c1c` | Attache la valeur arg2 au fichier arg1 du cache rom.bin arg0. | sûr |
| `void RomBin_PurgeCache(u8 *arg0, s32 arg1)` | `0x02042c58` | Libère les fichiers temporaires expirés du cache arg0 (compte à rebours de 10 images) ; arg1 non nul les libère tous. | sûr |
| `void RomBin_ReleaseCacheEntry(void *arg0, s32 arg1, ...)` | `0x02042d60` | Retire une référence au fichier arg1 du cache arg0 et le libère quand il n'en reste plus. | sûr |
| `s32 RomBin_AcquireCacheEntry(M2C_UNK arg0, s16 arg1, s32 arg2)` | `0x02042e24` | Renvoie les données du fichier arg1 déjà en cache ; arg2 = 1 ajoute une référence, 0 relance le compte à rebours. | sûr |
| `void RomBin_AddCacheEntry(void *arg0, u16 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x02042ecc` | Ajoute au cache arg0 le fichier arg1 : arg2 verrouillé, arg3 décompressé, arg4 données. | sûr |
| `void *RomBin_CacheCtor(void *arg0)` | `0x02042fac` | Construit le cache des fichiers de rom.bin et l'enregistre dans gRomBinCache (0x02139ca4). | sûr |
| `s32 RomBin_ReadAsync(s32 arg0, s32 *arg1)` | `0x02043d38` | Lance la lecture asynchrone du fichier arg0 de rom.bin vers le tampon *arg1 ; renvoie 1 si elle a démarré. | sûr |
| `u8 RomBin_LoadEntry(u16 arg0, s32 arg1, s32 arg2, u32 **arg3)` | `0x02043ea0` | Charge le fichier arg0 de rom.bin : arg1 verrouillé, arg2 décompressé, *arg3 = données ; renvoie 0 échec, 1 lu, 2 déjà en cache. | sûr |
| `void RomBin_UpdateCache(s32 arg0)` | `0x02044378` | Appelée chaque image : libère les fichiers temporaires de rom.bin expirés, ou tous si arg0 est non nul. | sûr |
| `s32 RomBin_GetFileSize(s32 arg0)` | `0x0204439c` | Renvoie la taille stockée du fichier arg0 de rom.bin, différence de deux entrées de la table d'adresses. | sûr |
| `void RomBin_Unload(s32 arg0)` | `0x020444f8` | Libère une référence au fichier arg0 de rom.bin ; 0xFFFF signifie aucun fichier. | sûr |
| `s32 RomBin_GetUnpacked(M2C_UNK arg0)` | `0x02044538` | Renvoie temporairement le fichier arg0 de rom.bin décompressé, sans le verrouiller en mémoire. | sûr |
| `s32 RomBin_Get(M2C_UNK arg0)` | `0x0204456c` | Renvoie temporairement le fichier arg0 de rom.bin tel quel, sans le verrouiller en mémoire. | sûr |
| `s32 RomBin_LoadUnpacked(M2C_UNK arg0)` | `0x020445a0` | Charge, décompresse et verrouille le fichier arg0 de rom.bin ; à libérer avec RomBin_Unload. | sûr |
| `s32 RomBin_Load(M2C_UNK arg0)` | `0x020445d8` | Charge et verrouille le fichier arg0 de rom.bin ; à libérer avec RomBin_Unload. | sûr |
| `void RomBin_Open(void)` | `0x0204460c` | Initialise le système de fichiers et ouvre « rom.bin », l'archive de toutes les données du jeu. | sûr |
| `void Resource_AcquireRef(void *arg0, u16 arg1)` | `0x020d9bb4` | Garde dans arg0 l'identifiant de ressource arg1 (u16 en +0) et le pointeur des données chargées en +4 ; utilisée à la création d'une scène. | probable |
| `void *Resource_ReleaseRef(void *arg0)` | `0x020d9bd4` | Libère la ressource gardée dans arg0, puis remet l'identifiant à 0xFFFF et le pointeur à 0. Renvoie arg0. | probable |
| `s32 FSi_CloseFileCommand(void)` | `0x020fe290` | Commande de fermeture de fichier du système de fichiers : rien à faire pour une archive normale, renvoie 0 (succès). | sûr, bibliothèque |
| `s32 FSi_OpenFileDirectCommand(Func020fe298Obj *arg0)` | `0x020fe298` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `int FSi_OpenFileFastCommand(FSFile *file)` | `0x020fe2c0` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `int FSi_GetPathCommand(FsFile *file)` | `0x020fe33c` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `int FSi_FindPathCommand(Func020fe6fcFile *file)` | `0x020fe6fc` | Fonction de bibliothèque : fichiers de la cartouche. | probable, bibliothèque |
| `int FSi_ReadDirCommand(FSFile *file)` | `0x020fe918` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `int FSi_SeekDirCommand(FSFile *file)` | `0x020fea28` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `int FSi_WriteFileCommand(FSFile *file)` | `0x020feac0` | Fonction de bibliothèque : fichiers de la cartouche. | probable, bibliothèque |
| `int FSi_ReadFileCommand(FSFile *file)` | `0x020feaf8` | Fonction de bibliothèque : fichiers de la cartouche. | probable, bibliothèque |
| `int FSi_StrNICmp(const char *a, const char *b, int length)` | `0x020feb30` | Fonction de bibliothèque : fichiers de la cartouche. | probable, bibliothèque |
| `void FSi_SeekDirDirect(void *arg0, s16 arg1)` | `0x020feb94` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FSi_ReadTable(ArchiveTableCursor *cursor, void *dest, u32 length)` | `0x020febc8` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `int FSi_TranslateCommand(FSFile *file, u32 command)` | `0x020fec78` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FSi_ReleaseCommand(Func020fee08Obj *arg0, s32 arg1)` | `0x020fee08` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FS_SetArchiveProc(void *arg0, s32 arg1, s32 arg2)` | `0x020fee4c` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `u32 FS_LoadArchiveTables(FSArchive *arc, void *mem, u32 size)` | `0x020fee6c` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `s32 FS_LoadArchive(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, M2C_UNK *arg6, M2C_UNK *arg7)` | `0x020fef98` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `BOOL FS_RegisterArchiveName(FSArchive *arc, const char *name, int nameLength)` | `0x020ff010` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FS_InitArchive(void *arg0)` | `0x020ff0d0` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FS_NotifyArchiveAsyncEnd(FSArchive *arc, int result)` | `0x020ff0f8` | Signale la fin d'une opération asynchrone d'archive avec le code `result` : libère la commande en cours et lance la suivante, ou réveille le fil qui attend. | sûr, bibliothèque |
| `int FSi_SendCommand(FsFile *file, int command)` | `0x020ff188` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `s32 FSi_ExecuteSyncCommand(Func020ff318Obj *arg0)` | `0x020ff318` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FSi_ExecuteAsyncCommand(void *arg0)` | `0x020ff360` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `FsFile *FSi_NextCommand(FsArchive *archive)` | `0x020ff404` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `FS_Record *FS_FindArchive(const char *name, s32 name_len)` | `0x020ff62c` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `s32 FSi_ReadMemoryCore(s32 arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3)` | `0x020ff67c` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `s32 FSi_WriteMemCallback(void *arg0, M2C_UNK arg1, s32 arg2, M2C_UNK arg3)` | `0x020ff6a0` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `s32 FSi_ReadMemCallback(void *arg0, M2C_UNK arg1, s32 arg2, M2C_UNK arg3)` | `0x020ff6cc` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `u32 FSi_GetPackedName(const char *name, s32 nameLen)` | `0x020ff6f4` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `BOOL FS_SeekFile(FSFile *file, s32 offset, int origin)` | `0x020ff758` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FS_ReadFile(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020ff7c4` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FS_ReadFileAsync(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020ff7d4` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `s32 FS_WaitAsync(Func020ff7e4Obj *arg0)` | `0x020ff7e4` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `s32 FS_CloseFile(Func020ff8b4Obj *arg0)` | `0x020ff8b4` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `BOOL FS_OpenFile(FS_File *file, const char *path)` | `0x020ff8fc` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `BOOL FS_OpenFileFast(FSFile *file, FSFileID fileId)` | `0x020ff94c` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `s32 FS_OpenFileDirect(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x020ff9c8` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `s32 FS_ConvertPathToFileID(s32 arg0, s32 arg1)` | `0x020ffa20` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `s32 FSi_ReadFileCore(FSFile *file, void *dest, s32 length, BOOL async)` | `0x020ffa64` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `BOOL FSi_FindPath(FSFile *dir, const char *path, FSFileID *fileId, FSDirPos *dirPos)` | `0x020ffaec` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FS_InitFile(Func020ffc4cFile *arg0)` | `0x020ffc4c` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FS_Init(s32 arg0)` | `0x020ffc74` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FSi_AppendToList(Func020ffcb0Node *arg0, Func020ffcb0Node *arg1)` | `0x020ffcb0` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FSi_CutFromList(FSFile *file)` | `0x020ffcf8` | Fonction de bibliothèque : fichiers de la cartouche. | probable, bibliothèque |
| `void FS_TryLoadTable(M2C_UNK arg0, M2C_UNK arg1)` | `0x020ffd24` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FSi_InitRom(u32 dmaNo)` | `0x020ffd44` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `s32 FSi_EmptyArchiveProc(void)` | `0x020ffee4` | Fonction de bibliothèque : fichiers de la cartouche. | probable, bibliothèque |
| `s32 FSi_ReadDummyCallback(void)` | `0x020ffeec` | Fonction de bibliothèque : fichiers de la cartouche. | probable, bibliothèque |
| `s32 FSi_RomArchiveProc(s32 arg0, s32 arg1)` | `0x020ffef4` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `s32 FSi_WriteDummyCallback(void)` | `0x020fff84` | Fonction de bibliothèque : fichiers de la cartouche. | probable, bibliothèque |
| `s32 FSi_ReadRomCallback(s32 arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3)` | `0x020fff8c` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FSi_OnRomReadDone(M2C_UNK arg0)` | `0x020fffd8` | Fonction de bibliothèque : fichiers de la cartouche. | probable, bibliothèque |
| `BOOL FS_UnloadOverlay(u32 target, u32 id)` | `0x020fffe8` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `BOOL FS_LoadOverlay(u32 target, u32 id)` | `0x0210003c` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `s32 FS_UnloadOverlayImage(void)` | `0x02100098` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FS_EndOverlay(FsOverlayInfo *overlay)` | `0x021000b4` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FS_StartOverlay(Ovl *p)` | `0x021001bc` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `BOOL FSi_CompareDigest(const u8 *spec_digest, void *src, int len)` | `0x021002bc` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `BOOL FS_LoadOverlayImage(const FSOverlayInfo *info)` | `0x02100360` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `BOOL FS_LoadOverlayInfo(FSOverlayInfo *info, MIProcessor target, u32 id)` | `0x02100400` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `BOOL FSi_LoadOverlayInfoCore(FSOverlayInfo *info, MIProcessor target, u32 id, FSArchive *arc, u32 arm9Offset, u32 arm9Length, u32 arm7Offset, u32 arm7Length)` | `0x02100514` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `FS_FileIdentifier FS_GetOverlayFileID(UnkOverlayInfo *info)` | `0x02100624` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `void FS_ClearOverlayImage(UnkOverlayInfo *info)` | `0x0210064c` | Fonction de bibliothèque : fichiers de la cartouche. | sûr, bibliothèque |
| `u32 FSi_GetOverlayBinarySize(Func02100690Obj *arg0)` | `0x02100690` | Fonction de bibliothèque : fichiers de la cartouche. | probable, bibliothèque |
