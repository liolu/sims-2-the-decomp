/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"
extern s32 gScreen;

/* Displays layer layer of the current screen in DISPCNT. */
void Bg_ShowLayer(s32 layer) {
    u32 *p;
    enum {
        K = 0x100
    } k = K;
    p   = (u32 *) (REG_DISPCNT + (gScreen << 0xC));
    *p  = *p | (k << layer);
}
