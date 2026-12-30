#include "m2c.h"

typedef struct Func02045604Obj {
    u8 unk_00[0x32];
    s8 unk_32;
} Func02045604Obj;

/* Sets the number of nodes reserved per block (+0x32) of the list self. */
void CListManager_SetBlockSize(Func02045604Obj *self, s8 blockSize) {
    self->unk_32 = blockSize;
}
