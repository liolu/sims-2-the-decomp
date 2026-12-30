/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
/* func_02092fb0 from sims-2-the/src/auto/func_02092fb0.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
struct VA {
    virtual void f0();
    virtual void f1();
};
extern "C" {
extern s32 gScreen;
extern s32 gState;
extern GameWorld *gWorld;
extern void Ick_RemoveOneFromCurrentRoom(...);
extern void CKillControllerParams_Ctor(...);
extern void CCoreStateControllerParams_Ctor(...);
extern void CAttachObjectControllerParams_Ctor(...);
extern void Actor_PushController(...);
extern void CAnimationControllerParams_Ctor(...);
extern void ControllerParams_Dtor(...);
extern void CGradualLookAtControllerParams_Ctor(...);

/* Action 0x53 "Clean Up": removes the room's dirt in State+0x45E4, makes the player scrub with the sponge (object
 * 0x120), then deletes the puddle. */
s32 CInteractableIck_DoAction(u8 *self, s32 actionIndex) {
    u8 frame[0xd0];
    u8 *target;
    u8 *hero;
    u8 *v0p;
    void **vt;
    s32 v0;
    s32 v1;
    s32 v2;

    s32 result;

    if (*(u8 *) (self + actionIndex + 0x10) == 0x53) {
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        Ick_RemoveOneFromCurrentRoom(gState + 0x45e4);
        CKillControllerParams_Ctor(frame + 0xc);
        target                           = (u8 *) ((CInteractableIck *) self)->actor;
        *(volatile s32 *) (frame + 0x1c) = (s32) target;
        CCoreStateControllerParams_Ctor(frame + 0x24, target);
        CAttachObjectControllerParams_Ctor(frame + 0x40);
        *(volatile s32 *) (frame + 0x34) = 0;
        hero                             = (u8 *) gWorld->player;
        Actor_PushController(hero, 0x26, frame + 0x24, 0);
        CAnimationControllerParams_Ctor(frame + 0x64);
        *(volatile u16 *) (frame + 0x94) = 0xbc;
        hero                             = (u8 *) gWorld->player;
        Actor_PushController(hero, 3, frame + 0x64, 0);
        hero = (u8 *) gWorld->player;
        Actor_PushController(hero, 0x22, frame + 0x40, 0);
        hero = (u8 *) gWorld->player;
        Actor_PushController(hero, 0x1e, frame + 0xc, 0);
        *(volatile u16 *) (frame + 0x94) = 0xbd;
        hero                             = (u8 *) gWorld->player;
        Actor_PushController(hero, 3, frame + 0x64, 0);
        *(volatile u16 *) (frame + 0x50) = 0x120;
        hero                             = (u8 *) gWorld->player;
        Actor_PushController(hero, 0x22, frame + 0x40, 0);
        *(volatile u16 *) (frame + 0x94) = 0xbb;
        hero                             = (u8 *) gWorld->player;
        Actor_PushController(hero, 3, frame + 0x64, 0);
        CGradualLookAtControllerParams_Ctor(frame + 0xa0);
        target                           = (u8 *) ((CInteractableIck *) self)->actor;
        v0p                              = (u8 *) &((CActor *) target)->pos.x;
        v0                               = ((CActor *) target)->pos.x;
        *(volatile s32 *) (frame + 0)    = v0;
        *(volatile s32 *) (frame + 0xb0) = v0;
        v1                               = *(s32 *) (v0p + 4);
        *(volatile s32 *) (frame + 0x4)  = v1;
        *(volatile s32 *) (frame + 0xb4) = v1;
        v2                               = *(s32 *) (v0p + 8);
        *(volatile s32 *) (frame + 0x8)  = v2;
        *(volatile s32 *) (frame + 0xb8) = v2;
        hero                             = (u8 *) gWorld->player;
        Actor_PushController(hero, 0x10, frame + 0xa0, 0);
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        ((CInteractableIck *) self)->actionCount = 0;
        ((CInteractableIck *) self)->insertIndex = 0;
        ControllerParams_Dtor(frame + 0xa0);
        ControllerParams_Dtor(frame + 0x64);
        ControllerParams_Dtor(frame + 0x40);
        ControllerParams_Dtor(frame + 0x24);
        ControllerParams_Dtor(frame + 0xc);
        target                            = (u8 *) ((CInteractableIck *) self)->actor;
        ((CActor *) target)->interactable = 0;
        if (self != 0) {
            hero = self;
            ((VA *) hero)->f1();
        }
        result = 6;
    } else {
        result = 0;
    }
    return result;
}
}
