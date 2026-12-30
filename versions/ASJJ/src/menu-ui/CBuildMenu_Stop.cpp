/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" M2C_UNK CControllerManager_SendMessage(void *, s32, s32, s32);

/* Closes the construction menu: destroys the five buttons and the exit button, then sends message 2 to the two
 * actors received at opening. */
extern "C" void CBuildMenu_Stop(void *self) {
    s32 slot;
    void *object;

    slot = 0;
    do {
        object = ((void **) self)[9 + slot];
        if (object != NULL) {
            if (object != NULL) {
                ((VA *) object)->f1();
            }
            ((void **) self)[9 + slot] = NULL;
        }
        slot += 1;
    } while (slot < 5);
    object = (void **) ((void **) self)[0x38 / 4];
    if (object != NULL) {
        if (object != NULL) {
            ((VA *) object)->f1();
        }
        ((void **) self)[0x38 / 4] = NULL;
    }
    object = (void **) ((void **) self)[0xD0 / 4];
    if (object != NULL) {
        CControllerManager_SendMessage((u8 *) object + 0x128, 2, 0, 2);
    }
    object = ((void **) self)[0xD4 / 4];
    if (object != NULL) {
        CControllerManager_SendMessage((u8 *) object + 0x128, 2, 0, 2);
    }
}
