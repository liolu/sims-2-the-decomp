/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

typedef struct {
    u8 o8[0x1C];
    u8 o24[0x3C];
    u8 o60[0x4C];
} Fr;

extern "C" {
s32 Actor_PushController(...);
void CCoreStateControllerParams_Ctor(...);
void CAnimationControllerParams_Ctor(...);
void CWaitForControllerParams_Ctor(...);
void ControllerParams_Dtor(...);
void Pocket_AddItem(...);
s32 Game_ShowPopup(...);
extern u8 *gState;
extern GameWorld *gWorld;
extern s32 gGame;

/* Picks up the branding iron (object 0x26): adds it to the pockets and plays the pick up animation; popup 0x98B if
 * the 6 pockets are full. */
s32 CInteractableBrandingIron_DoAction(u8 *self) {
    Fr params;
    u8 *state;
    s32 hero;

    state = gState;
    if (((GameState *) state)->pocketCount < 6) {
        hero = (s32) gWorld->player;
        Pocket_AddItem(((GameState *) state)->player, ((CInteractableBrandingIron *) self)->actor->id);
        CCoreStateControllerParams_Ctor(params.o8);
        Actor_PushController(hero, 0x26, params.o8, 0);
        CAnimationControllerParams_Ctor(params.o24);
        *(u16 *) (params.o24 + 0x30) = 0x51;
        *(s32 *) (params.o24 + 0x10) = 0x16D;
        Actor_PushController(hero, 3, params.o24, 0);
        CWaitForControllerParams_Ctor(params.o60);
        *(u16 *) (params.o60 + 0x30) = 0x50;
        *(u8 **) (params.o60 + 0x10) = (u8 *) ((CInteractableBrandingIron *) self)->actor;
        *(u16 *) (params.o60 + 0x1C) = 0x13;
        *(u8 **) (params.o60 + 0x18) = (u8 *) ((CInteractableBrandingIron *) self)->actor;
        *(s32 *) (params.o60 + 0x2C) = 0;
        Actor_PushController(hero, 8, params.o60, 0);
        ((CInteractableBrandingIron *) self)->actor->interactable = 0;
        if (self != 0) {
            ((VA *) self)->f1();
        }
        ControllerParams_Dtor(params.o60);
        ControllerParams_Dtor(params.o24);
        ControllerParams_Dtor(params.o8);
        return 6;
    }
    Game_ShowPopup(gGame, 0x98B, -1, 0, 0, 1);
    return 0;
}
}
