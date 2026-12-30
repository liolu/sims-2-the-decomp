/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"

typedef unsigned short u16;
typedef unsigned char u8;
typedef int s32;
typedef volatile u8 vu8;
extern u16 data_02145a40;
extern void OSi_UnlockVram(u16 bank, u16 lockId);

/* Library function: disables a VRAM bank assigned to some use. */
s32 disableBankForX_(u16 *bank) {
    s32 vram = *bank;
    *bank    = 0;

    if (vram & 0x001) {
        (*(vu8 *) REG_VRAMCNT_A) = 0;
    }
    if (vram & 0x002) {
        (*(vu8 *) REG_VRAMCNT_B) = 0;
    }
    if (vram & 0x004) {
        (*(vu8 *) REG_VRAMCNT_C) = 0;
    }
    if (vram & 0x008) {
        (*(vu8 *) REG_VRAMCNT_D) = 0;
    }
    if (vram & 0x010) {
        (*(vu8 *) REG_VRAMCNT_E) = 0;
    }
    if (vram & 0x020) {
        (*(vu8 *) REG_VRAMCNT_F) = 0;
    }
    if (vram & 0x040) {
        (*(vu8 *) REG_VRAMCNT_G) = 0;
    }
    if (vram & 0x080) {
        (*(vu8 *) REG_VRAMCNT_H) = 0;
    }
    if (vram & 0x100) {
        (*(vu8 *) REG_VRAMCNT_I) = 0;
    }
    OSi_UnlockVram((u16) vram, data_02145a40);
    return vram;
}
