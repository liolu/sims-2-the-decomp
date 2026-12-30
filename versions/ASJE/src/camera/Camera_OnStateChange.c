/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 gCamera;
extern void Sound_Stop(s32 a);

/* Called after every state change: state 1 restores the start position and angle (+0x24C, +0x258); recomputes the
 * looked-at point and stops the shake. */
void Camera_OnStateChange(u8 *camera) {
    volatile s32 fr[20];
    u8 *g;
    CCamera *o;
    s32 chg;
    s32 r3;
    s32 ip;
    s32 v, w, x;
    s32 p, q, r;
    s32 *t;

    ((u8 *) o) = camera;
    if ((u32) * (s32 *) &o->state >= 10) {
        o->state = 0;
    }
    switch (o->state) {
        case 1:
            v     = *(s32 *) (&gCamera + 0x0);
            fr[2] = v;
            if (*(volatile s32 *) ((u8 *) &o->startPos.x) != v ||
                (v = *(s32 *) (&gCamera + 0x4), fr[3] = v, *(volatile s32 *) ((u8 *) &o->startPos.y) != v) ||
                (v = *(s32 *) (&gCamera + 0x8), fr[4] = v, *(volatile s32 *) ((u8 *) &o->startPos.z) != v)) {
                chg = 1;
            } else {
                chg = 0;
            }
            if (chg != 0) {
                v                  = *(volatile s32 *) ((u8 *) &o->startPos.x);
                g                  = &gCamera;
                fr[5]              = v;
                *(s32 *) (g + 0x0) = v;
                v                  = *(volatile s32 *) ((u8 *) &o->startPos.y);
                fr[6]              = v;
                *(s32 *) (g + 0x4) = v;
                v                  = *(volatile s32 *) ((u8 *) &o->startPos.z);
                fr[7]              = v;
                *(s32 *) (g + 0x8) = v;
                *(u8 *) (g + 0x64) = 1;
            }
            r3    = 0;
            v     = *(s32 *) (&gCamera + 0xc);
            ip    = r3;
            fr[8] = v;
            if (*(volatile s32 *) ((u8 *) &o->startRot.x) == v) {
                v     = *(s32 *) (&gCamera + 0x10);
                fr[9] = v;
                if (*(volatile s32 *) ((u8 *) &o->startRot.y) == v) {
                    ip = 1;
                }
            }
            if (ip != 0) {
                v      = *(s32 *) (&gCamera + 0x14);
                fr[10] = v;
                if (*(volatile s32 *) ((u8 *) &o->startRot.z) == v) {
                    r3 = 1;
                }
            }
            if (r3 == 0) {
                v                   = *(volatile s32 *) ((u8 *) &o->startRot.x);
                g                   = &gCamera;
                fr[11]              = v;
                *(s32 *) (g + 0xc)  = v;
                v                   = *(volatile s32 *) ((u8 *) &o->startRot.y);
                fr[12]              = v;
                *(s32 *) (g + 0x10) = v;
                v                   = *(volatile s32 *) ((u8 *) &o->startRot.z);
                fr[13]              = v;
                *(s32 *) (g + 0x14) = v;
                *(u8 *) (g + 0x64)  = 1;
            }
            break;
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
    }
    t = (s32 *) o->followPos;
    if (t != 0) {
        p          = o->offsetZ;
        fr[14]     = p;
        q          = o->offsetY;
        fr[15]     = q;
        r          = o->offsetX;
        fr[16]     = r;
        v          = t[0] + r;
        fr[17]     = v;
        w          = t[1] + q;
        fr[18]     = w;
        x          = t[2] + p;
        fr[19]     = x;
        o->lookAtX = v;
        v          = fr[18];
        fr[0]      = v;
        o->lookAtY = v;
        v          = fr[19];
        fr[1]      = v;
        o->lookAtZ = v;
    }
    o->shaking    = 0;
    o->shakeTimer = 0;
    Sound_Stop(o->shakeSound);
    o->shakeSound = -1;
}
