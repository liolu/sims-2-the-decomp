/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern M2C_UNK gTitleStates;

/* Calls the function of the current state (+0x25) from the gTitleStates table: wait, creation, fade, buttons,
 * choice reset. */
void CTitleSceenMenu_Update(CTitleSceenMenu *self) {
    void (*fn)(u8 *) = ((void (**)(u8 *)) &gTitleStates)[self->state];
    fn(((u8 *) self));
}
