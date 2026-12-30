/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 CActorSprite_vtable;

void CActor_Ctor(u8 *);
void MIi_CpuClear16(u16, u8 *, s32);

/* Constructor of CActorSprite, identical to CActorSprite_Ctor: id = ID, no tiles or resource at first. */
u8 *CActorSprite_CtorAlloc(CActorSprite *self, s32 id) {
    volatile u16 z;
    CActor_Ctor(((u8 *) self));
    self->vtable       = &CActorSprite_vtable;
    self->scaleX       = 0;
    self->scaleY       = 0;
    self->scaleStepX   = 0;
    self->scaleStepY   = 0;
    self->posX         = 0;
    self->posY         = 0;
    self->spriteX      = 0;
    self->spriteY      = 0;
    self->offsetX      = 0;
    self->offsetY      = 0;
    self->offsetSpeedX = 0;
    self->offsetSpeedY = 0;
    self->classLevel   = 1;
    self->id           = (u16) id;
    z                  = 0;
    MIi_CpuClear16(z, (u8 *) &self->velocity.x, 0x40);
    self->scriptId  = 0xFFFF;
    self->tileStart = 0xFFFF;
    self->flags     = self->flags | 0x40009000;
    return ((u8 *) self);
}
