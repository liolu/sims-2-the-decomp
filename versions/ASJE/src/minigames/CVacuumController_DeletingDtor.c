/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 CVacuumController_vtable;

void CAnimationControllerParams_Ctor(void *);
void CAttachObjectControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, s32);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);
void CController_BaseDtor(void *);
void Mem_Delete(void *);

/* Deleting destructor: makes the player put the vacuum away (animation 0x4C, sound 0x115), empties their hand,
 * then frees the memory. */
void *CVacuumController_DeletingDtor(u8 *self) {
    u8 animParams[0x3C];
    u8 attachParams[0x24];

    *(u32 *) self = (u32) &CVacuumController_vtable;
    CAnimationControllerParams_Ctor(animParams);
    ((CAnimationControllerParams *) animParams)->targetActor = *(s32 *) (self + 4);
    ((CAnimationControllerParams *) animParams)->animId      = 0;
    ((CAnimationControllerParams *) animParams)->looping     = 1;
    ((CAnimationControllerParams *) animParams)->unk_36      = 1;
    Actor_PushController(*(void **) (self + 4), 3, animParams, 0);
    CAttachObjectControllerParams_Ctor(attachParams);
    Actor_PushController(*(void **) (self + 4), 0x22, attachParams, 0);
    ((CAnimationControllerParams *) animParams)->animId  = 0x4C;
    ((CAnimationControllerParams *) animParams)->looping = 0;
    ((CAnimationControllerParams *) animParams)->unk_36  = 0;
    ((CAnimationControllerParams *) animParams)->soundId = 0x115;
    Actor_PushController(*(void **) (self + 4), 3, animParams, 0);
    Actor_PlayAnim(*(void **) (*(u8 **) (self + 4) + 0x1C), 0x88, 0, 1, 0);
    ControllerParams_Dtor(attachParams);
    ControllerParams_Dtor(animParams);
    ControllerParams_Dtor(self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
