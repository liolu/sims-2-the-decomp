#include "m2c.h"

/* Returns animation number index of animation file file, or 0 if absent. */
s32 NNS_G3dGetAnmByIdx(s32 file, s32 index) {
    s32 p    = file + *(s32 *) (file + *(u16 *) (file + 0xc));
    s32 off  = *(u16 *) (p + 0xe);
    s32 base = p + 8 + off;
    s32 v    = *(u16 *) base;
    s32 q    = base + 4 + v * index;
    if (q != 0) {
        return p + *(s32 *) q;
    }
    return 0;
}
