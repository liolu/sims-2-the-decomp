/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

extern s32 gScreen;

/* Returns the VRAM address of tile index (32 bytes) of tile block block (0x4000) for the current screen. */
u8 *Bg_GetTileAddress(s32 block, s32 index) {
    return (u8 *) (HW_BG_VRAM + gScreen * 0x200000) + block * 0x4000 + ((index << 5) & ~1);
}
