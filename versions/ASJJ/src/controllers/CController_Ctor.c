/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern M2C_UNK CController_vtable;

/* CController constructor: actor at +4, parameters at +8, parent at +0xC, type at +0x10, neither active nor
 * finished. */
void CController_Ctor(CController *self, void *initParams, s32 params) {
    self->vtable                           = &CController_vtable;
    self->active                           = 0;
    self->type                             = 0;
    self->unk_14                           = 0;
    self->finished                         = 0;
    self->flags                            = 0;
    self->actor                            = 0;
    self->parent                           = 0;
    self->params                           = 0;
    M2C_FIELD(((void *) self), s32 *, 8)   = params;
    M2C_FIELD(((void *) self), s32 *, 4)   = (s32) M2C_FIELD(initParams, s32 *, 0);
    M2C_FIELD(((void *) self), s32 *, 0xC) = (s32) M2C_FIELD(initParams, s32 *, 0xC);
}
