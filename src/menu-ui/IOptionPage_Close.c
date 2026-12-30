#include "m2c.h"

typedef struct Func020562E4Sub {
    u8 unk_00[4];
    s32 unk_04;
} Func020562E4Sub;

typedef struct Func020562E4Obj {
    u8 unk_00[8];
    Func020562E4Sub *unk_08;
} Func020562E4Obj;

/* Default close of an options page: hides the title text actor (+8) by clearing its visible bit. */
void IOptionPage_Close(void *self) {
    Func020562E4Obj *obj = self;

    obj->unk_08->unk_04 &= ~1;
}
