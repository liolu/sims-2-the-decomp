/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Actor_PushController(void *, s32, void *);
void ControllerParams_Dtor(void *);
s32 CAnimationControllerParams_Ctor(void *);
void CStatPanelController_StartUse(void *, s32);
void Sound_PlayAt(s32, s32);

/* Message 10: the Sim sim uses the panel; message 4: closes it with animation 0x88 and sound 0x103. */
s32 CStatPanelController_OnMessage(CStatPanelController *self, s32 message, void *sim) {
    u8 params[60];

    if (message != 4) {
        if (message == 0xA) {
            CStatPanelController_StartUse(self, (s32) sim);
        }
    } else {
        Sound_PlayAt(0x103, (s32) self->actor + 0x78);
        CAnimationControllerParams_Ctor(params);
        ((CAnimationControllerParams *) params)->animId      = 0x88;
        ((CAnimationControllerParams *) params)->targetActor = (s32) self->actor;
        ((CAnimationControllerParams *) params)->looping     = 0;
        Actor_PushController(sim, 3, params);
        ControllerParams_Dtor(params);
    }
    return 0;
}
