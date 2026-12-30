/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern u8 CShape_vtable[];
extern u8 CShapeCubeRot_vtable[];

/* Constructor of an oriented collision cube (type 4): half sizes at +0x18 and rotation at +0x24. */
void CShapeCubeRot_Ctor(CShapeCubeRot *self) {
    volatile s32 fr[6];
    *(u32 *) ((u8 *) self) = (u32) CShape_vtable;
    self->centerX          = 0;
    self->centerY          = 0;
    self->centerZ          = 0;
    self->id               = -1;
    self->solid            = 1;
    self->type             = -1;
    self->kind             = 0;
    self->sound            = 0;
    self->unk_16           = 0;
    *(u32 *) ((u8 *) self) = (u32) CShapeCubeRot_vtable;
    self->halfSizeX        = 0;
    self->halfSizeY        = 0;
    self->halfSizeZ        = 0;
    fr[0]                  = 0;
    fr[3]                  = 0;
    self->angleX           = 0;
    fr[1]                  = 0;
    fr[4]                  = 0;
    self->angleY           = 0;
    fr[2]                  = 0;
    fr[5]                  = 0;
    self->angleZ           = 0;
    self->type             = 4;
}
