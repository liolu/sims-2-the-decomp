/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 IInteractable_vtable[];
extern u8 gGame[];

void GPMenu_CCore_RemoveTarget(void *, ...);

/* Base destructor: warns the GPMenu if it is open and clears the actor's link to its interaction (actor +0x130). */
void *IInteractable_BaseDtor(void *thisPtr) {
    s32 menuType;
    u8 *self = (u8 *) thisPtr;
    u8 *linkedActor;
    u8 *popup;
    u8 *menu;

    *(u8 **) self = IInteractable_vtable;
    linkedActor   = *(u8 **) (self + 4);
    popup         = *(u8 **) gGame;
    if (linkedActor != 0) {
        menu = *(u8 **) (popup + 0xdac);
        if (menu != 0) {
            menuType = *(s32 *) (menu + 4);
        } else {
            menuType = 0x32;
        }
        if (menuType == 0xc) {
            GPMenu_CCore_RemoveTarget(menu, linkedActor);
        }
    }
    if (*(u8 **) (self + 4) != 0) {
        *(u32 *) (*(u8 **) (self + 4) + 0x130) = 0;
    }
    return self;
}
