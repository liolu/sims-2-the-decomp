/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "globals.h"
#include "m2c.h"

/* Constructor of a cube collision shape: vtable, center (+4) and half sizes (+0x18) set to zero. */
void CCollisionTranslateCube_Ctor(CCollisionTranslateCube *self) {
    volatile s32 sp[6];
    s32 t;

    self->vtable    = (u8 *) &CCollisionTranslateGeneric_vtable;
    self->centerX   = 0;
    self->centerY   = 0;
    self->centerZ   = 0;
    self->unk_10    = 1;
    self->unk_11    = 0;
    self->unk_12    = 0;
    self->unk_14    = 0;
    sp[2]           = 0;
    sp[1]           = 0;
    sp[0]           = 0;
    sp[3]           = 0;
    self->centerX   = 0;
    t               = sp[1];
    sp[4]           = t;
    self->centerY   = t;
    t               = sp[2];
    sp[5]           = t;
    self->centerZ   = t;
    self->vtable    = (u8 *) &CCollisionTranslateCube_vtable;
    self->halfSizeX = 0;
    self->halfSizeY = 0;
    self->halfSizeZ = 0;
}
