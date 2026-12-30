/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern M2C_UNK CShapeCube_vtable;
extern M2C_UNK CShape_vtable;

/* Constructor of an axis-aligned collision cube (type 5) with its half sizes at +0x18. */
void CShapeCube_Ctor(CShapeCube *self) {
    self->vtable    = &CShape_vtable;
    self->centerX   = 0;
    self->centerY   = 0;
    self->centerZ   = 0;
    self->id        = -1;
    self->solid     = 1;
    self->type      = -1;
    self->kind      = 0;
    self->sound     = 0;
    self->unk_16    = 0;
    self->vtable    = &CShapeCube_vtable;
    self->halfSizeX = 0;
    self->halfSizeY = 0;
    self->halfSizeZ = 0;
    self->type      = 5;
}
