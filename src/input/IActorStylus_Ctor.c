/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActorSprite_Ctor();
extern M2C_UNK IActorStylus_vtable;

/* Constructor of IActorStylus, a stylus-sensitive sprite: no touch area (+0x74) and idle state (+0x88). */
void *IActorStylus_Ctor(IActorStylus *self) {
    CActorSprite_Ctor();
    self->vtable                = &IActorStylus_vtable;
    self->touchRegion           = 0;
    self->rot.y                 = 0;
    M2C_FIELD(self, s8 *, 0x8C) = 0;
    return self;
}
