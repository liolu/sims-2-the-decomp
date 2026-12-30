#include "m2c.h"

extern s32 gWhTimeout;

/* Sets the maximum number of wait loops for wireless operations (gWhTimeout) if timeout is positive; the game uses
 * 10000. */
void Wireless_SetTimeout(s32 timeout) {
    if (timeout > 0) {
        gWhTimeout = timeout;
    }
}
