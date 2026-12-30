/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern M2C_UNK CShapeSphere_vtable;
extern M2C_UNK CShape_vtable;
extern s32 gFxZero;

/* Constructor of a collision sphere (type 0): initializes the CShape base and the radius at +0x18. */
void CShapeSphere_Ctor(CShapeSphere *self) {
    self->vtable  = &CShape_vtable;
    self->centerX = 0;
    self->centerY = 0;
    self->centerZ = 0;
    self->id      = -1;
    self->solid   = 1;
    self->type    = -1;
    self->kind    = 0;
    self->sound   = 0;
    self->unk_16  = 0;
    self->vtable  = &CShapeSphere_vtable;
    self->radius  = (s32) gFxZero;
    self->type    = 0;
}
