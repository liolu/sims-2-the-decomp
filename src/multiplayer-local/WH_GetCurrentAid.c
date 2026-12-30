#include "globals.h"
#include "m2c.h"

/* Returns this console's number in the wireless game (u16 at 0x0214016c): 0 for the host, 1 and up for the guests. */
u16 WH_GetCurrentAid(void) {
    return data_0214016c;
}
