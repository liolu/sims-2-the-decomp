/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CListManager_CtorStatic();

typedef struct Func0209B724Obj {
    u8 unk_00[0x34];
    u8 unk_34[0x34];
    s8 unk_68;
} Func0209B724Obj;

/* Builds at startup the two empty zone lists of World (+0 and +0x34) and sets flag +0x68 to zero. */
void *World_InitZones(void *world) {
    Func0209B724Obj *obj = world;

    CListManager_CtorStatic(obj);
    CListManager_CtorStatic(obj->unk_34);
    obj->unk_68 = 0;
    return obj;
}
