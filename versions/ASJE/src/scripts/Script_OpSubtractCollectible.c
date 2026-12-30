#include "game.h"
#include "m2c.h"
extern GameState *gState;

/* Script command 0x3F: subtracts p1 from the collected item counter p0 (bytes at State+0x24). */
void Script_OpSubtractCollectible(s32 context, void *params) {
    u8 r2             = M2C_FIELD(params, u8 *, 0);
    s32 r3            = (u8 *) &gState->player[12];
    *(s8 *) (r3 + r2) = *(u8 *) (r3 + r2) - M2C_FIELD(params, u8 *, 1);
}
