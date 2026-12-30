/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_0205ffd0 from https://github.com/tangosdev/sm64ds-decomp src/unnamed/arm9/0205/func_0205ffd0.c (license: MIT), reused
 * by tools/donor_match.py */
extern unsigned int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(unsigned int savedState);
extern void OS_SleepThread(void *);
extern char gCardCommon[];

/* Waits for the current game card operation to finish (flag 4 at +0x34); returns 1 if it succeeded, 0 otherwise. */
int CARDi_WaitAsync(void) {
    int *g             = (int *) gCardCommon;
    unsigned int saved = OS_DisableInterrupts();
    if (g[13] & 4) {
        do {
            OS_SleepThread((char *) g + 0xd4);
        } while (g[13] & 4);
    }
    OS_RestoreInterrupts(saved);
    return *(int *) g[0] == 0;
}
