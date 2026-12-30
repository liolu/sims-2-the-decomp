/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" {
extern u8 *gState;
extern u32 gGame;
extern GameWorld *gWorld;
extern u32 gScreen;

void Game_ShowPopup(...);
s32 Npc_HasQuest(...);
void Pocket_AddItem(...);
void CAttachObjectControllerParams_Ctor(...);
void Actor_PushController(...);
void CAnimationControllerParams_Ctor(...);
void CGradualLookAtControllerParams_Ctor(...);
void ControllerParams_Dtor(...);

/* Picks up a lost cellphone; if request 0x867 (an NPC's phone) is active, object 0xFD goes into a pocket with an
 * animation. Popup 0x98B if the pockets are full. */
s32 CInteractableCellphone_DoAction(u8 *self, s32 actionIndex) {
    u8 paramsBuffer[0xA0];
    u8 *state;
    u8 *phone;
    s32 *srcPos;
    s32 posX, posY, posZ;
    s32 zero = 0;

    if (self[actionIndex + 0x10] == 1) {
        state = gState;
        if (((GameState *) state)->pocketCount >= 6) {
            Game_ShowPopup(gGame, 0x98B, 0x98A, 0, 0, 1);
            return zero;
        }
        ((CInteractableCellphone *) self)->actionCount = 0;
        ((CInteractableCellphone *) self)->insertIndex = 0;
        if (Npc_HasQuest(((GameState *) gState)->npcs, 0x867, -1) != 0) {
            Pocket_AddItem(((GameState *) gState)->player, 0xFD);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            CAttachObjectControllerParams_Ctor(paramsBuffer + 0x0C);
            Actor_PushController((u32) gWorld->player, 0x22, paramsBuffer + 0x0C, 0);
            CAnimationControllerParams_Ctor(paramsBuffer + 0x30);
            ((CAnimationControllerParams *) (paramsBuffer + 0x30))->animId = 0x50;
            Actor_PushController((u32) gWorld->player, 3, paramsBuffer + 0x30, 0);
            ((CAttachObjectControllerParams *) (paramsBuffer + 0xC))->unk_14 = (s32) ((CInteractableCellphone *) self)->actor;
            Actor_PushController((u32) gWorld->player, 0x22, paramsBuffer + 0x0C, 0);
            CGradualLookAtControllerParams_Ctor(paramsBuffer + 0x6C);
            phone                          = (u8 *) ((CInteractableCellphone *) self)->actor;
            srcPos                         = (s32 *) &((CActor *) phone)->pos.x;
            posX                           = srcPos[0];
            *(s32 *) (paramsBuffer + 0x00) = posX;
            ((CGradualLookAtControllerParams *) (paramsBuffer + 0x6C))->targetX = posX;
            posY                                                                = srcPos[1];
            *(s32 *) (paramsBuffer + 0x04)                                      = posY;
            ((CGradualLookAtControllerParams *) (paramsBuffer + 0x6C))->targetY = posY;
            posZ                                                                = srcPos[2];
            *(s32 *) (paramsBuffer + 0x08)                                      = posZ;
            ((CGradualLookAtControllerParams *) (paramsBuffer + 0x6C))->targetZ = posZ;
            Actor_PushController((u32) gWorld->player, 0x10, paramsBuffer + 0x6C, 0);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            ControllerParams_Dtor(paramsBuffer + 0x6C);
            ControllerParams_Dtor(paramsBuffer + 0x30);
            ControllerParams_Dtor(paramsBuffer + 0x0C);
        }
        ((CInteractableCellphone *) self)->actor->interactable = 0;
        if (self != 0) {
            ((VA *) self)->f1();
        }
        return zero;
    }
    return 0;
}
}
