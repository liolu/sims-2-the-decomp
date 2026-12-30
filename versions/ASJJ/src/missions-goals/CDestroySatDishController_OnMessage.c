/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CAttachObjectControllerParams_Ctor(void *);
void CAttachedObjAnimControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, s32);
void ControllerParams_Dtor(void *);

/* Message 0x3A: attaches the dizziness effect (object 0x111, animation 200) to the giant player, waits 60 frames
 * then removes it. */
s32 CDestroySatDishController_OnMessage(CDestroySatDishController *self, s32 message) {
    u8 attachParams[0x24];
    u8 animParams[0x18];
    u8 waitParams[0x4c];

    if (message == 0x3a) {
        CAttachObjectControllerParams_Ctor(attachParams);
        CAttachedObjAnimControllerParams_Ctor(animParams);
        CWaitForControllerParams_Ctor(waitParams);
        Actor_PushController(self->actor, 0x22, attachParams, 0);
        ((CWaitForControllerParams *) waitParams)->duration = 0x3c;
        ((CWaitForControllerParams *) waitParams)->waitAnim = 0x135;
        Actor_PushController(self->actor, 8, waitParams, 0);
        ((CAttachedObjAnimControllerParams *) animParams)->animId = 200;
        Actor_PushController(self->actor, 0x23, animParams, 0);
        ((CAttachObjectControllerParams *) attachParams)->animId = 0;
        ((CAttachObjectControllerParams *) attachParams)->unk_10 = 0x111;
        ((CAttachObjectControllerParams *) attachParams)->unk_12 = 0x111;
        Actor_PushController(self->actor, 0x22, attachParams, 0);
        ControllerParams_Dtor(waitParams);
        ControllerParams_Dtor(animParams);
        ControllerParams_Dtor(attachParams);
    }
    return 0;
}
