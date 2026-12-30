/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

extern s16 data_02138810;
extern s16 data_02145a44;

/* Library function: turns the display off. */
void GX_DispOff(void) {
    s32 temp_ip;

    temp_ip              = *(s32 *) REG_DISPCNT;
    data_02138810        = 0;
    data_02145a44        = (s16) ((u32) (temp_ip & 0x30000) >> 0x10);
    *(s32 *) REG_DISPCNT = temp_ip & ~0x30000;
}
