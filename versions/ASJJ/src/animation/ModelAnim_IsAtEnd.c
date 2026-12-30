/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern s32 gFxZero;

/* Returns 1 if the next step (speed +0xA8, depending on direction) would reach the start or end of the main
 * animation. */
s32 ModelAnim_IsAtEnd(ModelAnim *anim) {
    volatile s32 sp[8];
    s32 *p;
    s32 *slotObject;
    s32 nextFrame;
    s32 speed;
    s32 frameCount;

    slotObject = (s32 *) anim->mainAnim;
    if (slotObject == NULL) {
        return 0;
    }
    speed = anim->speed;
    sp[0] = speed;
    if (((u32) (anim->flags << 0x1C) >> 0x1F) == 1) {
        speed = -speed;
        sp[1] = speed;
        sp[4] = speed;
        sp[0] = speed;
    }
    sp[5] = sp[0];
    if (slotObject != NULL) {
        p     = (s32 *) &sp[2];
        sp[2] = *slotObject;
    } else {
        p     = (s32 *) &sp[2];
        sp[2] = gFxZero;
    }
    nextFrame = *p + sp[5];
    if (nextFrame <= gFxZero || (frameCount = *(u16 *) (*(u8 **) ((u8 *) anim->mainAnim + 8) + 4) << 0xC, sp[3] = frameCount,
                                 sp[6] = frameCount, nextFrame >= frameCount)) {
        return 1;
    }
    return 0;
}
