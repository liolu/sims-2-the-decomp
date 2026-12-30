/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* func_020f6634 from projets/sims-2-the/src/donor/func_020f6634.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned short u16;
typedef volatile u16 vu16;
typedef unsigned int u32;
typedef volatile u32 vu32;
extern void GX_Init(void);
extern int data_02138814;
extern u16 data_02145a40;
extern void GX_InitGXState(void);
extern int OS_GetLockID(void);
extern void OS_Terminate(void);
extern void MI_DmaFill32(u32 channel, void *destination, u32 value, u32 size);
extern void MIi_CpuClear32(u32 value, void *destination, u32 size);

/* Library function: initializes the graphics hardware. */
void GX_Init(void) {
    (*(vu16 *) REG_POWCNT1) |= 0x8000;
    (*(vu16 *) REG_POWCNT1) = ((*(vu16 *) REG_POWCNT1) & ~0x20e) | 0x20e;
    (*(vu16 *) REG_POWCNT1) |= 1;
    GX_InitGXState();
    if (!data_02145a40) {
        do {
            int lock = OS_GetLockID();
            if (lock == -3) {
                OS_Terminate();
            }
            data_02145a40 = lock;
        } while (!data_02145a40);
    }
    (*(vu16 *) REG_DISPSTAT) = 0;
    (*(vu32 *) REG_DISPCNT)  = 0;
    if (data_02138814 != -1) {
        MI_DmaFill32(data_02138814, (void *) REG_BG0CNT, 0, 96);
        *(vu16 *) REG_MASTER_BRIGHT = 0;
        MI_DmaFill32(data_02138814, (void *) REG_DISPCNT_SUB, 0, 112);
    } else {
        volatile u32 main_zero = 0;
        MIi_CpuClear32(main_zero, (void *) REG_BG0CNT, 96);
        *(vu16 *) REG_MASTER_BRIGHT = 0;
        {
            volatile u32 sub_zero = 0;
            MIi_CpuClear32(sub_zero, (void *) REG_DISPCNT_SUB, 112);
        }
    }
    *(vu16 *) 0x04000020 = 256;
    *(vu16 *) 0x04000026 = 256;
    *(vu16 *) 0x04000030 = 256;
    *(vu16 *) 0x04000036 = 256;
    *(vu16 *) 0x04001020 = 256;
    *(vu16 *) 0x04001026 = 256;
    *(vu16 *) 0x04001030 = 256;
    *(vu16 *) 0x04001036 = 256;
}
