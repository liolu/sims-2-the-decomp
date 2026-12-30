#include "m2c.h"

typedef struct Func02095C94Obj {
    u8 unk_00[0x8];
    s32 unk_08;
    s32 unk_0C;
} Func02095C94Obj;

void CInteractableNPC_BuildActions(Func02095C94Obj *, s32);

/* Empties the action list of the NPC then rebuilds it for actor actor; called by CCheckInMenu after a change. */
void CInteractableNPC_ResetActions(void *self, s32 actor) {
    Func02095C94Obj *menu = self;

    menu->unk_08 = 0;
    menu->unk_0C = 0;
    CInteractableNPC_BuildActions(menu, actor);
}
