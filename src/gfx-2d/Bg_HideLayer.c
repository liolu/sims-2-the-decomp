#include "m2c.h"
#include "nds_regs.h"
extern s32 gScreen;

/* Hides layer layer of the current screen in DISPCNT. */
void Bg_HideLayer(s32 layer) {
    s32 temp_r0;
    temp_r0                          = gScreen << 0xC;
    *(s32 *) (REG_DISPCNT + temp_r0) = (s32) (~(0x100 << layer) & *(s32 *) (REG_DISPCNT + temp_r0));
}
