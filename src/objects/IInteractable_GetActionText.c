/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0208B338Obj {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[4];
} Func0208B338Obj;

M2C_UNK Text_GetString(s32);

/* Returns the text of action action: text id 0x735 + the action number read from the list at +0x10. */
void IInteractable_GetActionText(s32 self, s32 action) {
    Func0208B338Obj *obj = (Func0208B338Obj *) self;

    Text_GetString(obj->unk_10[action] + 0x735);
}
