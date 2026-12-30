/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 CMetalDetectorController_vtable;

void *CAnimationControllerParams_Ctor(void *p);
void Actor_PushController(void *o, s32 k, void *a, s32 f);
void CAttachObjectControllerParams_Ctor(void *p);
void Actor_PlayAnim(s32 a, s32 b, s32 c, s32 d, s32 e);
void ControllerParams_Dtor(void *p);
void CController_BaseDtor(void *p);
void Mem_Delete(void *p);

/* Deleting destructor: makes the player put away the detector (animation 0x4C), empties the hand, then frees the
 * memory. */
void *CMetalDetectorController_DeletingDtor(void *self) {
    u8 animParams[0x3C];
    u8 attachParams[0x28];

    *(void **) self = &CMetalDetectorController_vtable;
    CAnimationControllerParams_Ctor(animParams);
    *(void **) (animParams + 0x20)                       = *(void **) ((u8 *) self + 4);
    ((CAnimationControllerParams *) animParams)->animId  = 0;
    ((CAnimationControllerParams *) animParams)->looping = 1;
    ((CAnimationControllerParams *) animParams)->unk_36  = 1;
    Actor_PushController(*(void **) ((u8 *) self + 4), 3, animParams, 0);
    CAttachObjectControllerParams_Ctor(attachParams);
    Actor_PushController(*(void **) ((u8 *) self + 4), 0x22, attachParams, 0);
    ((CAnimationControllerParams *) animParams)->looping = 0;
    ((CAnimationControllerParams *) animParams)->unk_36  = 0;
    ((CAnimationControllerParams *) animParams)->animId  = 0x4C;
    Actor_PushController(*(void **) ((u8 *) self + 4), 3, animParams, 0);
    Actor_PlayAnim(*(s32 *) (*(u8 **) ((u8 *) self + 4) + 0x1C), 0x87, 0, 1, 1);
    ControllerParams_Dtor(attachParams);
    ControllerParams_Dtor(animParams);
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
