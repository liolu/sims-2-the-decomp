/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern "C" void *CActor_Ctor(void *);
extern "C" void MIi_CpuClear16(u16, s32, s32);
extern "C" u8 CActorSprite_vtable;

/* Constructor of CActorSprite called by derived classes: id = ID, no tiles or resource at first. */
extern "C" void *CActorSprite_Ctor(u8 *self, u32 id) {
    s32 zero;
    volatile u16 sp0;

    CActor_Ctor(self);
    ((CActor *) self)->vtable = (void *) &CActorSprite_vtable;
    zero                      = 0;
    *(s32 *) (self + 0x30)    = zero;
    *(s32 *) (self + 0x34)    = zero;
    *(s32 *) (self + 0x38)    = zero;
    *(s32 *) (self + 0x3C)    = zero;
    *(s32 *) (self + 0x50)    = zero;
    *(s32 *) (self + 0x54)    = zero;
    *(s32 *) (self + 0x58)    = zero;
    *(s32 *) (self + 0x5C)    = zero;
    *(s32 *) (self + 0x60)    = zero;
    *(s32 *) (self + 0x64)    = zero;
    *(s32 *) (self + 0x68)    = zero;
    *(s32 *) (self + 0x6C)    = zero;
    *(u16 *) (self + 0xE)     = 1;
    ((CActor *) self)->id     = (u16) id;
    sp0                       = (u16) zero;
    MIi_CpuClear16(sp0, (s32) ((u8 *) &((CActor *) self)->velocity.x), 0x40);
    *(u16 *) (self + 0x24)   = 0xFFFF;
    *(u16 *) (self + 0x46)   = 0xFFFF;
    ((CActor *) self)->flags = (u32) ((CActor *) self)->flags | 0x40009000;
    return self;
}
