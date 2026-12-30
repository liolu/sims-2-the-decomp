#include "m2c.h"

typedef struct Func020B8D80Obj {
    s32 unk_00;
    s32 unk_04;
    s8 unk_08;
    s8 unk_09;
    u8 unk_0A;
    u8 unk_0B;
    s8 unk_0C;
} Func020B8D80Obj;

/* Prepares the scenery transparency manager for model model: no group, callback not installed, special nodes set
 * to 0xFF (none). */
void CollisionFade_Ctor(void *arg0, s32 model) {
    Func020B8D80Obj *fade = (Func020B8D80Obj *) arg0;

    fade->unk_00 = model;
    fade->unk_04 = 0;
    fade->unk_08 = 0;
    fade->unk_09 = 0;
    fade->unk_0C = 0;
    fade->unk_0A = 0xFF;
    fade->unk_0B = 0xFF;
}
