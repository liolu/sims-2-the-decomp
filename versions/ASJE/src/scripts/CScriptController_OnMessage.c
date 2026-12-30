/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Returns 1 for messages 3 and 0x3E, to intercept them during the script, and 0 for the others. */
s32 CScriptController_OnMessage(s32 unused, s32 message) {
    switch (message) {
        case 0x3E:
            return 1;
        case 3:
            return 1;
        default:
            return 0;
    }
}
