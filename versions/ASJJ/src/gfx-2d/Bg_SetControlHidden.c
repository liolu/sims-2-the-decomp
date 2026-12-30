/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"
typedef struct {
    volatile u16 v;
} S16;
extern u8 gBgLayers;
extern s32 gScreen;

/* Sets the control register of layer layer and its map and tile addresses, without displaying it. */
void Bg_SetControlHidden(s32 layer, S16 control) {
    s32 layerOffset;
    u8 *screenLayers;
    u8 *state;

    layerOffset                           = layer * 0x74;
    screenLayers                          = (u8 *) ((gScreen * 0x1D8) + (s32) &gBgLayers + 8);
    state                                 = screenLayers + layerOffset;
    *(u16 *) (screenLayers + layerOffset) = control.v;
    *(s32 *) (state + 0xC)  = (s32) ((gScreen << 0x15) + HW_BG_VRAM + (((u32) (control.v << 0x13) >> 0x1B) << 0xB));
    *(s32 *) (state + 8)    = *(s32 *) (state + 0xC);
    *(s32 *) (state + 0x10) = (s32) ((gScreen << 0x15) + HW_BG_VRAM + (((u32) (control.v << 0x1B) >> 0x1D) << 0xE));
    *(u16 *) ((gScreen << 0xC) + REG_BG0CNT + (layer * 2)) = control.v;
}
