#include "m2c.h"

typedef struct Func020682D4Obj {
    u8 unk_00[5];
    u8 unk_05;
} Func020682D4Obj;

/* Returns byte +5 of the phone (State+0x3035): non-zero when the player owns the cell phone, which shows its
 * button. */
u8 GPMenu_HasCellPhone(void *self) {
    Func020682D4Obj *obj = self;
    return obj->unk_05;
}
