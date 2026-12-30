/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern s32 FX_Atan2(s32, s32);

/* Turns the actor (yaw +0x88) toward position position; if faceAway is not zero, the actor turns its back to it. */
void Actor_FacePosition(CActor *actorBytes, s32 *position, s32 faceAway) {
    volatile s32 fr[30];
    s32 *actorWords = (s32 *) actorBytes;
    s32 *actorPos   = actorWords + 0x1e;
    s32 x, y, z, r, r2, r3, ip, ix, iy, iz, t;
    s32 yaw, ra, rb;

    z      = position[2];
    fr[3]  = z;
    y      = position[1];
    fr[4]  = y;
    x      = position[0];
    fr[5]  = x;
    fr[21] = actorPos[0] - x;
    fr[22] = actorPos[1] - y;
    fr[23] = actorPos[2] - z;
    if (faceAway == 0) {
        iz     = *(volatile s32 *) (actorPos + 2);
        fr[8]  = iz;
        iy     = *(volatile s32 *) (actorPos + 1);
        fr[9]  = iy;
        ix     = *(volatile s32 *) (actorPos + 0);
        fr[10] = ix;
        r3     = *(volatile s32 *) (position + 0) - ix;
        fr[24] = r3;
        r2     = *(volatile s32 *) (position + 1) - iy;
        fr[25] = r2;
        t      = *(volatile s32 *) (position + 2) - iz;
        fr[26] = t;
        fr[21] = r3;
        fr[1]  = r2;
        fr[22] = r2;
        fr[2]  = t;
        fr[23] = t;
    }
    t      = fr[23];
    ra     = fr[21];
    fr[7]  = t;
    fr[6]  = ra;
    yaw    = FX_Atan2(ra, t);
    fr[0]  = yaw;
    r2     = actorWords[0x21];
    ip     = 0;
    fr[20] = r2;
    fr[11] = r2;
    fr[27] = r2;
    fr[12] = yaw;
    fr[28] = yaw;
    r      = actorWords[0x23];
    r3     = 0;
    fr[13] = r;
    fr[29] = r;
    fr[14] = r2;
    if (r2 == (s32) (u32) r2) {
        t      = *(volatile s32 *) (actorWords + 0x22);
        fr[15] = t;
        if (yaw == t) {
            r3 = 1;
        }
    }
    if (r3 != 0) {
        t      = *(volatile s32 *) (actorWords + 0x23);
        ra     = fr[29];
        fr[16] = t;
        if (ra == t) {
            ip = 1;
        }
    }
    if (ip != 0) {
        return;
    }
    t                          = fr[27];
    fr[17]                     = t;
    actorWords[0x21]           = t;
    t                          = fr[28];
    fr[18]                     = t;
    actorWords[0x22]           = t;
    t                          = fr[29];
    fr[19]                     = t;
    actorWords[0x23]           = t;
    actorBytes->transformDirty = 1;
}
