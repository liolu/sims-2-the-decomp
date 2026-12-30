/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020D9BD4Obj {
    u16 unk_00;
    u8 unk_02[2];
    s32 unk_04;
} Func020D9BD4Obj;

M2C_UNK RomBin_Unload(u16);

/* Frees the resource held in ref, then resets the ID to 0xFFFF and the pointer to 0; returns ref. */
void *Resource_ReleaseRef(void *ref) {
    Func020D9BD4Obj *obj = ref;

    RomBin_Unload(obj->unk_00);
    obj->unk_00 = 0xFFFF;
    obj->unk_04 = 0;
    return obj;
}
