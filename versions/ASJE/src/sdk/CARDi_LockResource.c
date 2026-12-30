/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* GuestEvent_StackedDeckSad from https://github.com/tangosdev/sm64ds-decomp src/unnamed/arm9/0206/GuestEvent_StackedDeckSad.c
 * (license: MIT), reused by tools/donor_match.py */
extern unsigned int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(unsigned int);
extern void OS_Terminate(void);
extern void OS_SleepThread(void *p);
typedef struct {
    int *f0;
    char pad4[4];
    int f8;
    int fc;
    int f10;
    int f14;
} G;
extern G gCardCommon;

/* Library function: locks the game card resource for an owner. */
void CARDi_LockResource(int owner, int target) {
    int gi         = (int) &gCardCommon;
    unsigned int s = OS_DisableInterrupts();
    G *g           = (G *) gi;
    if (g->f8 == owner) {
        if (g->f14 != target) {
            OS_Terminate();
        }
    } else {
        while (*(volatile int *) &g->f8 != -3) {
            OS_SleepThread(&g->f10);
        }
        g->f8  = owner;
        g->f14 = target;
    }
    {
        int *pc = (int *) ((gi + 0xc));
        *pc     = *pc + 1;
    }
    *g->f0 = 0;
    OS_RestoreInterrupts(s);
}
