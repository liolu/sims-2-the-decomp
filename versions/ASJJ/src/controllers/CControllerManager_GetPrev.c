#include "m2c.h"

/* Base version that always returns 0: this manager gives no previous node. */
s32 CControllerManager_GetPrev(void) {
    return 0;
}
