/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CMenu_Ctor(void *, M2C_UNK, s32, M2C_UNK, s32);
M2C_UNK WirelessSession_Close();
extern M2C_UNK CCommunicationErrorMenu_vtable;

/* Builds wireless error menu 0x2D and closes the current session. text is the id of the error text to show (stored
 * at +0x24). */
void *CCommunicationErrorMenu_Ctor(CCommunicationErrorMenu *self, s32 text, M2C_UNK arg2, s32 arg3) {
    CMenu_Ctor(self, 0x2D, text, arg2, arg3);
    self->vtable = &CCommunicationErrorMenu_vtable;
    WirelessSession_Close();
    self->errorTextId = text;
    return self;
}
