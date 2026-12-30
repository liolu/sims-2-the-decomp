/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern u8 CMetalDetectorController_vtable;
void CAnimationControllerParams_Ctor(void *);
void CAttachObjectControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, s32);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);
void CController_BaseDtor(void *);

/* Complete destructor: makes the player put away the detector (animation 0x4C) and empties the hand, without
 * freeing the controller memory. */
void *CMetalDetectorController_Dtor(void *self) {
    u8 frame[0x64];

    *(u8 **) self = &CMetalDetectorController_vtable;
    CAnimationControllerParams_Ctor(frame);
    ((CAnimationControllerParams *) frame)->targetActor = *(s32 *) ((u8 *) self + 4);
    ((CAnimationControllerParams *) frame)->animId      = 0;
    ((CAnimationControllerParams *) frame)->looping     = 1;
    ((CAnimationControllerParams *) frame)->unk_36      = 1;
    Actor_PushController(*(void **) ((u8 *) self + 4), 3, frame, 0);
    CAttachObjectControllerParams_Ctor(frame + 0x3C);
    Actor_PushController(*(void **) ((u8 *) self + 4), 0x22, frame + 0x3C, 0);
    ((CAnimationControllerParams *) frame)->looping = 0;
    ((CAnimationControllerParams *) frame)->unk_36  = 0;
    ((CAnimationControllerParams *) frame)->animId  = 0x4C;
    Actor_PushController(*(void **) ((u8 *) self + 4), 3, frame, 0);
    Actor_PlayAnim(*(void **) (*(u8 **) ((u8 *) self + 4) + 0x1C), 0x87, 0, 1, 1);
    ControllerParams_Dtor(frame + 0x3C);
    ControllerParams_Dtor(frame);
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    return self;
}
