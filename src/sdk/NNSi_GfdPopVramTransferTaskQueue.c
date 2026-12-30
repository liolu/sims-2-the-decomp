/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ed0b4Obj {
    u8 unk_00[0x8];
    u16 unk_08;
    u8 unk_0A[0x2];
    u16 unk_0C;
} Func020ed0b4Obj;

s32 IsVramTransferTaskQueueEmpty_();
u16 GetNextIndex_(void *, u16);

/* Library function: removes the first task from the VRAM transfer queue. */
s32 NNSi_GfdPopVramTransferTaskQueue(Func020ed0b4Obj *queue) {
    if (IsVramTransferTaskQueueEmpty_() != 0) {
        return 0;
    }
    queue->unk_08 = GetNextIndex_(queue, queue->unk_08);
    queue->unk_0C = (u16) (queue->unk_0C - 1);
    return 1;
}
