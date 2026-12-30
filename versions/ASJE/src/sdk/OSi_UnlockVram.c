/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */

typedef unsigned int u32;
typedef unsigned short u16;
typedef int s32;
extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);
extern u32 data_021461ec;
extern u16 data_021461f0[9];
u32 OsCountZeroBits(register u32 value);

/* Library function: releases the lock of VRAM banks. */
void OSi_UnlockVram(u32 bank, u16 lockID) {
    u32 mask;
    u32 enabled = OS_DisableInterrupts();

    mask = bank & data_021461ec & 0x1ff;

    while (1) {
        s32 i = 31 - OsCountZeroBits(mask);
        if (i < 0) {
            break;
        }
        mask &= ~(1 << i);
        if (data_021461f0[i] == lockID) {
            data_021461f0[i] = 0;
            data_021461ec &= ~(1 << i);
        }
    }
    OS_RestoreInterrupts(enabled);
}
