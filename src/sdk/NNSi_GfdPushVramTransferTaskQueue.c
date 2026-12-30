/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ed118Obj {
    u8 unk_00[0xA];
    u16 unk_0A;
    u16 unk_0C;
} Func020ed118Obj;

s32 IsVramTransferTaskQueueFull_();
u16 GetNextIndex_(void *, u16);

/* Library function: adds a task to the VRAM transfer queue. */
s32 NNSi_GfdPushVramTransferTaskQueue(Func020ed118Obj *queue) {
    if (IsVramTransferTaskQueueFull_() != 0) {
        return 0;
    }
    queue->unk_0A = GetNextIndex_(queue, queue->unk_0A);
    queue->unk_0C = (u16) (queue->unk_0C + 1);
    return 1;
}
