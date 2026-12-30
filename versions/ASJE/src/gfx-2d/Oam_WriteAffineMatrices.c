/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s16 sx;
    s16 sy;
    u16 rot;
} In;

extern s16 gSinTable[];

static inline s16 SinIdx(int idx) {
    return gSinTable[(idx >> 4) << 1];
}

static inline s16 CosIdx(int idx) {
    return gSinTable[((idx >> 4) << 1) + 1];
}

static inline s32 FxMul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

/* Writes count affine matrices from the parameters params to the OAM table dest, with stride stride. */
void Oam_WriteAffineMatrices(In *params, u8 *dest, s32 count, s32 stride) {
    s32 i;
    for (i = 0; i < count; i++) {
        u16 rot = params->rot;
        s16 sy  = params->sy;
        s16 c   = CosIdx(rot);
        s16 sx  = params->sx;
        s16 s;
        *(s16 *) dest = (s32) ((c * (s64) sx + 0x800) >> 12);
        dest += stride;
        s             = SinIdx(rot);
        *(s16 *) dest = FxMul(s, sx);
        dest += stride;
        *(s16 *) dest = FxMul(-s, sy);
        dest += stride;
        *(s16 *) dest = FxMul(c, sy);
        dest += stride;
        params++;
    }
}
