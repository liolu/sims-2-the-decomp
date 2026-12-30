#include "m2c.h"

typedef struct Func020562F8Inner {
    u8 unk_00[0x4];
    s32 unk_04;
} Func020562F8Inner;

typedef struct Func020562F8Obj {
    u8 unk_00[0x8];
    Func020562F8Inner *unk_08;
} Func020562F8Obj;

/* Default open of an options page: makes visible the title text actor kept at +8. */
void IOptionPage_Open(void *self) {
    Func020562F8Obj *obj = self;

    obj->unk_08->unk_04 |= 1;
}
