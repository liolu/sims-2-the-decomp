/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gState;
void *CNPCControllerParams_Ctor(void *);
void Actor_AddController(void *, s32, void *, void *);
void Npc_SetMood(void *, s32, s32);
void ControllerParams_Dtor(void *);
s32 CControllerManager_HasController(void *, s32, s32);
void CRandomWalkControllerParams_Ctor(void *);
s32 Random_Chance(s32);
void CNotGoonCommanderController_StartZapNpc(u8 *);
void CNotGoonCommanderController_StartVisitObject(u8 *);

/* Every 200 frames, targets an NPC (one chance in four) or visits an object; releases the former victim and
 * wanders in between. */
void CNotGoonCommanderController_Update(CNotGoonCommanderController *self) {
    u8 walkParams[0x28];
    u8 npcParams[0x20];
    s32 isWalking;
    CActor *released;

    if (self->pauseTimer > 0) {
        if (self->unk_38 == 0) {
            self->pauseTimer = self->pauseTimer - 1;
        }
    }
    if (self->targetObject != 0) {
        self->targetObject->user = 0;
        self->targetObject       = 0;
    }
    if (self->victim != 0) {
        CNPCControllerParams_Ctor(npcParams);
        Actor_AddController(self->victim, 5, npcParams, 0);
        released = self->victim;
        Npc_SetMood(gState + 0x21E4 + released->id * 0x2C, 3, 0);
        ControllerParams_Dtor(npcParams);
        self->victim = 0;
    }
    isWalking = CControllerManager_HasController(((u8 *) self->actor) + 0xE0, 0xA, 0);
    if (isWalking == 0) {
        CRandomWalkControllerParams_Ctor(walkParams);
        Actor_AddController(self->actor, 0xA, walkParams, self);
        ControllerParams_Dtor(walkParams);
    }
    if (self->actionDelay == 0) {
        if (Random_Chance(0x19) != 0) {
            CNotGoonCommanderController_StartZapNpc(((u8 *) self));
        } else {
            CNotGoonCommanderController_StartVisitObject(((u8 *) self));
        }
        self->actionDelay = 0xC8;
    } else {
        self->actionDelay = self->actionDelay - 1;
    }
}
