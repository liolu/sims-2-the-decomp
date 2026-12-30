#include "m2c.h"

typedef struct Func02046B1CObj {
    u8 unk_00[0x8];
    s32 unk_08;
} Func02046B1CObj;

/* Writes value into the +8 field of arg0; exact role unknown, only called when the music game starts. */
void SpriteGroup_SetField8(void *arg0, s32 value) {
    Func02046B1CObj *group = arg0;

    group->unk_08 = value;
}
