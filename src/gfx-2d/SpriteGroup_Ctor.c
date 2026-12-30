/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02046ACCObj {
    s32 *unk_00;
    u16 unk_04;
    s16 unk_06;
} Func02046ACCObj;

M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);
void *Mem_NewArray(s32, M2C_UNK, M2C_UNK);

/* Builds an empty sprite group able to hold maxSprites sprites (capacity +4, count +6). */
void *SpriteGroup_Ctor(void *arg0, u16 maxSprites) {
    Func02046ACCObj *group = arg0;

    group->unk_00 = NULL;
    group->unk_04 = maxSprites;
    group->unk_06 = 0;
    group->unk_00 = Mem_NewArray(group->unk_04 * sizeof(s32), 3, 4);
    Mem_Set(group->unk_00, 0, group->unk_04 * sizeof(s32));
    return group;
}
