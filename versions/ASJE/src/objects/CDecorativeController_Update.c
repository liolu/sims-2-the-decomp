/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Sound_SetPosition(s32, s32);

/* Makes the looping sound (+0x28), if any, follow the decorative object position; nothing if the handle is -1. */
void CDecorativeController_Update(CDecorativeController *self) {
    s32 handle;

    handle = self->unk_28;
    if (handle == -1) {
        return;
    }
    Sound_SetPosition(handle, (s32) self->actor + 0x78);
}
