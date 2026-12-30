/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK DC_StoreRange(M2C_UNK, M2C_UNK);
M2C_UNK MI_DmaCopy16(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK MI_DmaCopy32(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

/* Copies by DMA (channel channel) byteCount bytes from source to dest, in 16 or 32 bits according to bitWidth. */
void Mem_DmaCopy(M2C_UNK channel, M2C_UNK source, M2C_UNK dest, M2C_UNK byteCount, s32 bitWidth) {
    DC_StoreRange(source, byteCount);
    if (bitWidth == 0x20) {
        MI_DmaCopy32(channel, source, dest, byteCount);
        return;
    }
    MI_DmaCopy16(channel, source, dest, byteCount);
}
