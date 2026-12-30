#include "m2c.h"

typedef struct Func0203D6ACObj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Func0203D6ACObj;

/* Bit stream constructor: position, size and buffer set to zero. */
void BitStream_Ctor(void *stream) {
    Func0203D6ACObj *obj = stream;

    obj->unk_00 = 0;
    obj->unk_04 = 0;
    obj->unk_08 = 0;
}
