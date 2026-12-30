/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK SocialGame_Update();

/* Advances the social meeting +0x28 with SocialGame_Update; does nothing for the passive participant (null
 * object). */
void CSocialController_Update(CSocialController *self) {
    if (self->unk_28 == 0) {
        return;
    }
    SocialGame_Update();
}
