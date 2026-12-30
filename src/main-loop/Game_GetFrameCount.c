#include "m2c.h"

typedef struct Func020480E8Obj {
    u8 unk_000[0xE30];
    s32 unk_E30;
} Func020480E8Obj;

/* Returns the number of frames elapsed since start-up (Game+0xE30). */
s32 Game_GetFrameCount(void *game) {
    Func020480E8Obj *obj = (Func020480E8Obj *) game;

    return obj->unk_E30;
}
