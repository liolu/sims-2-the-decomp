#include "m2c.h"
#include "nds_regs.h"

extern s32 gScreen;

/* Returns the VRAM address of tile block block (0x4000 bytes each) of the current screen. */
s32 Bg_GetTileBlockAddress(s32 block) {
    return (gScreen << 0x15) + HW_BG_VRAM + (block << 0xE);
}
