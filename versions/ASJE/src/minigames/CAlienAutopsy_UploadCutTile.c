/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Converts an 8x8 tile of the cut map (+0x120, 256 bytes per line) to 4 bits per pixel and writes it to video
 * memory; tileColumn, tileRow = tileRow, row. */
void CAlienAutopsy_UploadCutTile(CAlienAutopsy *self, s32 tileColumn, s32 tileRow) {
    u8 *src;
    s32 *dst;
    u32 line;
    s32 packed;
    u32 pixelIndex;
    s32 bitShift;
    u8 temp_r0;

    src  = (u8 *) self + 0x120 + (tileRow << 0xB) + (tileColumn * 8);
    dst  = (s32 *) ((u8 *) (u8 *) self->tileMemory + ((tileColumn + (tileRow << 5)) << 5));
    line = 0;
    do {
        packed     = 0;
        pixelIndex = 0;
        bitShift   = 0;
    loop_2:
        temp_r0 = *src;
        if ((u32) temp_r0 >= 0xC0U) {
            packed |= (temp_r0 - 0xB9) << bitShift;
        } else if (temp_r0 != 0) {
            packed |= (((u32) temp_r0 >> 5) + 1) << bitShift;
        }
        pixelIndex += 1;
        src += 1;
        bitShift += 4;
        if (pixelIndex < 8U) {
            goto loop_2;
        }
        line += 1;
        *dst = packed;
        dst  = (s32 *) ((u8 *) dst + 4);
        src += 0xF8;
    } while (line < 8U);
}
