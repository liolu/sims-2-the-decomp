#include "m2c.h"

M2C_UNK ScriptSet_SpawnGroup(s32);

typedef struct Func0208485CData {
    u8 unk_00[0x24];
    u8 unk_24[0x24]; /* the object ScriptSet_SpawnGroup works on */
} Func0208485CData;

typedef struct Func0208485CSub {
    u8 unk_00[0x4];
    Func0208485CData *unk_04;
} Func0208485CSub;

typedef struct Func0208485CObj {
    u8 unk_00[0x3C];
    Func0208485CSub *unk_3C;
} Func0208485CObj;

/* Spawns element group arg1 of the current script set of the room. */
void CScene_SpawnGroup(void *self) {
    Func0208485CObj *obj = self;

    ScriptSet_SpawnGroup((s32) obj->unk_3C->unk_04->unk_24);
}
