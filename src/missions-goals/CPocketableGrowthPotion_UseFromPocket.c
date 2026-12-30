/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

void Pocket_RemoveItemAt(void *);
void GPMenu_CCore_RefreshPockets(void *);
s32 State_SetInputLock(s32, s32, s32);
void *CDestroySatDishControllerParams_Ctor(void *);
s32 World_FindActor(void *, s32, s32);
void Actor_PushController(s32, s32, void *, s32);
void ControllerParams_Dtor(void *);
extern GameState *gState;
extern CPopupManager *gGame;
extern s32 gScreen;
extern GameWorld *gWorld;

/* Uses the growth potion: removes it from the pockets, locks the controls and starts controller 0x3F on the
 * player, which destroys the satellite dish (object 0x28). */
void CPocketableGrowthPotion_UseFromPocket(void) {
    s32 params[5];
    u8 *menu;
    s32 menuId;

    Pocket_RemoveItemAt(gState->player);
    menu   = (u8 *) gGame->menuBottom;
    menuId = (menu != 0) ? *(s32 *) (menu + 4) : 0x32;
    if (menuId == 0xC) {
        GPMenu_CCore_RefreshPockets(menu);
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    State_SetInputLock((s32) gWorld->player, 1, 0);
    CDestroySatDishControllerParams_Ctor(params);
    params[4] = World_FindActor(gWorld, 0xB, 0x28);
    Actor_PushController((s32) gWorld->player, 0x3F, params, 0);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    ControllerParams_Dtor(params);
}
