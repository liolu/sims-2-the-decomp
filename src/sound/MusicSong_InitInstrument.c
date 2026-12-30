/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Set(void *, s32, s32);
s32 Mem_NewArray(s32, s32, s32);

/* Fills the sample and instrument of the sound recorded by the player (0x7FC0 samples) with a 0x78-note table;
 * nonzero is16Bit = 16-bit data. */
void MusicSong_InitInstrument(u8 *instrData, s32 is16Bit) {
    s32 i;

    Mem_Set(instrData, 0, 0x24);
    if (is16Bit != 0) {
        *(u32 *) (instrData + 0) = (*(u32 *) (instrData + 0x88) >> 1) | 0x80000000U;
    } else {
        *(u32 *) (instrData + 0) = *(u32 *) (instrData + 0x88);
    }
    *(s32 *) (instrData + 8)    = 0x7FC0;
    instrData[5]                = 2;
    *(s32 *) (instrData + 0x14) = 0x2000;
    instrData[4]                = 0x40;
    instrData[6]                = 0x40;
    instrData[7]                = 0x20;
    instrData[0x24]             = 2;
    instrData[0x25]             = 0;
    instrData[0x26]             = 0;
    instrData[0x27]             = 0;
    *(s16 *) (instrData + 0x28) = 0x100;
    instrData[0x2A]             = 0;
    instrData[0x2B]             = 0x3C;
    instrData[0x2C]             = 0x40;
    instrData[0x2D]             = 0x20;
    instrData[0x2E]             = 0;
    instrData[0x2F]             = 0;
    *(s32 *) (instrData + 0x30) = Mem_NewArray(0x78, 3, 4);
    *(s32 *) (instrData + 0x34) = Mem_NewArray(0x78, 3, 4);
    for (i = 0; i < 0x78; i++) {
        *(u8 *) (*(u8 **) (instrData + 0x30) + i) = (u8) i;
        *(u8 *) (*(u8 **) (instrData + 0x34) + i) = 1;
    }
    for (i = 0; i < 3; i++) {
        ((s32 *) instrData)[i + 14] = 0;
    }
}
