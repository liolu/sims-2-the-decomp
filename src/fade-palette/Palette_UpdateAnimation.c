/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    s32 v;
} W;
void Palette_SetAnimationTime(void *, W, s32);

/* Advances the time of palette animation anim and reverses its speed at the bounds 0 and 1 (ping-pong). */
void Palette_UpdateAnimation(u8 *anim) {
    volatile s32 fr[17];
    enum {
        Z = 0
    } z;
    s32 speed;
    s32 step;
    s32 newTime;
    enum {
        K = 0x1000
    } r2;
    if (anim[0x14] == 0) {
        return;
    }
    z     = 0;
    fr[1] = z;
    fr[8] = z;
    speed = *(volatile s32 *) (anim + 0x10);
    if (speed == z) {
        return;
    }
    step    = *(volatile s32 *) (anim + 0x10);
    r2      = 0x1000;
    fr[9]   = step;
    newTime = *(s32 *) (anim + 0xc) + step;
    fr[0]   = newTime;
    fr[2]   = r2;
    fr[10]  = r2;
    if (newTime >= r2) {
        newTime                = -speed;
        fr[3]                  = r2;
        fr[11]                 = r2;
        fr[0]                  = r2;
        fr[4]                  = newTime;
        fr[12]                 = newTime;
        *(s32 *) (anim + 0x10) = newTime;
    } else {
        fr[5]  = z;
        fr[13] = z;
        if (newTime <= z) {
            newTime                = -speed;
            fr[6]                  = z;
            fr[14]                 = z;
            fr[0]                  = z;
            fr[7]                  = newTime;
            fr[15]                 = newTime;
            *(s32 *) (anim + 0x10) = newTime;
        }
    }
    Palette_SetAnimationTime(anim, *(W *) fr, 1);
}
