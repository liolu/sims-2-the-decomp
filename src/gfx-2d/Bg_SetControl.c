/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

extern u8 gBgLayers;
extern s32 gScreen;

/* Sets the BGxCNT register of layer layer to control, computes its map and tile addresses and displays the layer. */
void Bg_SetControl(s32 layer, volatile u16 control, ...) {
    volatile u16 sp0;
    u8 *base;
    u8 *g;
    s32 off;
    s32 off2;
    s32 bit;
    s32 *r;

    sp0                                              = control;
    off                                              = layer * 0x74;
    base                                             = (u8 *) &gBgLayers + gScreen * 0x1D8 + 8;
    g                                                = (u8 *) REG_BG0CNT;
    *(u16 *) (base + off)                            = sp0;
    off2                                             = layer * 2;
    *(s32 *) (base + off + 0xC)                      = (gScreen << 0x15) + HW_BG_VRAM + (((u32) (sp0 << 0x13) >> 0x1B) << 0xB);
    bit                                              = 0x100;
    *(s32 *) (base + off + 0x8)                      = *(s32 *) (base + off + 0xC);
    *(s32 *) (base + off + 0x10)                     = (gScreen << 0x15) + HW_BG_VRAM + (((u32) (sp0 << 0x1B) >> 0x1D) << 0xE);
    ((u16 *) (REG_BG0CNT + (gScreen << 0xC)))[layer] = sp0;
    r                                                = (s32 *) (REG_DISPCNT + (gScreen << 0xC));
    *r                                               = *r | (bit << layer);
}
