/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "globals.h"
#include "m2c.h"

/* Constructor of a sphere collision shape: vtable, center (+4) and radius (+0x18) set to zero. */
void CCollisionTranslateSphere_Ctor(CCollisionTranslateSphere *self) {
    volatile s32 t[6];
    s32 a;
    s32 b;

    self->vtable  = &CCollisionTranslateGeneric_vtable;
    self->centerX = 0;
    self->centerY = 0;
    self->centerZ = 0;
    self->unk_10  = 1;
    self->unk_11  = 0;
    self->unk_12  = 0;
    self->unk_14  = 0;
    t[2]          = 0;
    t[1]          = 0;
    t[0]          = 0;
    t[3]          = 0;
    self->centerX = 0;
    a             = t[1];
    t[4]          = a;
    self->centerY = a;
    b             = t[2];
    t[5]          = b;
    self->centerZ = b;
    self->vtable  = &CCollisionTranslateSphere_vtable;
    self->radius  = 0;
    self->unk_1C  = 0;
    self->unk_20  = 0;
}
