#include "m2c.h"

typedef struct Func02048bd8Obj {
    u8 unk_00[4];
    u8 unk_04;
} Func02048bd8Obj;

/* Returns byte +4 of the video player: 1 when the video has finished. */
u8 Video_IsFinished(void *player) {
    Func02048bd8Obj *obj = player;

    return obj->unk_04;
}
