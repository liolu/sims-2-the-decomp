/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef s32 (*Fn)(s32);
typedef struct {
    s32 v;
    u8 pad[0x1C];
} T;

extern s32 gScreen;
extern u32 data_027e0004;
extern T data_0213d91c[];
extern T gFades[];
extern T data_0213d924[];
extern Fn data_0211e77c[];
extern Fn data_0211e784[];

/* Advances the fade of the current screen, fading in (bit 1) or out (bit 2), and clears its flags when done. */
s32 Fade_Update(void) {
    s32 cur   = gScreen;
    s32 busy  = 0;
    u32 flags = gFades[cur].v;

    if (flags & 1) {
        busy = data_0211e77c[data_0213d91c[cur].v](data_0213d924[cur].v);
    } else if (flags & 2) {
        busy = data_0211e784[data_0213d91c[cur].v](data_0213d924[cur].v);
    }
    if (busy == 0) {
        data_027e0004 &= ~(0x4000 << gScreen);
        gFades[gScreen].v = 0;
    }
    flags             = gFades[gScreen].v;
    gFades[gScreen].v = flags & ~4;
    return busy;
}
