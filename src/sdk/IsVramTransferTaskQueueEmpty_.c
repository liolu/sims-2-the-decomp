#include "m2c.h"

typedef struct Func020ED48CObj {
    u8 unk_00[0xC];
    u16 unk_0C;
} Func020ED48CObj;

/* Library function: tells whether the VRAM transfer task queue is empty. */
s32 IsVramTransferTaskQueueEmpty_(void *queue) {
    Func020ED48CObj *obj = queue;
    if (obj->unk_0C == 0) {
        return 1;
    }
    return 0;
}
