/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020530F8Obj {
    u8 unk_00[8];
    s32 unk_08; /* handle released by Mem_DeleteArray */
    s32 unk_0C;
} Func020530F8Obj;

M2C_UNK Mem_DeleteArray(s32);

/* Frees the 0x800 byte buffer (+8) holding the room's script and entrance tables. */
void *RoomScripts_Dtor(void *arg0) {
    Func020530F8Obj *obj = arg0;

    if (obj->unk_08 != 0) {
        Mem_DeleteArray(obj->unk_08);
        obj->unk_08 = 0;
        obj->unk_0C = 0;
    }
    return obj;
}
