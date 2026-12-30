#include "m2c.h"

typedef struct Func020480DCRec {
    s32 unk_00;
    u8 unk_04[0x1C];
} Func020480DCRec;

typedef struct Func020480DCObj {
    u8 unk_00[0xDF0];
    Func020480DCRec unk_DF0[2];
} Func020480DCObj;

/* Returns the number of the menu waiting to open on screenIndex screenIndex, 0x32 = none. */
s32 Game_GetPendingMenuId(s32 game, s32 screenIndex) {
    Func020480DCObj *obj = (Func020480DCObj *) game;

    return obj->unk_DF0[screenIndex].unk_00;
}
