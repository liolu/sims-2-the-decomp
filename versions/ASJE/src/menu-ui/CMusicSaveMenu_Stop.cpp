/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" void Mem_DeleteArray(void *);

/* Closes the song saving screen: destroys its buttons and images and frees the compressed sound (+0x138). */
extern "C" void CMusicSaveMenu_Stop(CMusicSaveMenu *self) {
    s32 i;
    u8 *button;

    for (i = 0; i < 4; i++) {
        button = ((u8 **) self->buttons)[i];
        if (button != NULL) {
            ((VA *) button)->f1();
        }
    }
    for (i = 0; i < 3; i++) {
        button = ((u8 **) self->icons)[i];
        if (button != NULL) {
            ((VA *) button)->f1();
        }
    }
    Mem_DeleteArray(self->buttons);
    Mem_DeleteArray(self->icons);
    if (self->compressedSound != NULL) {
        Mem_DeleteArray(self->compressedSound);
    }
}
