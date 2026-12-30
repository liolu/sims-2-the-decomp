/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
extern u8 gWorld;
extern u8 gGame;
extern void GPMenu_CCore_RefreshTarget(void *, s32);

/* If the actor is the player and menu 0xC is open, writes +0x28 into the menu state (+0x6C) and refreshes the
 * shown actions. */
void CCoreStateController_Update(CCoreStateController *self) {
    u8 *world;
    u8 *popup;
    u8 *bottomMenu;
    u8 *coreMenu;
    s32 menuId;
    s32 newState;
    world = *(u8 **) &gWorld;
    if ((s32) self->actor == *(s32 *) (world + 0xf8)) {
        popup      = *(u8 **) &gGame;
        bottomMenu = *(u8 **) (popup + 0xdac);
        menuId     = (bottomMenu != NULL) ? *(s32 *) (bottomMenu + 4) : 0x32;
        if (menuId == 0xc) {
            newState = self->menuState;
            coreMenu = *(u8 *volatile *) (popup + 0xdac);
            if (newState != -1) {
                *(s32 *) (coreMenu + 0x6c) = newState;
            }
            if (self->refresh != 0) {
                GPMenu_CCore_RefreshTarget(coreMenu, self->targetActor);
            }
        }
    }
    self->finished = 1;
}
