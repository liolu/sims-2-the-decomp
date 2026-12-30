/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CAnimationControllerParams_Ctor(void *);
void CCoreStateControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void CWaypointControllerParams_Ctor(void *);
void CSFXControllerParams_Ctor(void *);
void ControllerParams_Dtor(void *);
void Actor_PushController(void *, s32, void *, void *);
void CControllerManager_PushController(void *, s32, void *, s32);
u8 *Actor_FindNearestUsePoint(void *, void *);
s32 Random_GetUpTo(s32);
s32 Random_GetRange(s32, s32);
s32 Npc_HasQuest(void *, s32, s32);
s32 Sound_PlayAt(s32, void *);
extern GameState *gState;
extern GameWorld *gWorld;

/* Message 10: the Sim plays; 0x2F: takes 1 simoleon; 0x30: animates the reels; 0x31: if the draw is 0, wins 1 to
 * 20, doubled by quest 0x866. */
s32 CSlotMachineController_OnMessage(CSlotMachineController *self, s32 message, u8 *data) {
    u8 frame[0x1f4];
    s32 roll;
    s32 isPlayer;
    s32 amount;
    u8 *ptr;
    u8 *a;
    GameState *state;
    s32 *posPtr;

    switch (message) {
        case 10:
            *(u8 **) (((u8 *) self) + 0x28) = data;
            CAnimationControllerParams_Ctor(frame + 0x2c);
            CCoreStateControllerParams_Ctor(frame + 0x68);
            CMessageControllerParams_Ctor(frame + 0x84);
            CWaitForControllerParams_Ctor(frame + 0x1ac);
            CGradualLookAtControllerParams_Ctor(frame + 0xa0);
            CWaypointControllerParams_Ctor(frame + 0xd0);
            CSFXControllerParams_Ctor(frame + 0x104);
            if (data == *(u8 **) (((u8 *) gWorld) + 0xf8)) {
                isPlayer = 1;
            } else {
                isPlayer = 0;
            }
            roll = Random_GetUpTo(2);
            if (isPlayer != 0) {
                ((CCoreStateControllerParams *) (frame + 0x68))->menuState = 0;
                Actor_PushController(data, 0x26, frame + 0x68, self);
                if (roll == 0) {
                    ((CMessageControllerParams *) (frame + 0x84))->recipient = (s32) self->actor;
                    ((CMessageControllerParams *) (frame + 0x84))->message   = 0x31;
                    CControllerManager_PushController(data + 0xe0, 0x21, frame + 0x84, 0);
                }
            }
            ((CSFXControllerParams *) (frame + 0x104))->handlePtr = (u8 *) &self->spinSoundId;
            ((CSFXControllerParams *) (frame + 0x104))->soundId   = 0x2a0;
            Actor_PushController(data, 0x2d, frame + 0x104, 0);
            ((CWaitForControllerParams *) (frame + 0x1AC))->duration = 0;
            ((CWaitForControllerParams *) (frame + 0x1AC))->waitAnim = 0;
            ((CWaitForControllerParams *) (frame + 0x1AC))->exitKeys = 0;
            CControllerManager_PushController(data + 0xe0, 8, frame + 0x1ac, 0);
            ((CMessageControllerParams *) (frame + 0x84))->recipient = (s32) self->actor;
            ((CMessageControllerParams *) (frame + 0x84))->message   = 0x30;
            ((CMessageControllerParams *) (frame + 0x84))->argument  = roll;
            CControllerManager_PushController(data + 0xe0, 0x21, frame + 0x84, 0);
            if (isPlayer != 0) {
                ((CMessageControllerParams *) (frame + 0x84))->recipient = (s32) self->actor;
                ((CMessageControllerParams *) (frame + 0x84))->message   = 0x2f;
                CControllerManager_PushController(data + 0xe0, 0x21, frame + 0x84, 0);
            }
            ((CAnimationControllerParams *) (frame + 0x2C))->animId = 0x52;
            *(s32 *) (frame + 0x48)                                 = *(s32 *) (((u8 *) self) + 4);
            CControllerManager_PushController(data + 0xe0, 3, frame + 0x2c, 0);
            ptr                                                          = *(u8 **) (((u8 *) self) + 4);
            ((CGradualLookAtControllerParams *) (frame + 0xA0))->targetX = *(s32 *) (frame + 8) = *(s32 *) (ptr + 0x78);
            posPtr                                                                              = (s32 *) (ptr + 0x78);
            ((CGradualLookAtControllerParams *) (frame + 0xA0))->targetY = *(s32 *) (frame + 0xc) = posPtr[1];
            ((CGradualLookAtControllerParams *) (frame + 0xA0))->targetZ = *(s32 *) (frame + 0x10) = posPtr[2];
            Actor_PushController(data, 0x10, frame + 0xa0, 0);
            ptr                                                    = Actor_FindNearestUsePoint(self->actor, data + 0x78);
            ((CWaypointControllerParams *) (frame + 0xD0))->unk_10 = *(s32 *) (frame + 0x14) = *(s32 *) (ptr + 4);
            ((CWaypointControllerParams *) (frame + 0xD0))->unk_14 = *(s32 *) (frame + 0x18) = *(s32 *) (ptr + 8);
            ((CWaypointControllerParams *) (frame + 0xD0))->unk_18 = *(s32 *) (frame + 0x1c) = *(s32 *) (ptr + 0xc);
            *(s32 *) (frame + 0x0)                                                           = 0x1000;
            ((CWaypointControllerParams *) (frame + 0xD0))->unk_2E                           = 1;
            *(s32 *) (frame + 0x4)                                                           = 0x1000;
            ((CWaypointControllerParams *) (frame + 0xD0))->arrivalRadius                    = 0x1000;
            Actor_PushController(data, 0x1b, frame + 0xd0, 0);
            ControllerParams_Dtor(frame + 0x104);
            ControllerParams_Dtor(frame + 0xd0);
            ControllerParams_Dtor(frame + 0xa0);
            ControllerParams_Dtor(frame + 0x1ac);
            ControllerParams_Dtor(frame + 0x84);
            ControllerParams_Dtor(frame + 0x68);
            ControllerParams_Dtor(frame + 0x2c);
            return 0;
        case 0x2f:
            state                                    = gState;
            ptr                                      = (u8 *) &state->money;
            amount                                   = *(s32 *) ((u8 *) state + 0x2000 + 0xf60) - 1;
            *(s32 *) ((u8 *) state + 0x2000 + 0xf60) = amount;
            amount                                   = *(s32 *) ((u8 *) state + 0x2000 + 0xf60);
            if (amount > 0xf423f) {
                *(s32 *) ptr = 0xf423f;
            } else if (amount < 0) {
                *(s32 *) ptr = 0;
            }
            *(s32 *) (ptr + 8) = *(s32 *) (ptr + 8) + 1;
            amount             = *(s32 *) (ptr + 8);
            if (amount > 0xf423f || amount < 0) {
                *(s32 *) (ptr + 8) = 0xf423f;
            }
            return 0;
        case 0x30:
            CMessageControllerParams_Ctor(frame + 0x12c);
            CAnimationControllerParams_Ctor(frame + 0x148);
            self->spinResult                                          = (u8) (s32) data;
            ((CMessageControllerParams *) (frame + 0x12C))->recipient = (s32) self->gambler;
            ((CMessageControllerParams *) (frame + 0x12C))->message   = 2;
            Actor_PushController(self->actor, 0x21, frame + 0x12c, 0);
            CSFXControllerParams_Ctor(frame + 0x184);
            ((CSFXControllerParams *) (frame + 0x184))->soundId = 0x100;
            ptr                                                 = *(u8 **) (((u8 *) self) + 4);
            posPtr                                              = (s32 *) (ptr + 0x78);
            ((CSFXControllerParams *) (frame + 0x184))->posX = *(s32 *) (frame + 0x20) = *(s32 *) (ptr + 0x78);
            ((CSFXControllerParams *) (frame + 0x184))->posY = *(s32 *) (frame + 0x24) = posPtr[1];
            ((CSFXControllerParams *) (frame + 0x184))->posZ = *(s32 *) (frame + 0x28) = posPtr[2];
            Actor_PushController(self->actor, 0x2d, frame + 0x184, 0);
            ((CAnimationControllerParams *) (frame + 0x148))->animId = self->spinResult + 0x8b;
            ((CAnimationControllerParams *) (frame + 0x148))->unk_34 = 1;
            Actor_PushController(self->actor, 3, frame + 0x148, 0);
            self->spinSoundId = Sound_PlayAt(0xff, (u8 *) &self->actor->pos.x);
            Sound_PlayAt(0xfd, (u8 *) &self->actor->pos.x);
            Sound_PlayAt(0x15c, (u8 *) &self->actor->pos.x);
            ControllerParams_Dtor(frame + 0x184);
            ControllerParams_Dtor(frame + 0x148);
            ControllerParams_Dtor(frame + 0x12c);
            return 0;
        case 0x31:
            if (self->spinResult == 0) {
                roll = Random_GetRange(1, 0x14);
                if (Npc_HasQuest(gState->npcs, 0x866, -1) != 0) {
                    roll = roll << 1;
                }
                state                                    = gState;
                *(s32 *) ((u8 *) state + 0x2000 + 0xf60) = *(s32 *) ((u8 *) state + 0x2000 + 0xf60) + roll;
                amount                                   = *(s32 *) ((u8 *) state + 0x2000 + 0xf60);
                ptr                                      = (u8 *) &state->money;
                if (amount > 0xf423f) {
                    *(s32 *) ptr = 0xf423f;
                } else if (amount < 0) {
                    *(s32 *) ptr = 0;
                }
                if (roll > 0) {
                    ptr[0xc]           = 1;
                    *(s32 *) (ptr + 4) = *(s32 *) (ptr + 4) + roll;
                    amount             = *(s32 *) (ptr + 4);
                    if (amount > 0xf423f || amount < 0) {
                        *(s32 *) (ptr + 4) = 0xf423f;
                    }
                } else {
                    *(s32 *) (ptr + 8) = *(s32 *) (ptr + 8) - roll;
                    amount             = *(s32 *) (ptr + 8);
                    if (amount > 0xf423f || amount < 0) {
                        *(s32 *) (ptr + 8) = 0xf423f;
                    }
                }
                Sound_PlayAt(0x172, (u8 *) &self->actor->pos.x);
            }
            return 0;
        default:
            return 0;
    }
}
