#include "m2c.h"

typedef struct Func020ED4A0Obj {
    u8 unk_00[4];
    s32 unk_04;
    u8 unk_08[4];
    u16 unk_0C;
} Func020ED4A0Obj;

/* Library function: tells whether the VRAM transfer task queue is full. */
s32 IsVramTransferTaskQueueFull_(Func020ED4A0Obj *queue) {
    if (queue->unk_0C == queue->unk_04) {
        return 1;
    }
    return 0;
}
