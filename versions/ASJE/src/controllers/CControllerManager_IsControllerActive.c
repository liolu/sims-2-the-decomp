/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef unsigned char u8;

u16 CControllerManager_GetControllerStatus();

/* Finds a controller by type and returns its active flag (+0x15), or 0 if absent. */
u8 CControllerManager_IsControllerActive(void) {
    volatile u16 t[4];
    u16 lo;
    u16 hi;
    u8 ret;
    u32 v;

    v    = CControllerManager_GetControllerStatus();
    t[0] = (u16) v;
    lo   = t[0];
    t[1] = (u16) (v >> 16);
    t[2] = lo;
    hi   = t[1];
    ret  = *((u8 *) &t[2] + 1);
    t[3] = hi;
    return ret;
}
