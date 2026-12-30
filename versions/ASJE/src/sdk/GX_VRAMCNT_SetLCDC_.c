/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"

typedef unsigned int u32;
typedef unsigned char u8;
typedef volatile u8 vu8;

/* Library function: writes the VRAM control registers to put banks in LCDC mode. */
void GX_VRAMCNT_SetLCDC_(u32 lcdc) {
    if (lcdc & 0x001) {
        (*(vu8 *) REG_VRAMCNT_A) = 0x80;
    }
    if (lcdc & 0x002) {
        (*(vu8 *) REG_VRAMCNT_B) = 0x80;
    }
    if (lcdc & 0x004) {
        (*(vu8 *) REG_VRAMCNT_C) = 0x80;
    }
    if (lcdc & 0x008) {
        (*(vu8 *) REG_VRAMCNT_D) = 0x80;
    }
    if (lcdc & 0x010) {
        (*(vu8 *) REG_VRAMCNT_E) = 0x80;
    }
    if (lcdc & 0x020) {
        (*(vu8 *) REG_VRAMCNT_F) = 0x80;
    }
    if (lcdc & 0x040) {
        (*(vu8 *) REG_VRAMCNT_G) = 0x80;
    }
    if (lcdc & 0x080) {
        (*(vu8 *) REG_VRAMCNT_H) = 0x80;
    }
    if (lcdc & 0x100) {
        (*(vu8 *) REG_VRAMCNT_I) = 0x80;
    }
}
