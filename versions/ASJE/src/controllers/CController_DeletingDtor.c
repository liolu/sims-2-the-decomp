/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Delete(void *);
extern M2C_UNK CController_vtable;

/* CController deleting destructor: calls the end callback, then frees the controller's memory. */
void *CController_DeletingDtor(CController *self) {
    M2C_UNK (*temp_r1)(s32);
    void *params;

    self->vtable = &CController_vtable;
    params       = self->params;
    if (params != NULL) {
        temp_r1 = M2C_FIELD(params, M2C_UNK(**)(s32), 8);
        if (temp_r1 != NULL) {
            temp_r1(M2C_FIELD(params, s32 *, 4));
        }
    }
    Mem_Delete(self);
    return self;
}
