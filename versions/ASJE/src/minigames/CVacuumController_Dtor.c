/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern void Actor_PlayAnim(void *, s32, s32, s32, s32);
extern void Actor_PushController(void *, s32, void *, ...);
extern void CController_BaseDtor(void *);
extern void ControllerParams_Dtor(void *);
extern void CAnimationControllerParams_Ctor(void *);
extern void CAttachObjectControllerParams_Ctor(void *);
extern u8 CVacuumController_vtable;

/* Complete destructor: makes the player put the vacuum away (animation 0x4C, sound 0x115) without freeing the
 * controller's memory. */
void *CVacuumController_Dtor(void *self) {
    u8 animParams[60];
    u8 attachParams[40];

    *(void **) self = &CVacuumController_vtable;
    CAnimationControllerParams_Ctor(animParams);
    *(void **) (animParams + 32)                         = *(void **) ((u8 *) self + 4);
    ((CAnimationControllerParams *) animParams)->animId  = 0;
    ((CAnimationControllerParams *) animParams)->looping = 1;
    ((CAnimationControllerParams *) animParams)->unk_36  = 1;
    Actor_PushController(*(void **) ((u8 *) self + 4), 3, animParams, 0);
    CAttachObjectControllerParams_Ctor(attachParams);
    Actor_PushController(*(void **) ((u8 *) self + 4), 0x22, attachParams, 0);
    ((CAnimationControllerParams *) animParams)->animId  = 0x4C;
    ((CAnimationControllerParams *) animParams)->looping = 0;
    ((CAnimationControllerParams *) animParams)->unk_36  = 0;
    ((CAnimationControllerParams *) animParams)->soundId = 0x115;
    Actor_PushController(*(void **) ((u8 *) self + 4), 3, animParams, 0);
    Actor_PlayAnim(*(void **) (*(u8 **) ((u8 *) self + 4) + 0x1C), 0x88, 0, 1, 0);
    ControllerParams_Dtor(attachParams);
    ControllerParams_Dtor(animParams);
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    return self;
}
