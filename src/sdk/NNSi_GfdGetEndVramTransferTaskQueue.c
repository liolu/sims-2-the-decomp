#include "m2c.h"

typedef struct Func020ed0f8Obj {
    s32 unk_00;
    u8 unk_04[0x6];
    u16 unk_0A;
} Func020ed0f8Obj;

/* Library function: returns the last entry of the VRAM transfer task queue. */
s32 NNSi_GfdGetEndVramTransferTaskQueue(Func020ed0f8Obj *queue) {
    return queue->unk_00 + (queue->unk_0A * 0x10);
}
