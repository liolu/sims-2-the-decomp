/* compiler: 1.2/sp2p3 -pragma "opt_dead_assignments off" */
#include "m2c.h"

typedef struct T {
    u32 a;
    u32 b;
} T;

typedef struct S {
    T *ptr;
    T *ptr2;
    T buf[0x260];
    u8 used[0x20];
    u8 count;
    u8 count2;
    u8 flag;
    u8 pad;
} S;

void Mem_DmaCopy(s32, void *, s32, s32, s32);
extern s32 gScreen;
extern S gOam[];
extern const T data_0211e5d8;

static inline void SetEntry(u32 idx, u32 *v) {
    u8 *base;

    base                = (u8 *) gOam[gScreen].ptr + idx * 8;
    *(u32 *) (base)     = v[0];
    *(u32 *) (base + 4) = v[1];
    base                = (u8 *) gOam[gScreen].ptr + 0x400 + idx * 8;
    *(u32 *) (base)     = v[0];
    *(u32 *) (base + 4) = v[1];
}

/* Initializes the hardware sprite state of both screens (gOam, 0x132C bytes each) and hides all entries. */
void Oam_Init(void) {
    T t;
    u32 i;
    u32 j;
    s32 off;
    u8 *c2;
    u8 *c1;
    u8 *fl;

    *(s32 *) &gScreen = 1;
    gOam[gScreen].ptr = gOam[gScreen].buf;
    t                 = data_0211e5d8;
    for (i = 0; i < 0x80; i++) {
        SetEntry(i, (u32 *) &t);
    }
    Mem_DmaCopy(3, gOam[gScreen].ptr, gScreen * 0x400 + 0x7000000, 0x400, 0x20);
    c2            = &gOam[0].count2;
    c1            = &gOam[0].count;
    off           = gScreen * sizeof(S);
    c2[(s32) off] = 0;
    c1[(s32) off] = 0;
    for (j = 0; j < 0x20; j++) {
        ((S *) ((u8 *) gOam + (s32) off))->used[j] = 0;
    }
    gOam[gScreen].ptr2                                      = gOam[gScreen].buf + 0x100;
    fl                                                      = &gOam[0].flag;
    fl[gScreen * sizeof(S)]                                 = 0;
    *(s32 *) &gScreen                                       = 0;
    ((S *) ((s32) gOam + (s32) (gScreen * sizeof(S))))->ptr = gOam[gScreen].buf;
    for (i = 0; i < 0x80; i++) {
        SetEntry(i, (u32 *) &t);
    }
    Mem_DmaCopy(3, gOam[gScreen].ptr, gScreen * 0x400 + 0x7000000, 0x400, 0x20);
    off           = gScreen * sizeof(S);
    c2[(s32) off] = 0;
    c1[(s32) off] = 0;
    for (j = 0; j < 0x20; j++) {
        ((S *) ((u8 *) gOam + (s32) off))->used[j] = 0;
    }
    gOam[gScreen].ptr2      = gOam[gScreen].buf + 0x100;
    fl[gScreen * sizeof(S)] = 0;
}
