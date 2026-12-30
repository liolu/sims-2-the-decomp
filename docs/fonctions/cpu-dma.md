# Copies mémoire et caches

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Copies rapides du SDK Nintendo (`MI_...`), DMA et caches du processeur (`DC_...`, `IC_...`).

### Pour un mod

- Rien à accrocher ici : ces fonctions tournent des milliers de fois par image, une accroche ralentirait le jeu.
- Après avoir écrit une image ou une palette destinée au processeur graphique, le jeu appelle `DC_FlushRange` (`0x020fae94`) ; faites de même si vous écrivez en code natif.

## Toutes les fonctions

54 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [itcm](#itcm).

### main

Module principal, toujours chargé, 49 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void MIi_UncompressBackward(void)` | `0x02000914` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void Mem_DmaFill(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x020461e8` | Remplit par DMA (canal arg0) arg3 octets à arg2 de la valeur arg1, en 16 ou 32 bits selon arg4. | sûr |
| `void Mem_DmaCopy(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3, s32 arg4)` | `0x0204625c` | Copie par DMA (canal arg0) arg3 octets de arg1 vers arg2, en 16 ou 32 bits selon arg4. | sûr |
| `void DC_FlushAll(void)` | `0x020fae28` | Fonction de bibliothèque : cache de données. | sûr, bibliothèque |
| `void DC_InvalidateRange(void)` | `0x020fae5c` | Fonction de bibliothèque : cache de données. | sûr, bibliothèque |
| `void DC_StoreRange(void)` | `0x020fae78` | Fonction de bibliothèque : cache de données. | sûr, bibliothèque |
| `void DC_FlushRange(void)` | `0x020fae94` | Fonction de bibliothèque : cache de données. | sûr, bibliothèque |
| `void DC_WaitWriteBufferEmpty(void)` | `0x020faeb8` | Fonction de bibliothèque : cache de données. | probable, bibliothèque |
| `void IC_InvalidateRange(void)` | `0x020faec4` | Fonction de bibliothèque : cache d’instructions. | probable, bibliothèque |
| `void MI_SetWramBank(s8 arg0)` | `0x020fc14c` | Fonction de bibliothèque : copies mémoire et DMA. | probable, bibliothèque |
| `void MIi_CheckDma0SourceAddress(s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020fc15c` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_CheckAnotherAutoDMA(u32 dmaNo, u32 dmaType)` | `0x020fc1cc` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_StopDma(u32 dmaNo)` | `0x020fc280` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_WaitDma(u32 dmaNo)` | `0x020fc304` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_DmaCopy32Async(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, u32 arg3, M2C_UNK (*arg4)(s32), s32 arg5)` | `0x020fc374` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_DmaFill32Async(u32 dmaNo, void *dest, u32 data, u32 size, UnkDmaCallback callback, void *arg)` | `0x020fc41c` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_DmaCopy16(u32 dmaNo, const void *src, void *dest, u32 size)` | `0x020fc4f4` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_DmaFill16(u32 dmaNo, void *dest, u16 data, u32 size)` | `0x020fc56c` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size)` | `0x020fc5fc` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size)` | `0x020fc678` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_DMAFastCallback(void *arg)` | `0x020fc708` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_SendGXCommandAsyncFast(u32 dmaNo, const void *src, u32 size, UnkDmaCallback callback, void *arg)` | `0x020fc748` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_DMACallback(void *arg)` | `0x020fc808` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_FIFOCallback(void)` | `0x020fc87c` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_SendGXCommandAsync(u32 dmaNo, const void *src, u32 size, UnkDmaCallback callback, void *arg)` | `0x020fc944` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_CpuClear16(s16 arg0, s32 arg1, s32 arg2)` | `0x020fca58` | Fonction de bibliothèque : copies mémoire et DMA. | probable, bibliothèque |
| `void MIi_CpuCopy16(s32 arg0, s32 arg1, s32 arg2)` | `0x020fca70` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_CpuClear32(void)` | `0x020fca8c` | Fonction de bibliothèque : copies mémoire et DMA. | probable, bibliothèque |
| `void MIi_CpuCopy32(register const u32* src, register u32* dest, register u32 count)` | `0x020fcaa0` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_CpuSend32(register const u32* src, register u32* dest, register u32 count)` | `0x020fcab8` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_CpuClearFast(register u32 value, register void* dest, register u32 count)` | `0x020fcad0` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_CpuCopyFast(register const u32* src, register u32* dest, register u32 count)` | `0x020fcb1c` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_Copy32B(void)` | `0x020fcb54` | Copie 32 octets alignés de arg0 vers arg1 en trois paquets de registres. | sûr, bibliothèque |
| `void MI_Copy36B(register const u32* src, register u32* dest)` | `0x020fcb70` | Copie 36 octets alignés de arg0 vers arg1 en trois paquets de registres. | sûr, bibliothèque |
| `void MI_Copy48B(register const u32* src, register u32* dest)` | `0x020fcb8c` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_Copy64B(register const u32* src, register u32* dest)` | `0x020fcbb0` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_CpuFill8(register void* dest, register u8 value, register u32 count)` | `0x020fcbdc` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_CpuCopy8(register const void* src, register void* dest, register u32 count)` | `0x020fcc70` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_Zero36B(void)` | `0x020fcda0` | Met à zéro 36 octets à l'adresse reçue, par blocs de trois registres ; sert aux matrices 3x3. | sûr, bibliothèque |
| `void MI_Zero64B(void)` | `0x020fcdb0` | Met à zéro 64 octets à l'adresse reçue, par blocs de registres ; sert aux matrices 4x4. | sûr, bibliothèque |
| `void MI_SwapWord(void)` | `0x020fcdc4` | Fonction de bibliothèque : copies mémoire et DMA. | probable, bibliothèque |
| `void MI_UncompressLZ16(const u8 *src, u16 *dest)` | `0x020fcdcc` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_UncompressHuffman(register const void* src, register void* dest)` | `0x020fcea4` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_UncompressRL16(register const void *src, register void *dst)` | `0x020fcf7c` | Décompresse des données RLE de `src` vers `dst` en écrivant par 16 bits, donc utilisable directement vers la VRAM. | sûr, bibliothèque |
| `void MIi_UnlockCard(void)` | `0x020fcfe4` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_LockCard(void)` | `0x020fcffc` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_InitCard(void)` | `0x020fd024` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_CardDmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size)` | `0x020fd06c` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MI_Init(void)` | `0x020fd0f8` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |

### itcm

ITCM (mémoire rapide), toujours chargé, 5 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `int MIi_DmaSetParams_wait_noInt(int ch, unsigned a, unsigned b, unsigned c)` | `0x01ffe084` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_DmaSetParams_noInt(s32 i, s32 a, s32 b, s32 c)` | `0x01ffe0e4` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_DmaSetParams_wait(s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x01ffe11c` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `void MIi_DmaSetParams(s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x01ffe190` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
| `s32 MI_SendGXCommand(s32 arg0, s32 arg1, u32 arg2)` | `0x01ffe1e0` | Fonction de bibliothèque : copies mémoire et DMA. | sûr, bibliothèque |
