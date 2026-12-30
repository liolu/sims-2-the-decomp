#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CInteractableNPC_BuildActions();

/* Empties the action list of the NPC then rebuilds it for actor actor; called by CCheckInMenu after a change. */
void CInteractableNPC_ResetActions(CInteractableNPC *self, s32 actor) {
    self->actionCount = 0;
    self->insertIndex = 0;
    CInteractableNPC_BuildActions(self, actor);
}
