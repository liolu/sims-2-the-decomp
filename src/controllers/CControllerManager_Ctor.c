/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func02018a60Obj {
    M2C_UNK *unk_00;
    u8 unk_04[0x44];
    s32 unk_48;
    s32 unk_4C;
} Func02018a60Obj;

M2C_UNK **CListManagerParallel_Ctor(M2C_UNK **);
void ControllerLink_Clear(s32 *);
void ControllerLink_Set(s32 *, s32);

/* CControllerManager constructor: empty tree, no owner actor (+0x4C) and message link +0x48 pointing to itself. */
void *CControllerManager_Ctor(void *self) {
    Func02018a60Obj *obj = (Func02018a60Obj *) self;

    CListManagerParallel_Ctor((M2C_UNK **) obj);
    obj->unk_00 = &CControllerManager_vtable;
    ControllerLink_Clear(&obj->unk_48);
    obj->unk_4C = 0;
    ControllerLink_Set(&obj->unk_48, (s32) obj);
    return obj;
}
