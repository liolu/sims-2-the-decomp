#include "classes.h"
#include "m2c.h"

/* Sets the main animation directly to its last frame (frame count of the resource). */
void ModelAnim_SetLastFrame(ModelAnim *anim) {
    volatile s32 tmp[2];
    u8 *slotObject;
    s32 lastFrame;
    slotObject = (u8 *) anim->mainAnim;
    if (slotObject == 0) {
        return;
    }
    lastFrame           = (s32) (*(u16 *) (*(u8 **) (slotObject + 0x8) + 0x4) << 12);
    tmp[0]              = lastFrame;
    tmp[1]              = lastFrame;
    *(s32 *) slotObject = lastFrame;
}
