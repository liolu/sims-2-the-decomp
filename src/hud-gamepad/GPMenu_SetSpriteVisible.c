/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0206E304Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func0206E304Obj;

/* Shows (visible non-zero) or hides sprite self through bit 0 of its flags +4. */
void GPMenu_SetSpriteVisible(void *self, s32 visible) {
    Func0206E304Obj *obj = self;

    if (visible != 0) {
        obj->unk_04 |= 1;
        return;
    }
    obj->unk_04 &= ~1;
}
