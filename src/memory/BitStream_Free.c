/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0203D5C4Obj {
    /* 0x0 */ s32 unk_00;
    /* 0x4 */ s32 unk_04;
    /* 0x8 */ s32 unk_08;
} Func0203D5C4Obj;

void Mem_DeleteArray(s32);

/* Frees the buffer of the bit stream stream and resets position and size to zero. */
void BitStream_Free(void *stream) {
    Func0203D5C4Obj *obj = stream;

    if (obj->unk_08 != 0) {
        Mem_DeleteArray(obj->unk_08);
        obj->unk_08 = 0;
    }
    obj->unk_00 = 0;
    obj->unk_04 = 0;
}
