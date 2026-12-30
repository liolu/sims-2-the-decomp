/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Tells whether action action can be used: 0 for plain messages (2 "impossible", 0x3A detector full, 0x3B furnace
 * full, 0x3C no bar), else 1. */
s32 IInteractable_IsActionEnabled(u8 *self, s32 action) {
    s32 actionId;

    actionId = self[action + 0x10];
    switch (actionId) {
        case 2:
        case 0x3A:
        case 0x3B:
        case 0x3C:
            return 0;
        default:
            return 1;
    }
}
