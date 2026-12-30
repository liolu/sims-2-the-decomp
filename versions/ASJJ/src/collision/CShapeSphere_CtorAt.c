/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
extern u8 CShapeSphere_vtable;
extern u8 CShape_vtable;

/* Constructor of a collision sphere (type 0) placed directly at position center, with radius radius at +0x18. */
void CShapeSphere_CtorAt(CShapeSphere *self, u8 *center, s32 *radius) {
    volatile s32 fr[4];
    s32 t0;
    s32 t1;
    s32 t2;

    self->vtable  = &CShape_vtable;
    t0            = *(s32 *) center;
    fr[0]         = t0;
    self->centerX = t0;
    t1            = *(s32 *) (center + 4);
    fr[1]         = t1;
    self->centerY = t1;
    t2            = *(s32 *) (center + 8);
    fr[2]         = t2;
    self->centerZ = t2;
    self->id      = -1;
    self->solid   = 1;
    self->type    = -1;
    self->kind    = 0;
    self->sound   = 0;
    self->unk_16  = 0;
    self->vtable  = &CShapeSphere_vtable;
    self->radius  = *radius;
    self->type    = 0;
}
