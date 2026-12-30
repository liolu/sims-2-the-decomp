#include "m2c.h"

M2C_UNK ScriptSet_RunScript(s32);

typedef struct Func02084874Data {
    u8 unk_00[0x24];
    u8 unk_24[0x24]; /* the object ScriptSet_RunScript works on */
} Func02084874Data;

typedef struct Func02084874Sub {
    u8 unk_00[0x4];
    Func02084874Data *unk_04;
} Func02084874Sub;

typedef struct Func02084874Obj {
    u8 unk_00[0x3C];
    Func02084874Sub *unk_3C;
} Func02084874Obj;

/* Runs the script arg1 of the current script set of the room. */
void CScene_RunScript(void *self) {
    Func02084874Obj *obj = self;

    ScriptSet_RunScript((s32) obj->unk_3C->unk_04->unk_24);
}
