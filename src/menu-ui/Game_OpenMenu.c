#include "m2c.h"

typedef struct Func02048108Rec {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10[0x10];
} Func02048108Rec;

typedef struct Func02048108Obj {
    u8 unk_00[0xDF0];
    Func02048108Rec unk_DF0[1];
} Func02048108Obj;

/* Requests opening menu menu on screen screen with parameters param1 to param3; taken into account on the next
 * frame. */
void Game_OpenMenu(s32 game, s32 menu, s32 screen, s32 param1, s32 param2, s32 param3) {
    Func02048108Obj *obj = (Func02048108Obj *) game;

    obj->unk_DF0[screen].unk_00 = menu;
    obj->unk_DF0[screen].unk_04 = param1;
    obj->unk_DF0[screen].unk_08 = param2;
    obj->unk_DF0[screen].unk_0C = param3;
}
