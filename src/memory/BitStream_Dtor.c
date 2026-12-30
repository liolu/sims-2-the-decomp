/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0203D674Obj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Func0203D674Obj;

M2C_UNK Mem_DeleteArray();

/* Bit stream destructor: frees its buffer and resets its fields to zero. */
void *BitStream_Dtor(void *stream) {
    Func0203D674Obj *obj = stream;

    if (obj->unk_08 != 0) {
        Mem_DeleteArray();
        obj->unk_08 = 0;
    }
    obj->unk_00 = 0;
    obj->unk_04 = 0;
    return obj;
}
