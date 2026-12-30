/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"
extern s32 gScreen;

/* Returns 1 if layer layer is displayed on the current screen. */
s32 Bg_IsLayerVisible(s32 layer) {
    if ((0x100 << layer) & *(volatile u32 *) (REG_DISPCNT + (gScreen << 12))) {
        return 1;
    }
    return 0;
}
