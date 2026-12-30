/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
struct VA {
    virtual void f0();
    virtual void f1();
};
struct Obj {
    VA *vt;
    u8 *in;
};
extern "C" {
void Actor_PushController(...);
void ControllerParams_Dtor(...);
void CAnimationControllerParams_Ctor(...);
void CWaitForControllerParams_Ctor(...);
void CCoreStateControllerParams_Ctor(...);
void Game_ShowPopup(...);
void Pocket_AddItem(...);
extern s32 gGame;
extern u8 *gState;
extern GameWorld *gWorld;

/* Picks up the blueprints (object 0x27): adds them to the pockets and plays pick up animation 0x51; popup 0x98B if
 * the 6 pockets are full. */
s32 CInteractableBlueprints_DoAction(u8 *self) {
    u8 coreParams[0x1c];
    u8 animParams[0x3c];
    u8 waitParams[0x4c];
    s32 hero;
    s32 zero;
    if (*(s32 *) (gState + 0x2000 + 0x164) < 6) {
        hero = (s32) gWorld->player;
        Pocket_AddItem(((GameState *) gState)->player, ((CInteractableBlueprints *) self)->actor->id);
        CCoreStateControllerParams_Ctor(coreParams);
        Actor_PushController(hero, 0x26, coreParams, 0);
        CAnimationControllerParams_Ctor(animParams);
        ((CAnimationControllerParams *) animParams)->animId  = 0x51;
        ((CAnimationControllerParams *) animParams)->soundId = 0x16d;
        Actor_PushController(hero, 3, animParams, 0);
        CWaitForControllerParams_Ctor(waitParams);
        ((CWaitForControllerParams *) waitParams)->waitAnim   = 0x50;
        ((CWaitForControllerParams *) waitParams)->lookTarget = (u8 *) ((CInteractableBlueprints *) self)->actor; /*P*/
        ((CWaitForControllerParams *) waitParams)->duration   = 0x13; /*P*/
        ((CWaitForControllerParams *) waitParams)->newLinkedActor =
            *(u8 *volatile *) ((u8 *) &((CInteractableBlueprints *) self)->actor); /*P*/
        ((CWaitForControllerParams *) waitParams)->exitKeys = zero = 0; /*P*/
        Actor_PushController(hero, 8, waitParams, zero);
        ((CInteractableBlueprints *) self)->actor->interactable = 0;
        if (self != 0) {
            ((VA *) self)->f1();
        }
        ControllerParams_Dtor(waitParams);
        ControllerParams_Dtor(animParams);
        ControllerParams_Dtor(coreParams);
        return 6;
    }
    Game_ShowPopup(gGame, 0x98b, -1, 0, 0, 1);
    return 0;
}
}
