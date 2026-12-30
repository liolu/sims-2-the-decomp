/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
M2C_UNK ControllerParams_Copy(void *);

/* Configures the follow controller (type 2): copies the followed actor (+0x10) and the distance to keep (+0x14). */
void CFollowController_SetParams(CFollowController *self, void *params) {
    volatile s32 tmp;
    s32 v;
    ControllerParams_Copy((u8 *) self + 0x18);
    self->followTarget   = M2C_FIELD(params, s32 *, 0x10);
    v                    = M2C_FIELD(params, s32 *, 0x14);
    tmp                  = v;
    self->followDistance = v;
}
