/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"

typedef unsigned long long u64;
typedef unsigned int u32;
typedef unsigned short u16;
typedef int s32;
typedef volatile u64 vu64;
typedef volatile u16 vu16;
typedef s32 BOOL;
extern void OSi_EnterTimerCallback(u32 timerNo, void (*func)(void *), void *arg);
extern BOOL data_02145e18;
extern vu64 data_02145e1c;
extern void OSi_CountUpTick(void);

/* Library function: timer interrupt that increments the tick counter. */
void OSi_CountUpTick(void) {
    data_02145e1c++;

    if (data_02145e18) {
        (*(vu16 *) REG_TM0CNT_H) = 0;
        (*(vu16 *) REG_TM0CNT_L) = 0;
        (*(vu16 *) REG_TM0CNT_H) = 0xc1;
        data_02145e18            = 0;
    }

    OSi_EnterTimerCallback(0, (void (*)(void *)) OSi_CountUpTick, 0);
}
