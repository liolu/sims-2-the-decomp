/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern "C" u8 CCollisionTranslateGeneric_vtable;
extern "C" u8 CCollisionTranslateCubeRot_vtable;

/* Constructor of a rotated cube collision shape: center (+4), half sizes (+0x18) and angles (+0x24) set to zero. */
extern "C" void CCollisionTranslateCubeRot_Ctor(CCollisionTranslateCubeRot *self) {
    volatile s32 tmp[12];
    s32 z;
    s32 z2;
    self->vtable    = (void *) &CCollisionTranslateGeneric_vtable;
    self->centerX   = 0;
    self->centerY   = 0;
    self->centerZ   = 0;
    self->unk_10    = 1;
    self->unk_11    = 0;
    self->unk_12    = 0;
    self->unk_14    = 0;
    tmp[5]          = 0;
    tmp[4]          = 0;
    tmp[3]          = 0;
    tmp[9]          = 0;
    self->centerX   = 0;
    z               = tmp[4];
    tmp[10]         = z;
    self->centerY   = z;
    z2              = tmp[5];
    tmp[11]         = z2;
    self->centerZ   = z2;
    self->vtable    = (void *) &CCollisionTranslateCubeRot_vtable;
    self->halfSizeX = 0;
    self->halfSizeY = 0;
    self->halfSizeZ = 0;
    tmp[0]          = 0;
    tmp[6]          = 0;
    self->angleX    = 0;
    tmp[1]          = 0;
    tmp[7]          = 0;
    self->angleY    = 0;
    tmp[2]          = 0;
    tmp[8]          = 0;
    self->angleZ    = 0;
}
