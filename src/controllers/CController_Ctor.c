/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func02018734Obj {
    void *unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s16 unk_10;
    s8 unk_12;
    s8 unk_13;
    s8 unk_14;
    s8 unk_15;
} Func02018734Obj;

typedef struct Func02018734Src {
    s32 unk_00;
    u8 unk_04[8];
    s32 unk_0C;
} Func02018734Src;

/* CController constructor: actor at +4, parameters at +8, parent at +0xC, type at +0x10, neither active nor
 * finished. */
void CController_Ctor(void *self, void *initParams, s32 params) {
    Func02018734Obj *obj = self;
    Func02018734Src *src = initParams;

    obj->unk_00 = &CController_vtable;
    obj->unk_15 = 0;
    obj->unk_10 = 0;
    obj->unk_14 = 0;
    obj->unk_13 = 0;
    obj->unk_12 = 0;
    obj->unk_04 = 0;
    obj->unk_0C = 0;
    obj->unk_08 = 0;
    obj->unk_08 = params;
    obj->unk_04 = src->unk_00;
    obj->unk_0C = src->unk_0C;
}
