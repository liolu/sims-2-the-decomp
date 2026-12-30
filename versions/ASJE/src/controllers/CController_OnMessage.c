#include "m2c.h"

/* Default reaction to a message, shared by many controllers: does nothing and returns 0. */
s32 CController_OnMessage(void) {
    return 0;
}
