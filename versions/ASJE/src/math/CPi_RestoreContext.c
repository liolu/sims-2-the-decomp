/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */

typedef unsigned short u16;
typedef unsigned long long u64;
struct ARMMathState {
    u64 div_numer;
    u64 div_denom;
    u64 sqrt;
    u16 div_mode;
    u16 sqrt_mode;
};

/* Library function (math coprocessor): restores the divider and square root registers from context. */
void CPi_RestoreContext(const struct ARMMathState *context) {
    *(volatile u64 *) 0x4000290 = context->div_numer;
    *(volatile u64 *) 0x4000298 = context->div_denom;
    *(volatile u16 *) 0x4000280 = context->div_mode;
    *(volatile u64 *) 0x40002b8 = context->sqrt;
    *(volatile u16 *) 0x40002b0 = context->sqrt_mode;
}
