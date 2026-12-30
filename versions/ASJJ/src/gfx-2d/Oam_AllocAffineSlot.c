/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct S {
    u8 pad[0x1308];
    u8 used[0x20];
    u8 count;
    u8 pad2[3];
} S;
extern s32 gScreen;
extern S gOam[];

/* Reserves one of the 32 affine matrix slots of the current screen and returns its index. */
u16 Oam_AllocAffineSlot(void) {
    s32 off;
    u16 i;
    u16 remaining;
    S *oam;
    off       = gScreen * sizeof(S);
    oam       = (S *) ((u8 *) gOam + off);
    i         = 0;
    remaining = 0x20;
    do {
        if (oam->used[i] == 1) {
            i++;
        } else {
            gOam->used[off + i] = 1;
            if (i >= (&gOam->count)[off]) {
                (&gOam->count)[off]++;
            }
            return i;
        }
    } while (--remaining);
    return i;
}
