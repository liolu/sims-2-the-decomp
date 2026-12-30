/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s32 CControllerManager_HasController(s32, M2C_UNK, M2C_UNK);
M2C_UNK Actor_AddController(s32, M2C_UNK, M2C_UNK *, void *);
M2C_UNK ControllerParams_Dtor(M2C_UNK *);
M2C_UNK CRandomWalkControllerParams_Ctor(M2C_UNK *);
M2C_UNK CGhostController_StartGoToFridge(void *);
M2C_UNK CGhostController_HauntSocial(void *);
s32 Random_Chance(M2C_UNK);
s32 Npc_HasQuest(s32, s32, M2C_UNK);
extern GameState *gState;
extern GameWorld *gWorld;

/* Disturbs the player's current encounter, sometimes visits a fridge, else wanders at random. */
void CGhostController_Update(CGhostController *self) {
    s32 walkParams[10];
    s32 noQuest;
    s32 socializing;
    CActor *fridge;

    fridge = self->fridge;
    if (fridge != NULL) {
        fridge->user = 0;
        self->fridge = NULL;
    }
    if (CControllerManager_HasController((s32) gWorld->player + 0xE0, 0xD, 0) != 0) {
        socializing = 1;
    } else {
        socializing = 0;
    }
    if (Npc_HasQuest(((s32) gState) + 0x21E4, 0x863, -1) == 0) {
        noQuest = 1;
    } else {
        noQuest = 0;
    }
    if ((socializing != 0) && (noQuest != 0)) {
        CGhostController_HauntSocial(self);
        return;
    }
    self->haunting    = 0;
    self->fridgeTimer = (s32) (self->fridgeTimer - 1);
    if ((self->fridgeTimer == 0) && (Random_Chance(1) != 0)) {
        CGhostController_StartGoToFridge(self);
        return;
    }
    if (self->fridgeTimer <= 0) {
        self->fridgeTimer = 0x64;
    }
    if (CControllerManager_HasController((s32) self->actor + 0xE0, 0xA, 0) != 0) {
        return;
    }
    CRandomWalkControllerParams_Ctor((M2C_UNK *) walkParams);
    Actor_AddController((s32) self->actor, 0xA, (M2C_UNK *) walkParams, self);
    ControllerParams_Dtor((M2C_UNK *) walkParams);
}
