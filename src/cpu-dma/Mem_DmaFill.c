/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void DC_FlushRange(M2C_UNK, M2C_UNK);
void MI_DmaFill16(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
void MI_DmaFill32(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

/* Fills by DMA (channel channel) byteCount bytes at dest with the value value, in 16 or 32 bits according to
 * bitWidth. */
void Mem_DmaFill(s32 channel, s32 value, s32 dest, s32 byteCount, s32 bitWidth) {
    DC_FlushRange(dest, byteCount);
    if (bitWidth == 0x20) {
        MI_DmaFill32(channel, dest, value, byteCount);
        return;
    }
    MI_DmaFill16(channel, dest, (s32) (u16) value, byteCount);
}
