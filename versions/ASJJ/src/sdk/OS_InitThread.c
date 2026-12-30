/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* SDK_SYS_STACKSIZE (0x400), SDK_IRQ_STACKSIZE (0x800) and data_027e20e0 are absolute linker symbols
   (config/eu/arm9/lcf_symbols.txt). */

typedef struct OSThread {
    u8 pad0[0x64];
    s32 state;
    struct OSThread *next;
    u32 id;
    u32 priority;
    void *profiler;
    u8 pad78[0x84 - 0x78];
    u32 stackTop;
    u32 stackBottom;
    u32 stackWarningOffset;
    u16 x90;
    u16 pad92;
} OSThread;

typedef struct {
    u16 isNeedRescheduling;
    u16 irqDepth;
    u16 x4;
    u16 pad6;
    OSThread *current;
    OSThread *list;
    void *switchCallback;
    OSThread *entry[16];
} OSThreadInfo;

extern s32 data_02145b0c;
extern OSThreadInfo gOsThreadInfo;
extern OSThread *data_02145b1c;
extern OSThread **data_02145b08;
extern OSThread data_02145bfc;
extern OSThread data_02145b68;
extern u32 data_02145d58[];
void gScreen(void);
extern void SDK_SYS_STACKSIZE(void);
extern void SDK_IRQ_STACKSIZE(void);
extern char data_027e20e0[];
void OSi_IdleThreadProc(void *);
void OS_SetSwitchThreadCallback(void *);
void OS_CreateThread(OSThread *t, void (*f)(void *), void *arg, void *stack, u32 size, u32 prio);

/* Initializes the thread system only once: creates the main thread (priority 16), the waiting thread and the
 * gOsThreadInfo structure. */
void OS_InitThread(void) {
    s32 i;
    void *stackLo;

    if (data_02145b0c) {
        return;
    }
    data_02145b0c = 1;
    for (i = 0; i < 16; i++) {
        gOsThreadInfo.entry[i] = 0;
    }
    data_02145b08          = &data_02145b1c;
    data_02145bfc.priority = 16;
    data_02145bfc.id       = 0;
    data_02145bfc.state    = 1;
    data_02145bfc.next     = 0;
    data_02145bfc.profiler = 0;
    gOsThreadInfo.current = gOsThreadInfo.list = gOsThreadInfo.entry[0] = &data_02145bfc;
    stackLo                                                             = ((u32) SDK_SYS_STACKSIZE == 0)
                                                                              ? (void *) ((u32) data_027e20e0 - (u32) SDK_SYS_STACKSIZE)
                                                                              : (void *) (((u32) gScreen + 0x3f80 - (u32) SDK_IRQ_STACKSIZE) - (u32) SDK_SYS_STACKSIZE);
    data_02145bfc.stackBottom                                           = ((u32) gScreen + 0x3f80 - (u32) SDK_IRQ_STACKSIZE);
    data_02145bfc.stackTop                                              = (u32) stackLo;
    data_02145bfc.stackWarningOffset                                    = 0;
    *(u32 *) (data_02145bfc.stackBottom - sizeof(u32))                  = 0xfddb597d;
    *(u32 *) data_02145bfc.stackTop                                     = 0x7bf9dd5b;
    data_02145bfc.x90                                                   = 0;
    gOsThreadInfo.irqDepth                                              = 16;
    gOsThreadInfo.isNeedRescheduling                                    = 0;
    gOsThreadInfo.x4                                                    = 0;
    *(OSThreadInfo **) 0x027fffa0                                       = &gOsThreadInfo;
    OS_SetSwitchThreadCallback(0);
    OS_CreateThread(&data_02145b68, OSi_IdleThreadProc, 0, data_02145d58, 200, 31);
    data_02145b68.priority = 32;
    data_02145b68.state    = 1;
}
