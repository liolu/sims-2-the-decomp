/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void *Mem_New(s32, s32, s32);
void CActorSprite_Ctor(void *, u16);
void Mem_Set(void *, s32, s32);
void CActorSprite_SetPaletteSlot(void *, s32);
typedef struct {
    u8 x;
    u8 y;
} XY;
typedef struct {
    s32 x;
    s32 y;
} Vec;
extern XY gMooGooBetPositions[][4];
extern u8 CMooGooActor_vtable[];

/* Creates the hidden icon of bet betIndex (0 to 3) of monkey monkey; positions read from gMooGooBetPositions. */
void *CMooGooMonkey_CreateBetFruit(void *self, s32 monkey, u8 betIndex) {
    s32 scratchA[2];
    s32 scratchB[2];
    s32 posY;
    u8 *icon;
    s32 x;
    s32 y;

    icon = (u8 *) Mem_New(0xA4, 3, 4);
    if (icon != NULL) {
        CActorSprite_Ctor(icon, (u16) (betIndex + (monkey * 4 + 0xD)));
        *(void **) icon          = (void *) CMooGooActor_vtable;
        *(s32 *) (icon + 0x74)   = 0;
        *(s32 *) (icon + 0x78)   = 0;
        *(s32 *) (icon + 0x7C)   = 0;
        *(s32 *) (icon + 0x88)   = 0;
        *(s32 *) (icon + 0x8C)   = 0;
        *(void **) (icon + 0x90) = self;
        *(u8 *) (icon + 0x9C)    = 0;
        *(u8 *) (icon + 0x9D)    = 0;
        *(u8 *) (icon + 0x9E)    = 0;
        *(u8 *) (icon + 0x9F)    = 0;
        *(u8 *) (icon + 0xA0)    = 0;
        *(u8 *) (icon + 0xA1)    = 0;
        *(u8 *) (icon + 0xA2)    = 0;
        *(u8 *) (icon + 0xA3)    = 0;
        Mem_Set(icon + 0x80, 0, 8);
        *(s32 *) (icon + 4)   = *(s32 *) (icon + 4) & ~1;
        *(s16 *) (icon + 0xC) = 0x12;
    }
    *(u8 *) (icon + 0x87)  = betIndex;
    *(s32 *) (icon + 4)    = *(s32 *) (icon + 4) | 0x200000;
    *(s32 *) (icon + 0x14) = (*(s32 *) (icon + 0x14) & ~0xC00) | 0xC00;
    if (*(u8 *) (icon + 0x87) == 0) {
        CActorSprite_SetPaletteSlot(icon, 8);
    } else {
        CActorSprite_SetPaletteSlot(icon, 7);
    }
    y                         = (gMooGooBetPositions[monkey][betIndex].y + 16) << 12;
    x                         = (gMooGooBetPositions[monkey][betIndex].x + 8) << 12;
    ((Vec *) &scratchA[0])->y = y;
    ((Vec *) &scratchB[0])->y = y;
    ((Vec *) &scratchA[0])->x = x;
    ((Vec *) &scratchB[0])->x = x;
    *(s32 *) (icon + 0x50)    = x;
    posY                      = ((Vec *) &scratchB[0])->y;
    *(s32 *) (icon + 0x54)    = posY;
    return icon;
}
