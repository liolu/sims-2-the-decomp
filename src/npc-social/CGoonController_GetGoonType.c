/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

/* Returns the gang from the actor id: 0 aliens (0, 0x20-0x23), 1 robots (0x24-0x27), 2 bandits (0x1C-0x1F), 3
 * thugs (0x18-0x1B), 4 Xizzle, 5 other. */
s32 CGoonController_GetGoonType(CGoonController *self) {
    u16 actorId;

    actorId = self->actor->id;
    if ((actorId == 0) || ((u32) (u16) (actorId + 0xFFE0) <= 3U)) {
        return 0;
    }
    if (((u32) actorId >= 0x18U) && ((u32) actorId <= 0x1BU)) {
        return 3;
    }
    if (((u32) actorId >= 0x1CU) && ((u32) actorId <= 0x1FU)) {
        return 2;
    }
    if (((u32) actorId >= 0x24U) && ((u32) actorId <= 0x27U)) {
        return 1;
    }
    if (actorId == 1) {
        return 4;
    }
    return 5;
}
