#include "m2c.h"

typedef struct Func0208488CObj {
    u8 unk_00[0x3C];
    s32 unk_3C;
} Func0208488CObj;

/* Returns the script file of the room (RoomScripts, +0x3C). */
s32 CScene_GetScripts(void *self) {
    Func0208488CObj *obj = self;
    return obj->unk_3C;
}
