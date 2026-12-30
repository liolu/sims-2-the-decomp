/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

extern u8 gBgLayers;
extern s32 gScreen;

/* Changes the priority (0 to 3, priority) of layer layer on the current screen. */
void Bg_SetPriority(s32 layer, s32 priority) {
    s32 temp_lr;
    u8 *temp_r4;
    u16 cur;
    s32 low;
    temp_lr                                             = layer * 0x74;
    temp_r4                                             = (u8 *) &gBgLayers + gScreen * 0x1D8 + 8;
    cur                                                 = *(u16 *) (temp_r4 + temp_lr);
    low                                                 = priority & 3;
    *(u16 *) (temp_r4 + temp_lr)                        = (u16) ((cur & ~3) | low);
    *(u16 *) ((gScreen << 12) + REG_BG0CNT + layer * 2) = *(u16 *) (temp_r4 + temp_lr);
}
