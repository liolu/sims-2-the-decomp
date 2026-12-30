#include "m2c.h"

typedef struct Func02068274Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func02068274Obj;

/* Returns 1 if bit 0 (visible) of the flags +4 of sprite self is set. */
s32 GPMenu_IsSpriteVisible(void *self) {
    Func02068274Obj *obj = self;

    if ((obj->unk_04 & 1) == 1) {
        return 1;
    }
    return 0;
}
