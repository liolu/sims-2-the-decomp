/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

/* Starts a camera path (state 7): arg1 = 12-byte points with s16 x, y, z, pointCount = point count, speed = speed;
 * places the camera on the first point. */
void Camera_StartPath(void *camera, s16 *arg1, s8 pointCount, volatile s32 speed) {
    volatile s32 fr[9];
    s32 nx;
    s32 ny;
    s32 nz;
    s32 changed;
    s32 a;
    u8 *cameraBytes = (u8 *) camera;

    ((CCamera *) cameraBytes)->state     = 7;
    ((CCamera *) cameraBytes)->unk_2B4   = arg1;
    ((CCamera *) cameraBytes)->unk_2BD   = pointCount;
    ((CCamera *) cameraBytes)->lookSpeed = speed;
    changed                              = 0;
    ((CCamera *) cameraBytes)->unk_2BE   = 0;
    nx                                   = arg1[0] << 12;
    fr[5]                                = nx;
    ny                                   = arg1[1] << 12;
    fr[6]                                = ny;
    nz                                   = arg1[2] << 12;
    fr[7]                                = nz;
    if ((a = *(s32 *) cameraBytes, fr[0] = a, nx != a) || (a = ((CCamera *) cameraBytes)->posY, fr[1] = a, ny != a) ||
        (a = ((CCamera *) cameraBytes)->posZ, fr[2] = a, nz != a)) {
        changed = 1;
    }
    if (changed != 0) {
        *(s32 *) cameraBytes             = fr[5];
        a                                = fr[6];
        fr[3]                            = a;
        ((CCamera *) cameraBytes)->posY  = a;
        a                                = fr[7];
        fr[4]                            = a;
        ((CCamera *) cameraBytes)->posZ  = a;
        ((CCamera *) cameraBytes)->dirty = 1;
    }
    ((CCamera *) cameraBytes)->unk_2BE = (u8) (((CCamera *) cameraBytes)->unk_2BE + 1);
}
