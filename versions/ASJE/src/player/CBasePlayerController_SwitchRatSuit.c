/* compiler: 1.2/sp2p3 */
#include "classes.h"

extern s32 *gState;

/* Picks the model with or without the rat suit: suitMode = 1 puts it on, -1 takes it off, 0 toggles; adjusts State
 * flag 0x20 and locks the controls. */
void CBasePlayerController_SwitchRatSuit(CBasePlayerController *self, s32 suitMode) {
    u16 modelId;

    if (suitMode == 0) {
        modelId = self->actor->id;
        if (modelId == 0x39) {
            self->pendingModel = 0x3B;
            *gState |= 0x20;
        } else if (modelId == 0x3B) {
            self->pendingModel = 0x39;
            *gState &= ~0x20;
        } else if (modelId == 0x3A) {
            self->pendingModel = 0x3C;
            *gState |= 0x20;
        } else if (modelId == 0x3C) {
            self->pendingModel = 0x3A;
            *gState &= ~0x20;
        }
    } else if (suitMode == 1) {
        modelId = self->actor->id;
        if (modelId == 0x39) {
            self->pendingModel = 0x3B;
            *gState |= 0x20;
        } else if (modelId == 0x3A) {
            self->pendingModel = 0x3C;
            *gState |= 0x20;
        }
    } else if (suitMode == -1) {
        modelId = self->actor->id;
        if (modelId == 0x3B) {
            self->pendingModel = 0x39;
            *gState &= ~0x20;
        } else if (modelId == 0x3C) {
            self->pendingModel = 0x3A;
            *gState &= ~0x20;
        }
    }

    if (self->pendingModel != 0) {
        *gState |= 0x80;
    }
}
