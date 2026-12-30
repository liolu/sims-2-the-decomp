/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

s32 Sound_Play(s32 n);

/* Starts a camera shake: duration = duration in frames, strength = strength (kept at +0x2AC), endGroup = group
 * spawned and endScriptLine = script line run when it ends; plays sound 9. */
void Camera_StartShake(CCamera *camera, u16 duration, s32 strength, u8 endGroup, u8 endScriptLine) {
    volatile s32 t[2];
    s32 v;

    camera->shaking        = 1;
    camera->shakeTimer     = duration;
    v                      = strength << 12;
    t[0]                   = v;
    t[1]                   = v;
    camera->shakeStrength  = v;
    camera->shakeEndGroup  = endGroup;
    camera->shakeEndScript = endScriptLine;
    camera->shakeSound     = Sound_Play(9);
}
