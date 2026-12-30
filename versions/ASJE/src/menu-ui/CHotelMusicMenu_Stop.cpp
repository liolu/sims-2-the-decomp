/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" M2C_UNK CControllerManager_SendMessage(void *, s32, s32, s32);
extern "C" M2C_UNK Mem_DeleteArray(void *);
extern "C" void *gWorld;
extern "C" s32 gScreen;

/* Closes the music menu: sends message 2 to the player, frees the used object (+0x134 reset to 0) and destroys the
 * eight buttons. */
extern "C" void CHotelMusicMenu_Stop(CHotelMusicMenu *self) {
    void *usedObject;
    s32 slot;
    void **button;

    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    CControllerManager_SendMessage((u8 *) *(void **) ((u8 *) gWorld + 0xF8) + 0x128, 2, 0, 2);
    usedObject = (void *) self->unk_8;
    if (usedObject != NULL) {
        *(s32 *) ((u8 *) usedObject + 0x134) = 0;
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    slot = 0;
    do {
        button = ((void ***) self->buttons)[slot];
        if (button != NULL) {
            ((VA *) button)->f1();
        }
        slot += 1;
    } while (slot < 8);
    Mem_DeleteArray(self->buttons);
    self->buttons = NULL;
}
