/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02060310 from https://github.com/tangosdev/sm64ds-decomp src/unnamed/arm9/0206/func_02060310.c (license: MIT), reused
 * by tools/donor_match.py */
extern unsigned char gCardCommon;
extern void OS_WakeupThreadDirect(void *self);

/* Library function: PXI callback of the game card. */
void CARDi_FifoCallback(int tag, int data, int err) {
    if (tag == 0xb && err != 0) {
        char *base         = (char *) &gCardCommon;
        unsigned int *addr = (unsigned int *) (((int) base + 0x34));
        unsigned int val   = *addr;
        val &= ~0x20u;
        *addr = val;
        OS_WakeupThreadDirect(*(void **) (base + 0xd0));
    }
}
