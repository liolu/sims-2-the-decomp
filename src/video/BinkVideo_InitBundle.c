/* compiler: 1.2/sp3 */
#include "globals.h"

typedef struct Func020e3aecObj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10[0x18];
    s32 unk_28;
    s32 unk_2C;
} Func020e3aecObj;

/* Prepares a decoder read buffer: address, count bit width derived from the width, bits per value and sign offset
 * value. */
void BinkVideo_InitBundle(s32 buffer, void *bundle, s32 minCount, u32 width, s32 valueBits, s32 perBlock, s32 isSigned) {
    Func020e3aecObj *obj = bundle;
    u32 maxCount;
    u8 countBits;

    maxCount = ((width >> 3) * perBlock) + (minCount - 1);
    if (maxCount <= 0x80U) {
        countBits = *((u8 *) &data_02128dc0 + maxCount);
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
    obj->unk_28 = (s32) countBits;
    obj->unk_00 = 0;
    obj->unk_04 = 0;
    obj->unk_08 = valueBits;
    if (isSigned != 0) {
        obj->unk_0C = (s32) (1 << (valueBits - 1));
    } else {
        obj->unk_0C = 0;
    }
    obj->unk_2C = buffer;
}
