/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 CActorSprite_vtable;

void CActor_Ctor(u8 *);
void MIi_CpuClear16(u16, u8 *, s32);

/* Constructor of CActorSprite, identical to CActorSprite_Ctor: id = ID, no tiles or resource at first. */
u8 *CActorSprite_CtorAlloc(u8 *self, s32 id) {
    volatile u16 z;
    CActor_Ctor(self);
    ((CActor *) self)->vtable = &CActorSprite_vtable;
    *(s32 *) (self + 0x30)    = 0;
    *(s32 *) (self + 0x34)    = 0;
    *(s32 *) (self + 0x38)    = 0;
    *(s32 *) (self + 0x3C)    = 0;
    *(s32 *) (self + 0x50)    = 0;
    *(s32 *) (self + 0x54)    = 0;
    *(s32 *) (self + 0x58)    = 0;
    *(s32 *) (self + 0x5C)    = 0;
    *(s32 *) (self + 0x60)    = 0;
    *(s32 *) (self + 0x64)    = 0;
    *(s32 *) (self + 0x68)    = 0;
    *(s32 *) (self + 0x6C)    = 0;
    *(u16 *) (self + 0xE)     = 1;
    ((CActor *) self)->id     = (u16) id;
    z                         = 0;
    MIi_CpuClear16(z, (u8 *) &((CActor *) self)->velocity.x, 0x40);
    *(u16 *) (self + 0x24)   = 0xFFFF;
    *(u16 *) (self + 0x46)   = 0xFFFF;
    ((CActor *) self)->flags = ((CActor *) self)->flags | 0x40009000;
    return self;
}
