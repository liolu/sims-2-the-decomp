/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* PM_GoSleepMode from https://github.com/sturmds/advance-wars-dual-strike-decomp src/sdk/pm/pm_go_sleep_mode.c (license:
 * CC0-1.0), reused by tools/donor_match.py */
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;
extern void GX_DispOn(void);
extern void GX_DispOff(void);
typedef volatile u32 vu32;
typedef u32 OSIrqMask;
extern OSIrqMask OS_DisableIrqMask(OSIrqMask mask);
extern OSIrqMask OS_SetIrqMask(OSIrqMask mask);
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern void OS_SpinWait(u32 cycles);
typedef struct PowerHookEntry PowerHookEntry;
struct PowerHookEntry {
    void (*callback)(void *arg);
    void *arg;
    PowerHookEntry *next;
};
extern void PMi_ExecuteList(PowerHookEntry *list);
extern BOOL PM_GetLCDPower(void);
extern BOOL PMi_SetLCDPower(int on, int led, BOOL force, BOOL sync);
extern PowerHookEntry *data_02147b50;
extern PowerHookEntry *data_02147b58;
extern void OS_Halt(void);
extern BOOL CTRDG_IsExisting(void);
extern int PM_GetBackLight(int *topBackLight, int *bottomBackLight);
extern int PM_ForceToPowerOff(void);
extern int PM_SetBackLight(int target, int value);
extern int PMi_SetLED(int led);
extern int PMi_SendSleepStart(u16 trigger, u16 keys);
static inline u16 SetIme(u16 value) {
    u16 previous                   = *((volatile u16 *) 0x04000208);
    *((volatile u16 *) 0x04000208) = value;
    return previous;
}

/* Library function: puts the console in sleep mode until a wake-up condition. */
void PM_GoSleepMode(u32 trigger, u16 logic, u16 keyPattern) {
    u16 savedIme;
    BOOL cardEjected;
    volatile int savedInterrupts;
    u32 savedDispcnt;
    u32 savedSubDispcnt;
    u32 now;
    vu32 savedIrqMask;
    volatile BOOL lcdWasOn;
    int topBackLight;
    u16 command;
    int bottomBackLight;
    vu32 tick;

    cardEjected = 0;

    PMi_ExecuteList(data_02147b50);
    savedIme        = SetIme(0);
    savedInterrupts = OS_DisableInterrupts();
    savedIrqMask    = OS_DisableIrqMask(0x3fffff);
    OS_SetIrqMask(0x40000);
    OS_RestoreInterrupts(savedInterrupts);
    SetIme(1);

    if (trigger & 0x8) {
        if (*((volatile u16 *) 0x027ffc40) == 2) {
            trigger &= ~0x8;
        }
    }
    if (trigger & 0x10) {
        if (!CTRDG_IsExisting()) {
            trigger &= ~0x10;
        }
    }

    savedDispcnt    = *((volatile u32 *) REG_DISPCNT);
    savedSubDispcnt = *((volatile u32 *) REG_DISPCNT_SUB);
    lcdWasOn        = PM_GetLCDPower();
    PM_GetBackLight(&topBackLight, &bottomBackLight);
    PM_SetBackLight(2, 0);

    tick = *((volatile u32 *) 0x027ffc3c);
    do {
        now = *((volatile u32 *) 0x027ffc3c);
    } while (tick == now);
    tick = *((volatile u32 *) 0x027ffc3c);
    GX_DispOff();
    *((volatile u32 *) REG_DISPCNT_SUB) &= ~0x10000;
    do {
        now = *((volatile u32 *) 0x027ffc3c);
    } while (tick == now);
    tick = *((volatile u32 *) 0x027ffc3c);
    do {
        now = *((volatile u32 *) 0x027ffc3c);
    } while (tick == now);

    command = trigger | (topBackLight << 5) | (bottomBackLight << 6);
    while (PMi_SendSleepStart(command, logic | keyPattern) != 0) {
    }

    OS_Halt();
    OS_SpinWait(0x332340);

    if (trigger & 0x8) {
        if (*((volatile u32 *) REG_IF) & 0x100000) {
            cardEjected = 1;
        }
    }
    if (!cardEjected) {
        if (lcdWasOn == 1) {
            PMi_SetLCDPower(1, 1, 1, 0);
            GX_DispOn();
        } else {
            PMi_SetLED(1);
        }
        *((volatile u32 *) REG_DISPCNT)     = savedDispcnt;
        *((volatile u32 *) REG_DISPCNT_SUB) = savedSubDispcnt;
    }

    OS_DisableInterrupts();
    OS_SetIrqMask(savedIrqMask);
    OS_RestoreInterrupts(savedInterrupts);
    SetIme(savedIme);
    if (cardEjected) {
        PM_ForceToPowerOff();
    }
    PMi_ExecuteList(data_02147b58);
}
