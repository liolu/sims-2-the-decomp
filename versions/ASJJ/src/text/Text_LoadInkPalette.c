/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct OSOwnerInfo {
    u8 language;
    u8 favoriteColour;
    u8 month;
    u8 day;
    u16 nickName[11];
    u16 nickNameLength;
    u16 comment[26];
    u16 commentLength;
} OSOwnerInfo;

void OS_GetOwnerInfo(OSOwnerInfo *info);
void Palette_LoadObjFileAt(s32 resource, s32 offset, s32 index, s32 count);
void Palette_LoadBgFileAt(s32 resource, s32 offset, s32 index, s32 count);
s32 Palette_AddFadeSequence(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5, s32 arg6, s32 arg7);

/* Loads text ink inkColor (file 0xD2C) at colour slot+1, into the sprite palette if toSprites; 0x1D = the console
 * favourite colour. */
void Text_LoadInkPalette(s32 inkColor, s32 slot, s32 toSprites) {
    OSOwnerInfo info;
    s32 colorCount;
    s32 hasExtra;
    s32 isAnimated;
    s32 p;

    hasExtra   = 0;
    isAnimated = 0;
    if (inkColor >= 0x20 && inkColor < 0x26) {
        colorCount = 3;
        inkColor   = (inkColor - 0x20) * colorCount + 0x80;
    } else {
        inkColor += 0x10;
        if (inkColor == 0x2d) {
            OS_GetOwnerInfo(&info);
            inkColor = info.favoriteColour + 0x10;
        } else if (inkColor >= 0x26 && inkColor < 0x2d) {
            inkColor -= 0x26;
            isAnimated = 1;
        }
        colorCount = 1;
        hasExtra   = colorCount;
    }
    if (toSprites != 0) {
        p = slot + 1;
        Palette_LoadObjFileAt(0xd2c, inkColor << 1, p, colorCount);
        if (hasExtra) {
            Palette_LoadObjFileAt(0xd2c, 0x1fe, slot + 2, 1);
        }
    } else {
        p = slot + 1;
        Palette_LoadBgFileAt(0xd2c, inkColor << 1, p, colorCount);
        if (hasExtra) {
            Palette_LoadBgFileAt(0xd2c, 0x1fe, slot + 2, 1);
        }
    }
    if (isAnimated) {
        Palette_AddFadeSequence(p, 1, 10, 0, (toSprites == 1 ? 4 : 0) | 0x19, 0xd2c, (inkColor - 0x10) << 1, 2);
    }
}
