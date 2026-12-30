/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void CFailureController_ShowGrimCowboy(void *);
void CFailureController_ShowGrimCowboySand(void *);

/* 0x4C: the grim cowboy appears; 0x4D: its sand effect and the player disappearing; always returns 0. */
s32 CFailureController_OnMessage(void *self, s32 message) {
    switch (message) {
        case 0x4C:
            CFailureController_ShowGrimCowboy(self);
            break;
        case 0x4D:
            CFailureController_ShowGrimCowboySand(self);
            break;
        default:
            return 0;
    }
    return 0;
}
