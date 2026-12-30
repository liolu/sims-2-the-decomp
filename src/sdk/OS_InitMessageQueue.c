/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020fabc4Obj {
    s16 unk_00;
    s16 unk_02;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
} Func020fabc4Obj;

/* Library function: initializes a message queue. */
void OS_InitMessageQueue(void *queue, s32 msgArray, s32 msgCount) {
    Func020fabc4Obj *obj = queue;

    obj->unk_00 = 0;
    obj->unk_02 = 0;
    obj->unk_04 = msgArray;
    obj->unk_08 = msgCount;
    obj->unk_0C = 0;
    obj->unk_10 = 0;
}
