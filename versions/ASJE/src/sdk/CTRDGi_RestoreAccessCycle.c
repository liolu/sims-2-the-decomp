/* compiler: 2.0/sp1p5 -O4,p -lang c99 -ipa file -inline on,noauto */
#include "nds_regs.h"

typedef unsigned short u16;
typedef int s32;
typedef volatile u16 vu16;
typedef struct UnkCtrdgCycles {
    s32 unk_00;
    s32 unk_04;
} UnkCtrdgCycles;
extern void CTRDGi_RestoreAccessCycle(const UnkCtrdgCycles *cycles);

/* Library function: restores the cartridge access timing saved in cycles. */
void CTRDGi_RestoreAccessCycle(const UnkCtrdgCycles *cycles) {
    (*(vu16 *) REG_EXMEMCNT) = (u16) ((cycles->unk_00 << 2) | ((*(vu16 *) REG_EXMEMCNT) & ~0xC));
    (*(vu16 *) REG_EXMEMCNT) = (u16) ((cycles->unk_04 << 4) | ((*(vu16 *) REG_EXMEMCNT) & ~0x10));
}
