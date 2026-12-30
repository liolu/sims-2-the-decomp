/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 IInteractable_vtable;
extern u8 *gGame;
void GPMenu_CCore_RemoveTarget(void *, void *);

/* Full destructor: warns the GPMenu if it is open and clears the actor link +0x130, without freeing memory. */
void *IInteractable_Dtor(void *self) {
    s32 *linkedActor;
    s32 menuType;
    CPopupManager *popup;
    void *menu;
    IInteractable *thisBytes;
    ((u8 *) thisBytes) = (u8 *) self;
    thisBytes->vtable  = &IInteractable_vtable;
    linkedActor        = *(s32 **) (((u8 *) thisBytes) + 4);
    ((u8 *) popup)     = gGame;
    if (linkedActor != 0) {
        menu = popup->menuBottom;
        if (menu != 0) {
            menuType = *(s32 *) ((u8 *) menu + 4);
        } else {
            menuType = 50;
        }
        if (menuType == 12) {
            GPMenu_CCore_RemoveTarget(menu, linkedActor);
        }
    }
    linkedActor = *(s32 **) (((u8 *) thisBytes) + 4);
    if (linkedActor != 0) {
        *(s32 *) ((u8 *) linkedActor + 0x130) = 0;
    }
    return self;
}
