/* compiler: 1.2/sp3 -pragma "opt_propagation off" */
#include "m2c.h"

typedef struct Func020dcdbcElem {
    u8 unk_00[0x28];
    s32 unk_28;
    u8 unk_2C[0x4];
} Func020dcdbcElem;

typedef struct Func020dcdbcSub {
    u8 unk_00[0x14];
    s32 idx;
    Func020dcdbcElem arr[1];
} Func020dcdbcSub;

typedef struct Func020dcdbcSub2 {
    u8 unk_00[0x6c];
    u32 rate;
} Func020dcdbcSub2;

typedef struct Func020dcdbcObj {
    u32 f0;
    u32 f4;
    u8 unk_08[0x14 - 0x8];
    u32 f14;
    u32 f18;
    u8 unk_1C[0x20 - 0x1c];
    u32 f20;
    u8 unk_24[0xb8 - 0x24];
    Func020dcdbcSub *b8;
    s32 bc;
    s32 c0;
    u8 unk_C4[0xd4 - 0xc4];
    u32 d4;
    u8 unk_D8[0xdc - 0xd8];
    s32 dc;
    u8 unk_E0[0xe8 - 0xe0];
    s32 e8;
    u8 unk_EC[0xf0 - 0xec];
    u8 f0obj[0x100 - 0xf0];
    void (*cb)(void *);
    u8 unk_104[0x114 - 0x104];
    s32 f114;
    u8 unk_118[0x11c - 0x118];
    s32 f11c;
    u8 unk_120[0x138 - 0x120];
    union {
        u32 u;
        s32 s;
    } f138;
    u32 f13c;
    u8 unk_140[0x23c - 0x140];
    u32 w;
    u32 h;
    u8 unk_244[0x258 - 0x244];
    s32 f258;
    u8 unk_25C[0x268 - 0x25c];
    u32 f268;
    s32 f26c;
    u32 f270;
    u8 unk_274[0x2d0 - 0x274];
    u32 f2d0;
    u8 unk_2D4[0x2e0 - 0x2d4];
    u32 f2e0;
    u32 f2e4;
    s32 f2e8;
    u8 unk_2EC[0x2f0 - 0x2ec];
    Func020dcdbcSub2 *f2f0;
    s32 f2f4;
    s32 f2f8;
    s32 f2fc;
    u8 unk_300[0x324 - 0x300];
    u32 f324;
    u32 f328;
} Func020dcdbcObj;

u32 mult64anddiv(u32, u32, u32);
u32 mult64andshift(u32, u32, u32);
void BinkYuv_SelectConverter(u32, s32);
void Bink_StartSyncTimer(Func020dcdbcObj *);
u32 RADTimerRead(void);
void BinkYuv_BlitAll(s32, s32, s32, s32, s32, void *, u32, u32, u32, u32, u32);
void BinkYuv_BlitMasked(s32, s32, s32, s32, s32, s32, s32, void *, u32, u32, u32, u32, u32);

/* Copies a rectangle of the decoded frame to a buffer (destination, pitch, height, x and y position, source
 * rectangle, format flags). Returns 1 if skipped. */
s32 BinkCopyToBufferRect(Func020dcdbcObj *bink, s32 dest, s32 pitch, s32 destHeight, s32 destX, s32 destY, u32 srcX, u32 srcY,
                         u32 srcWidth, u32 srcHeight, u32 flags) {
    s32 skipped = 0;
    if (bink == NULL) {
        return 0;
    }
    if (dest == 0) {
        return 0;
    }
    if (bink->b8 == NULL) {
        return skipped;
    }
    srcX      = mult64anddiv(srcX, bink->w, bink->f0);
    srcWidth  = mult64anddiv(srcWidth, bink->w, bink->f0);
    srcY      = mult64anddiv(srcY, bink->h, bink->f4);
    srcHeight = mult64anddiv(srcHeight, bink->h, bink->f4);
    if (srcX >= bink->w) {
        srcX = bink->w;
    }
    if (srcY >= bink->h) {
        srcY = bink->h;
    }
    if (srcX + srcWidth > bink->w) {
        srcWidth = bink->w - srcX;
    }
    if (srcY + srcHeight > bink->h) {
        srcHeight = bink->h - srcY;
    }
    if (srcWidth == 0 || srcHeight == 0 || bink->f2f8 != 0) {
        return bink->f2f8;
    }
    bink->f11c = 1;
    flags |= bink->f20 & 0x70030000;
    if (bink->b8->arr[0].unk_28 == 0) {
        flags &= ~0x800;
    }
    BinkYuv_SelectConverter(flags, bink->b8->arr[0].unk_28 != 0);
    if (pitch < 0) {
        dest += -pitch * (destHeight - destY - 1);
        destY = 0;
    }
    if (bink->f2e8 != 0 && bink->f14 != 0 && bink->dc == 0) {
        u32 now;
        u32 t;
        u32 d;
        u32 lat;
        Bink_StartSyncTimer(bink);
        now = RADTimerRead();
        t   = mult64anddiv((bink->f258 - bink->f26c) * 1000, bink->f18, bink->f14);
        t   = mult64andshift(t, bink->f2f0->rate, 16);
        lat = bink->f328;
        d   = now - (bink->f268 + lat);
        if (d >= t) {
            if (d - t > bink->f270) {
                bink->f324++;
                if (bink->f324 > 3) {
                    bink->f324 = 0;
                } else if ((flags & 0x80000) || (bink->f20 & 0x80000)) {
                    skipped = 1;
                } else {
                    bink->f2f8 = 1;
                    bink->f2f4 = 1;
                    bink->f2fc++;
                    bink->f11c = 0;
                    return 1;
                }
                goto skip;
            }
            bink->f324 = 0;
        }
        bink->f2f4 = 0;
    }
skip:
    if (bink->e8 == 0 && bink->f114 == 0 && !(flags & 0x200000)) {
        u32 n = bink->d4;
        if (n >= bink->f138.u) {
            n = bink->f138.s;
        }
        if (bink->f13c < n * 3 >> 2) {
            bink->cb(bink->f0obj);
        }
    }
    bink->f2d0 = flags;
    if ((flags & 0x80000000) || bink->f2e0 < bink->f2e4) {
        BinkYuv_BlitAll(dest, destX, destY, pitch, destHeight, &bink->b8->arr[bink->b8->idx], srcX, srcY, srcWidth, srcHeight,
                        flags);
    } else {
        BinkYuv_BlitMasked(dest, destX, destY, pitch, destHeight, bink->bc, bink->c0, &bink->b8->arr[bink->b8->idx], srcX,
                           srcY, srcWidth, srcHeight, flags);
    }
    bink->f11c = 0;
    return skipped;
}
