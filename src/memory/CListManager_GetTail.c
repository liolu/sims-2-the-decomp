#include "m2c.h"

typedef struct Func02045614Obj {
    u8 unk_00[0x8];
    s32 unk_08;
} Func02045614Obj;

/* Returns the last node (+8) of the list self, or zero if it is empty. */
s32 CListManager_GetTail(void *self) {
    Func02045614Obj *list = self;
    return list->unk_08;
}
