/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"
M2C_UNK Bg_ResetLayer(s32);
extern s32 gScreen;

/* Resets and hides the four layers of the current screen; called when almost every menu closes. */
void Bg_ResetAllLayers(void) {
    s32 temp_r0;
    s32 var_r4;
    s32 temp_r2;
    var_r4 = 0;
    do {
        Bg_ResetLayer(var_r4);
        temp_r0 = gScreen << 0xC;
        temp_r2 = ~(0x100 << var_r4);
        var_r4 += 1;
        *(s32 *) (REG_DISPCNT + temp_r0) = (s32) (temp_r2 & *(s32 *) (REG_DISPCNT + temp_r0));
    } while (var_r4 < 4);
}
