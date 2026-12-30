/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */

typedef unsigned int u32;
extern u32 OS_EnableInterrupts(void);
extern void OS_Halt(void);
extern void OSi_IdleThreadProc(void *arg);

/* Library function: body of the idle thread. */
void OSi_IdleThreadProc(void *arg) {
    OS_EnableInterrupts();
    while (1) {
        OS_Halt();
    }
}
