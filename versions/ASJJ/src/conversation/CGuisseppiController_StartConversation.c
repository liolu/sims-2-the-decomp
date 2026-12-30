/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern M2C_UNK gState;

void Npc_StartConversation(void *, s32, void *);
void CControllerManager_SendMessage(void *, s32, void *, s32);
void ModelAnim_Freeze(void *);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void Actor_FaceActor(void *, void *, s32);
void CControllerManager_KillChildren(void *, void *);
void CWaitForControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
void ControllerParams_Dtor(void *);

/* Opens the NPC's conversation with the character character, stops both face to face and blocks the player's
 * controls (message 0x13). */
s32 CGuisseppiController_StartConversation(CGuisseppiController *self, u8 *character) {
    s32 locals[30];
    CActor *npc;
    GameState *state;
    CActor *talker;
    s32 t;
    u8 *velPtr;
    u8 *model;

    npc            = self->actor;
    ((u8 *) state) = *(u8 **) &gState;
    Npc_StartConversation(state->conversations, npc->id, npc);
    *(volatile u8 *) &locals[0] = 1;
    CControllerManager_SendMessage(character + 0x128, 0x13, &locals[0], 2);
    locals[5]                          = 0;
    locals[6]                          = 0;
    locals[7]                          = 0;
    talker                             = self->actor;
    model                              = (u8 *) &((CActor *) character)->model;
    talker->velocity.x                 = 0;
    velPtr                             = (u8 *) &talker->velocity.x;
    t                                  = locals[6];
    locals[1]                          = t;
    *(s32 *) (velPtr + 4)              = t;
    t                                  = locals[7];
    locals[2]                          = t;
    *(s32 *) (velPtr + 8)              = t;
    locals[8]                          = 0;
    locals[9]                          = 0;
    locals[10]                         = 0;
    ((CActor *) character)->velocity.x = 0;
    t                                  = locals[9];
    locals[3]                          = t;
    ((CActor *) character)->velocity.y = t;
    t                                  = locals[10];
    locals[4]                          = t;
    ((CActor *) character)->velocity.z = t;
    ModelAnim_Freeze(model);
    Actor_PlayAnim(character, 0, 1, 1, 0);
    Actor_FaceActor(character, self->actor, 0);
    CControllerManager_KillChildren(((u8 *) self->actor) + 0xE0, self);
    CWaitForControllerParams_Ctor(&locals[11]);
    *(volatile u16 *) &locals[18] = 0;
    locals[15]                    = (s32) character;
    locals[22]                    = 0;
    Actor_PushController(self->actor, 8, &locals[11], self);
    ControllerParams_Dtor(&locals[11]);
    return 0;
}
