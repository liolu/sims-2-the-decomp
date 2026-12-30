/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

u8 *Mem_New(s32, s32, s32);
u8 *CActorSprite_CtorAlloc(u8 *, s32);
void CActorSprite_SetPaletteSlot(u8 *, s32);
void CActorSprite_SetResource(u8 *, void *);
void CActorSprite_SetPriority(u8 *, s32);
s32 Text_DrawLine(s32, s32, s32, s32, s32);
s32 Text_GetString(s32);
extern u8 data_021278a4[];
extern u8 data_021278ac[];
extern u8 gTradingTexts[];
extern u8 data_021278ec[];
extern u8 data_021278fc[];

/* Shows step 0: two buttons, "Music"(0x7FF) and"Art" (0x7FE), to choose what to give. */
void CTradingGame_StartChooseType(CTradingGame *self) {
    u8 stackVars[0x54];
    s32 textTile;
    s32 nextTile;
    s32 *posPair;
    u8 *sprite;
    s32 x;
    s32 y;

    textTile                    = Text_DrawLine(1, 0x7f, 0xc, Text_GetString(0x7ea), 1);
    *(s32 *) (stackVars + 0x30) = 0xcf000;
    *(s32 *) (stackVars + 0x34) = 0x20000;
    posPair                     = (s32 *) (stackVars + 0x38);
    posPair[0]                  = 0xcf000;
    posPair[1]                  = 0x40000;
    posPair                     = (s32 *) (stackVars + 0x40);
    posPair[0]                  = 0xcf000;
    posPair[1]                  = 0x60000;
    posPair                     = (s32 *) (stackVars + 0x48);
    posPair[0]                  = 0xcf000;
    posPair[1]                  = 0x80000;
    y                           = *(s32 *) (stackVars + 0x34);
    *(s32 *) (stackVars + 0x24) = y;
    *(s32 *) (stackVars + 0x0)  = y;
    sprite                      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->unk_40 = sprite;
    CActorSprite_SetPaletteSlot(self->unk_40, 0);
    CActorSprite_SetResource(self->unk_40, gTradingTexts);
    x                              = *(s32 *) (stackVars + 0x30);
    *(s32 *) (self->unk_40 + 0x50) = x;
    *(s32 *) (self->unk_40 + 0x54) = *(s32 *) (stackVars + 0x0);
    CActorSprite_SetPriority(self->unk_40, 2);
    *(s32 *) (stackVars + 0x4) = *(s32 *) (stackVars + 0x24);
    sprite                     = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->unk_44 = sprite;
    CActorSprite_SetPaletteSlot(self->unk_44, 3);
    CActorSprite_SetResource(self->unk_44, data_021278a4);
    *(s32 *) (self->unk_44 + 0x50) = x;
    *(s32 *) (self->unk_44 + 0x54) = *(s32 *) (stackVars + 0x4);
    CActorSprite_SetPriority(self->unk_44, 1);
    *(s32 *) (stackVars + 0x8) = *(s32 *) (stackVars + 0x24);
    sprite                     = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->unk_48 = sprite;
    CActorSprite_SetPaletteSlot(self->unk_48, 1);
    CActorSprite_SetResource(self->unk_48, data_021278ec);
    *(s32 *) (self->unk_48 + 0x50) = x;
    *(s32 *) (self->unk_48 + 0x54) = *(s32 *) (stackVars + 0x8);
    CActorSprite_SetPriority(self->unk_48, 1);
    sprite                      = self->unk_48;
    *(u32 *) (sprite + 4)       = *(u32 *) (sprite + 4) & ~1;
    nextTile                    = Text_DrawLine(textTile, 0x2f, 0x32, Text_GetString(0x7ff), 0);
    y                           = *(s32 *) (stackVars + 0x3c);
    x                           = *(s32 *) (stackVars + 0x38);
    *(s32 *) (stackVars + 0x28) = y;
    *(s32 *) (stackVars + 0x10) = y;
    *(s32 *) (stackVars + 0x2c) = x;
    *(s32 *) (stackVars + 0xc)  = x;
    sprite                      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->unk_4C = sprite;
    CActorSprite_SetPaletteSlot(self->unk_4C, 0);
    CActorSprite_SetResource(self->unk_4C, gTradingTexts);
    *(s32 *) (self->unk_4C + 0x50) = *(s32 *) (stackVars + 0xc);
    *(s32 *) (self->unk_4C + 0x54) = *(s32 *) (stackVars + 0x10);
    CActorSprite_SetPriority(self->unk_4C, 2);
    *(s32 *) (stackVars + 0x18) = *(s32 *) (stackVars + 0x28);
    *(s32 *) (stackVars + 0x14) = *(s32 *) (stackVars + 0x2c);
    sprite                      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->unk_50 = sprite;
    CActorSprite_SetPaletteSlot(self->unk_50, 3);
    CActorSprite_SetResource(self->unk_50, data_021278fc);
    *(s32 *) (self->unk_50 + 0x50) = *(s32 *) (stackVars + 0x14);
    *(s32 *) (self->unk_50 + 0x54) = *(s32 *) (stackVars + 0x18);
    CActorSprite_SetPriority(self->unk_50, 1);
    *(s32 *) (stackVars + 0x20) = *(s32 *) (stackVars + 0x28);
    *(s32 *) (stackVars + 0x1c) = *(s32 *) (stackVars + 0x2c);
    sprite                      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->unk_54 = sprite;
    CActorSprite_SetPaletteSlot(self->unk_54, 1);
    CActorSprite_SetResource(self->unk_54, data_021278ac);
    *(s32 *) (self->unk_54 + 0x50) = *(s32 *) (stackVars + 0x1c);
    *(s32 *) (self->unk_54 + 0x54) = *(s32 *) (stackVars + 0x20);
    CActorSprite_SetPriority(self->unk_54, 1);
    sprite                = self->unk_54;
    *(u32 *) (sprite + 4) = *(u32 *) (sprite + 4) & ~1;
    Text_DrawLine(nextTile, 0x2f, 0x52, Text_GetString(0x7fe), 0);
}
