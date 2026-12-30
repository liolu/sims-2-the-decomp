#include "m2c.h"

typedef struct Func020ED108Obj {
    s32 unk_00;
    u8 unk_04[0x4];
    u16 unk_08;
} Func020ED108Obj;

/* Library function: returns the first entry of the VRAM transfer task queue. */
s32 NNSi_GfdGetFrontVramTransferTaskQueue(void *queue) {
    Func020ED108Obj *obj = queue;
    return obj->unk_00 + (obj->unk_08 * 0x10);
}
