/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_020087dc from projets/code-lyoko/src/donor/func_020087dc.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned int u32;

typedef unsigned short u16;

extern u32 OS_EnableIrqMask(u32 mask);

/* Library function: enables the interrupts of the mask arg0. */
u32 OS_EnableIrqMask(u32 arg0) {
    u32 old;
    u16 old_a = *(volatile u16 *) 0x4000208;

    *(volatile u16 *) 0x4000208 = 0;
    old                         = *(volatile u32 *) 0x4000210;
    *(volatile u32 *) 0x4000210 = old | arg0;
    (void) *(volatile u16 *) 0x4000208;
    *(volatile u16 *) 0x4000208 = old_a;
    return old;
}
