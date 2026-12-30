#include "m2c.h"

/* Ignores every message and always returns 0: the real reactions are in the controllers added depending on the
 * NPC. */
u32 CNPCController_OnMessage(u32 self, u32 message) {
    switch (message) {
        case 4:
            return 0;
        default:
            return 0;
    }
}
