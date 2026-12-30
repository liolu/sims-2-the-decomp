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

/* Frees affine matrix slot slot of the current screen (usage table +0x1308). */
void Oam_FreeAffineSlot(u16 slot) {
    s32 cur = gScreen;
    s32 off = cur * sizeof(S);
    S *s;
    u8 *c;
    gOam[cur].used[slot] = 0;
    if (slot != gOam[cur].count - 1) {
        return;
    }
    s = (S *) ((u8 *) gOam + off);
    c = &s->count;
    while (*c != 0 && s->used[slot] == 0) {
        (*c)--;
        slot--;
    }
}
