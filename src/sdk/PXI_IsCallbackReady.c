/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020fe0f0Shared {
    u8 unk_000[0x388];
    s32 unk_388[30];
} Func020fe0f0Shared;

/* Library function: tells whether the other processor has a callback ready for a FIFO tag. */
s32 PXI_IsCallbackReady(s32 tag, s32 processor) {
    Func020fe0f0Shared *work = (Func020fe0f0Shared *) 0x027FFC00;
    s32 var_r3;

    var_r3 = 1;
    if (!((1 << tag) & work->unk_388[processor])) {
        var_r3 = 0;
    }
    return var_r3;
}
