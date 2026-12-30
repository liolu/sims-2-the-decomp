/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CControllerManager_KillChildren(u8 *a, u8 *b);
void CAnimationControllerParams_Ctor(u8 *arg0);
void Actor_PushController(u8 *a, s32 b, u8 *c, u8 *d);
void ControllerParams_Dtor(u8 *arg0);

/* On message 5 (end of wait), plays animation 0x40 if the partner answered, else animation 1, then finishes. */
s32 CHighFiveController_OnMessage(CHighFiveController *self, s32 message, u8 *data) {
    u8 animParams[0x38];
    s32 answered;

    if (message == 5) {
        answered = data[0];
        CControllerManager_KillChildren(*(u8 **) (((u8 *) self) + 4) + 0xE0, ((u8 *) self));
        CAnimationControllerParams_Ctor(animParams);
        if (answered != 0) {
            ((CAnimationControllerParams *) animParams)->animId         = 0x40;
            ((CAnimationControllerParams *) animParams)->sendEndMessage = 1;
        } else {
            ((CAnimationControllerParams *) animParams)->animId         = 1;
            ((CAnimationControllerParams *) animParams)->sendEndMessage = 1;
        }
        Actor_PushController(*(u8 **) (((u8 *) self) + 4), 3, animParams, ((u8 *) self));
        self->finished = 1;
        ControllerParams_Dtor(animParams);
        return 0;
    }
    return 0;
}
