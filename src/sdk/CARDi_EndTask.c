/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02060e38 from https://github.com/tangosdev/sm64ds-decomp src/unnamed/arm9/0206/func_02060e38.c (license: MIT), reused
 * by tools/donor_match.py */
typedef unsigned short u16;
typedef unsigned int u32;
struct Obj {
    char pad[0x64];
    u32 unk64;
};
typedef struct {
    u32 *f0;
    char pad4[0x24];
    void (*cb)(void *);
    void *cb_arg;
    char pad30[4];
    u32 flags;
    char pad38[4];
    struct Obj obj;
    char pada4[0x30];
    u16 fd4;
} G;
extern G gCardCommon;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 state);
extern void OS_WakeupThread(u16 *self);
extern void OS_WakeupThreadDirect(struct Obj *self);

/* Library function: ends the current game card task. */
void CARDi_EndTask(void) {
    int gi             = (int) &gCardCommon;
    G *g               = (G *) gi;
    void (*cb)(void *) = g->cb;
    void *arg          = g->cb_arg;
    u32 s;
    u32 *pf;

    *g->f0 = 0;
    s      = OS_DisableInterrupts();
    pf     = (u32 *) ((gi + 0x34));
    {
        u32 val = *pf;
        val &= ~0xc;
        *pf = val;
    }
    OS_WakeupThread(&g->fd4);
    if (g->flags & 0x10) {
        OS_WakeupThreadDirect(&g->obj);
    }
    OS_RestoreInterrupts(s);
    if (cb) {
        cb(arg);
    }
}
