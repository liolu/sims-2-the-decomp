/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

u8 *Mem_New(s32, s32, s32);
u8 *CActorSprite_CtorAlloc(u8 *, s32);
void CActorSprite_SetPaletteSlot(u8 *, s32);
void CActorSprite_SetResource(u8 *, void *);
void CActorSprite_SetPriority(u8 *, s32);
extern u8 data_02127798[];
extern u8 data_021277e0[];
extern u8 data_021277c8[];
extern u8 *gState;

/* Creates the icons of the client waiting room; one more player row for Moogoo Monkey cards. */
void CWirelessLobby_CreateClientSprites(CWirelessLobby *self) {
    u8 stackVars[0x3c];
    s32 *posPair;
    u8 *sprite;
    s32 x;
    s32 y;
    s32 k;

    *(s32 *) (stackVars + 0x1c) = 0xcf000;
    *(s32 *) (stackVars + 0x20) = 0x20000;
    posPair                     = (s32 *) (stackVars + 0x24);
    posPair[0]                  = 0xcf000;
    posPair[1]                  = 0x40000;
    posPair                     = (s32 *) (stackVars + 0x2c);
    posPair[0]                  = 0xcf000;
    posPair[1]                  = 0x60000;
    posPair                     = (s32 *) (stackVars + 0x34);
    posPair[0]                  = 0xcf000;
    posPair[1]                  = 0x80000;
    y                           = *(s32 *) (stackVars + 0x20);
    *(s32 *) (stackVars + 0x18) = y;
    *(s32 *) (stackVars + 0x0)  = y;
    sprite                      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->unk_4C = sprite;
    CActorSprite_SetPaletteSlot(self->unk_4C, 0);
    CActorSprite_SetResource(self->unk_4C, data_02127798);
    x                              = *(s32 *) (stackVars + 0x1c);
    *(s32 *) (self->unk_4C + 0x50) = x;
    *(s32 *) (self->unk_4C + 0x54) = *(s32 *) (stackVars + 0x0);
    CActorSprite_SetPriority(self->unk_4C, 1);
    *(s32 *) (stackVars + 0x4) = *(s32 *) (stackVars + 0x18);
    sprite                     = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->unk_50 = sprite;
    CActorSprite_SetPaletteSlot(self->unk_50, 3);
    CActorSprite_SetResource(self->unk_50, data_021277e0);
    *(s32 *) (self->unk_50 + 0x50) = x;
    *(s32 *) (self->unk_50 + 0x54) = *(s32 *) (stackVars + 0x4);
    CActorSprite_SetPriority(self->unk_50, 0);
    sprite                     = self->unk_50;
    *(u32 *) (sprite + 4)      = *(u32 *) (sprite + 4) | 0x10;
    *(s32 *) (stackVars + 0xc) = *(s32 *) (stackVars + 0x28);
    *(s32 *) (stackVars + 0x8) = *(s32 *) (stackVars + 0x24);
    sprite                     = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->unk_5C = sprite;
    CActorSprite_SetPaletteSlot(self->unk_5C, 0);
    CActorSprite_SetResource(self->unk_5C, data_021277c8);
    *(s32 *) (self->unk_5C + 0x50) = *(s32 *) (stackVars + 0x8);
    *(s32 *) (self->unk_5C + 0x54) = *(s32 *) (stackVars + 0xc);
    CActorSprite_SetPriority(self->unk_5C, 1);
    if (*(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x228) != 1) {
        return;
    }
    *(s32 *) (stackVars + 0x14) = *(s32 *) (stackVars + 0x30);
    *(s32 *) (stackVars + 0x10) = *(s32 *) (stackVars + 0x2c);
    sprite                      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->unk_6C = sprite;
    CActorSprite_SetPaletteSlot(self->unk_6C, 0);
    CActorSprite_SetResource(self->unk_6C, data_021277c8);
    *(s32 *) (self->unk_6C + 0x50) = *(s32 *) (stackVars + 0x10);
    *(s32 *) (self->unk_6C + 0x54) = *(s32 *) (stackVars + 0x14);
    CActorSprite_SetPriority(self->unk_6C, 1);
}
