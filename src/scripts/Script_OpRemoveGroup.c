#include "m2c.h"

/* The object ScriptSet_RemoveGroup works on */
typedef struct Func020426D4Groups {
    s32 unk_00;
    void *unk_04;
} Func020426D4Groups;

typedef struct Func020426D4Owner {
    u8 unk_00[0x24];
    Func020426D4Groups unk_24;
} Func020426D4Owner;

typedef struct Func020426D4Obj {
    s32 unk_00;
    Func020426D4Owner *unk_04;
} Func020426D4Obj;

void ScriptSet_RemoveGroup(Func020426D4Groups *, s32);

/* Script command 0x0A: removes the actors of group p0; the game loop seems to spare the last one of the group. */
void Script_OpRemoveGroup(void *context, u8 *params) {
    Func020426D4Obj *obj = context;

    ScriptSet_RemoveGroup(&obj->unk_04->unk_24, *params);
}
