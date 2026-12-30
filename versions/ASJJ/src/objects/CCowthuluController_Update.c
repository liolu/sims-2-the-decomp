/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Sound_SetPosition(s32, s32);

/* Moves the looping sound (+0x28) with the actor; does nothing if no sound is playing (-1). */
void CCowthuluController_Update(CCowthuluController *self) {
    s32 handle;

    handle = self->loopSound;
    if (handle == -1) {
        return;
    }
    Sound_SetPosition(handle, (s32) self->actor + 0x78);
}
