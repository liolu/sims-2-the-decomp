/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern s32 *gState;

/* In the rat suit (models 0x3B, 0x3C or State flag 0x20), ends the controller at once without changing outfit. */
void CClothingController_OnActivate(CClothingController *self) {
    u16 modelId;

    modelId = self->actor->id;
    if ((modelId != 0x3B) && (modelId != 0x3C) && !(*gState & 0x20)) {
        return;
    }
    self->forceChange   = 1;
    self->effectPending = 0;
    self->finished      = 1;
}
