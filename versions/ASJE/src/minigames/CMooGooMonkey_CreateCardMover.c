/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef unsigned char u8;

s32 CActorSprite_SetAnimation();
s32 CActorSprite_SetResource();
void CActorSprite_Ctor(u8 *, s32);
void Mem_Set(u8 *, s32, s32);
u8 *Mem_New(s32, s32, s32);
void CActorSprite_SetPaletteSlot(u8 *, s32);
extern u8 data_ov010_02152a5c[];
extern u16 data_ov010_02152af4;
extern u8 data_ov010_02152b00[];
extern u8 CMooGooActor_vtable[];
extern u8 CMooGooMonkey_UpdateCardMover[];

/* Creates the animated icon that takes the played cards and carries them under the monkeys (actor 1, palette 0xD),
 * kept at +0x1B4. */
u8 *CMooGooMonkey_CreateCardMover(u8 *self) {
    volatile s32 scratch[4];
    s32 posX;
    u8 *mover;

    mover = Mem_New(0xA4, 3, 4);
    if (mover != 0) {
        CActorSprite_Ctor(mover, 1);
        *(u8 **) (mover + 0)    = CMooGooActor_vtable;
        *(s32 *) (mover + 0x74) = 0;
        *(s32 *) (mover + 0x78) = 0;
        *(s32 *) (mover + 0x7C) = 0;
        *(s32 *) (mover + 0x88) = 0;
        *(s32 *) (mover + 0x8C) = 0;
        *(u8 **) (mover + 0x90) = self;
        mover[0x9C]             = 0;
        mover[0x9D]             = 0;
        mover[0x9E]             = 0;
        mover[0x9F]             = 0;
        mover[0xA0]             = 0;
        mover[0xA1]             = 0;
        mover[0xA2]             = 0;
        mover[0xA3]             = 0;
        Mem_Set(mover + 0x80, 0, 8);
        *(s32 *) (mover + 4)   = *(s32 *) (mover + 4) & ~1;
        *(s16 *) (mover + 0xC) = 0x12;
    }
    *(s32 *) (mover + 0x14) = *(s32 *) (mover + 0x14) & ~0xC00;
    mover[0x9C]             = 6;
    CActorSprite_SetPaletteSlot(mover, 0xD);
    scratch[1]              = 0x81000;
    scratch[3]              = 0x81000;
    posX                    = (data_ov010_02152b00[mover[0x9C]] + 8) << 0xC;
    scratch[0]              = posX;
    scratch[2]              = posX;
    *(s32 *) (mover + 0x50) = posX;
    *(s32 *) (mover + 0x54) = scratch[3];
    CActorSprite_SetResource(mover, data_ov010_02152a5c);
    CActorSprite_SetAnimation(mover, data_ov010_02152a5c, data_ov010_02152af4, 0);
    *(s32 *) (mover + 4)    = *(s32 *) (mover + 4) | 0x200010;
    *(u8 **) (mover + 0x78) = CMooGooMonkey_UpdateCardMover;
    return mover;
}
