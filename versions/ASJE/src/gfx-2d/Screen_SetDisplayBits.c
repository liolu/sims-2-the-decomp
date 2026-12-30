/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u32 gScreen;

/* Sets the arg0 bits in the current screen's DISPCNT register. */
void Screen_SetDisplayBits(u32 arg0) {
    u32 *dispcnt = (u32 *) ((gScreen << 12) + 0x4000000);
    arg0 |= *dispcnt;
    *dispcnt = arg0;
}
