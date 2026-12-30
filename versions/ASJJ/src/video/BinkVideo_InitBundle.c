/* compiler: 1.2/sp3 */
#include "m2c.h"

extern M2C_UNK data_021288c0;

/* Prepares a decoder read buffer: address, count bit width derived from the width, bits per value and sign offset
 * value. */
void BinkVideo_InitBundle(s32 buffer, void *bundle, s32 minCount, u32 width, s32 valueBits, s32 perBlock, s32 isSigned) {
    u32 maxCount;
    u8 countBits;

    maxCount = ((width >> 3) * perBlock) + (minCount - 1);
    if (maxCount <= 0x80U) {
        countBits = *((u8 *) &data_021288c0 + maxCount);
    } else if (maxCount >= 0x800U) {
        if (maxCount >= 0x2000U) {
            if (maxCount >= 0x4000U) {
                countBits = 0xF;
            } else {
                countBits = 0xE;
            }
        } else if (maxCount >= 0x1000U) {
            countBits = 0xD;
        } else {
            countBits = 0xC;
        }
    } else if (maxCount >= 0x200U) {
        if (maxCount >= 0x400U) {
            countBits = 0xB;
        } else {
            countBits = 0xA;
        }
    } else if (maxCount >= 0x100U) {
        countBits = 9;
    } else {
        countBits = 8;
    }
    *(s32 *) ((u8 *) bundle + 0x28) = (s32) countBits;
    *(s32 *) ((u8 *) bundle + 0)    = 0;
    *(s32 *) ((u8 *) bundle + 4)    = 0;
    *(s32 *) ((u8 *) bundle + 8)    = valueBits;
    if (isSigned != 0) {
        *(s32 *) ((u8 *) bundle + 0xC) = (s32) (1 << (valueBits - 1));
    } else {
        *(s32 *) ((u8 *) bundle + 0xC) = 0;
    }
    *(s32 *) ((u8 *) bundle + 0x2C) = buffer;
}
