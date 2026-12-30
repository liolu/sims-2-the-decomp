#include "m2c.h"

typedef struct Func020480D0Rec {
    s32 unk_00;
    u8 unk_04[0x1C];
} Func020480D0Rec;

typedef struct Func020480D0Obj {
    u8 unk_00[0xDB0];
    Func020480D0Rec unk_DB0[2];
} Func020480D0Obj;

/* Returns the number of the previous menu of screenIndex screenIndex. */
s32 Game_GetPreviousMenuId(s32 game, s32 screenIndex) {
    Func020480D0Obj *obj = (Func020480D0Obj *) game;

    return obj->unk_DB0[screenIndex].unk_00;
}
