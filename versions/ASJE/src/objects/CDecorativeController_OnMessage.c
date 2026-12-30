/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameState *gState;
extern s32 gGame;
extern GameWorld *gWorld;

void CCoreStateControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
void CMessageControllerParams_Ctor(void *);
void ControllerParams_Dtor(void *);
void CAnimationControllerParams_Ctor(void *);
void CControllerManager_PushController(void *, s32, void *, void *);
void Player_SavePosition(void *, void *);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);

typedef struct {
    u8 pad[0xa];
    u16 id;
} Q;

typedef struct {
    u8 pad[4];
    Q *q;
} P;

/* Message 10: the Sim admires the object (animation 0x94); in front of the lit mirror 0xA3, 0x56 then opens
 * Create-a-Sim (menus 9 and 10, page 6). */
s32 CDecorativeController_OnMessage(P *self, s32 message, u8 *sim) {
    u8 stateParams[0x1c];
    u8 msgParams[0x1c];
    u8 animParams[0x3c];

    switch (message) {
        case 10:
            CCoreStateControllerParams_Ctor(stateParams);
            ((CCoreStateControllerParams *) stateParams)->menuState = 0;
            Actor_PushController(sim, 0x26, stateParams, self);
            if (self->q->id == 0xa3) {
                CMessageControllerParams_Ctor(msgParams);
                ((CMessageControllerParams *) msgParams)->message = 0x56;
                *(Q **) (msgParams + 0x10)                        = self->q;
                *(u8 **) (msgParams + 0x18)                       = sim;
                Actor_PushController(sim, 0x21, msgParams, 0);
                ControllerParams_Dtor(msgParams);
            }
            CAnimationControllerParams_Ctor(animParams);
            ((CAnimationControllerParams *) animParams)->animId     = 0x94;
            ((CAnimationControllerParams *) animParams)->faceTarget = self->q;
            ((CAnimationControllerParams *) animParams)->unk_24     = 5;
            CControllerManager_PushController(sim + 0xe0, 3, animParams, 0);
            ControllerParams_Dtor(animParams);
            ControllerParams_Dtor(stateParams);
            return 2;
        case 0x56:
            Player_SavePosition(gState->player, sim);
            Game_OpenMenu(gGame, 9, 0, 0, 0, 0);
            Game_OpenMenu(gGame, 10, 1, 6, gWorld->roomId, 0);
            return 2;
    }
    return 0;
}
