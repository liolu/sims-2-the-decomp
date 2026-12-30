/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
void Actor_AddController(s32, s32, void *, void *);
void ControllerParams_Dtor(void *);
void CIdleControllerParams_Ctor(void *);
s32 Random_GetUpTo(s32);

/* On message 0 (move finished), sets a pause of 15 to 115 frames and adds an idle controller. Always returns 0. */
s32 CRandomWalkController_OnMessage(CRandomWalkController *self, s32 message) {
    u8 fr[32];

    if (message == 0) {
        if (self->pauseBetweenWalks != 0) {
            self->unk_50     = 0;
            self->pauseTimer = Random_GetUpTo(0x64) + 0xF;
            CIdleControllerParams_Ctor(fr);
            *(volatile u8 *) (fr + 16) = self->useCharacterAnims;
            Actor_AddController((s32) self->actor, 1, fr, self);
            ControllerParams_Dtor(fr);
        }
        return 0;
    }
    return 0;
}
