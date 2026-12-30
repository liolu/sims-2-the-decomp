/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 IInteractable_vtable[];
extern u8 gGame[];

void GPMenu_CCore_RemoveTarget(void *, ...);

/* Full destructor: warns the GPMenu if it is open and clears the actor link +0x130, without freeing memory. */
void *IInteractable_Dtor(void *arg0) {
    s32 kind;
    u8 *self = (u8 *) arg0;
    u8 *obj;
    u8 *popup;
    IInteractable *thisBytes;

    *(u8 **) self = IInteractable_vtable;
    obj           = *(u8 **) (self + 4);
    popup         = *(u8 **) gGame;
    if (obj != 0) {
        ((u8 *) thisBytes) = *(u8 **) (popup + 0xdac);
        if (thisBytes != 0) {
            kind = (s32) thisBytes->actor;
        } else {
            kind = 0x32;
        }
        if (kind == 0xc) {
            GPMenu_CCore_RemoveTarget(thisBytes, obj);
        }
    }
    if (*(u8 **) (self + 4) != 0) {
        *(u32 *) (*(u8 **) (self + 4) + 0x130) = 0;
    }
    return self;
}
