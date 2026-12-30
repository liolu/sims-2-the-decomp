/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActorObject_SetDirtyVariant(s32, u16, M2C_UNK);
s32 Hotel_IsPenthouseOccupied(void *);
extern GameState *gState;

/* Replaces the object with its dirty or clean version with CActorObject_SetDirtyVariant, only in a hotel room,
 * then finishes. */
void CSetDirtyController_Update(CSetDirtyController *self) {
    M2C_UNK dirtyMode;

    if (self->target == 0) {
        self->target = (s32) (s32) self->actor;
    }
    if ((gState->unk_44E0 != -1) && (Hotel_IsPenthouseOccupied(gState->hotel) == 0)) {
        if (self->makeDirty != 0) {
            dirtyMode = 1;
        } else {
            dirtyMode = 0;
        }
        CActorObject_SetDirtyVariant(self->target, self->cleanId, dirtyMode);
    }
    self->finished = 1;
}
