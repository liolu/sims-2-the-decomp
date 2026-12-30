/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern M2C_UNK CController_vtable;

/* CController base destructor: calls the end callback of the parameters (+8) with its data (+4). */
void *CController_BaseDtor(CController *self) {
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
    return self;
}
