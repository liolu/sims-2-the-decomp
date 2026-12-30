/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */

typedef unsigned short u16;
typedef unsigned int u32;
struct Pair {
    u32 a, b;
};
struct ARMMathState {
    struct Pair p0;
    struct Pair p8;
    struct Pair p10;
    u16 h18;
    u16 h1a;
};

/* Library function (math coprocessor): saves the divider and square root registers into context. */
void CP_SaveContext(struct ARMMathState *context) {
    context->p0  = *(struct Pair *) 0x4000290;
    context->p8  = *(struct Pair *) 0x4000298;
    context->h18 = (u16) (*(volatile u16 *) 0x4000280 & 3);
    context->p10 = *(struct Pair *) 0x40002b8;
    context->h1a = (u16) (*(volatile u16 *) 0x40002b0 & 1);
}
