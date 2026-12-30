/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern s32 gBinkYuv[];

/* Saves the eight pixel format parameters and computes the alpha mask. Returns 1 if they changed, 0 if they are
 * identical. */
s32 BinkYuv_StorePixelFormat(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 alphaMask;
    s32 alphaShift;
    s32 a5;
    s32 a6;
    s32 a7;
    if (arg0 != gBinkYuv[6] || arg1 != gBinkYuv[0] || arg2 != gBinkYuv[2] || arg3 != gBinkYuv[4] || arg4 != gBinkYuv[14] ||
        arg5 != gBinkYuv[8] || arg6 != gBinkYuv[10] || arg7 != gBinkYuv[12]) {
        alphaMask    = (0xFF00FF & (0xFF00FF >> arg4)) << arg0;
        a5           = arg5;
        a6           = arg6;
        a7           = arg7;
        alphaShift   = arg0 - arg4;
        gBinkYuv[6]  = arg0;
        gBinkYuv[0]  = arg1;
        gBinkYuv[2]  = arg2;
        gBinkYuv[4]  = arg3;
        gBinkYuv[14] = arg4;
        gBinkYuv[8]  = a5;
        gBinkYuv[10] = a6;
        gBinkYuv[12] = a7;
        gBinkYuv[25] = alphaShift;
        gBinkYuv[26] = alphaMask;
        return 1;
    }
    return 0;
}
