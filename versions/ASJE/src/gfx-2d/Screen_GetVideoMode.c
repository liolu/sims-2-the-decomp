/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"
extern s32 gScreen;

/* Returns the video mode (0 to 7) read from the current screen's DISPCNT. */
u16 Screen_GetVideoMode(void) {
    return (u16) (*(volatile u32 *) (REG_DISPCNT + (gScreen << 12)) & 7);
}
