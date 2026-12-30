/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct {
    u32 buf;
    u32 *p;
    u32 bits;
} BitStreamView;

/* Reads the 63 AC coefficients of a DCT block bit plane by bit plane and stores them in line order; the DC
 * coefficient is read elsewhere. */
void BinkVideo_ReadDctCoefs(u16 *dst, BitStreamView *bs) {
    u8 queue[132];
    union {
        u16 h[64];
        u32 w[32];
    } cu = {0};
    u32 bitPlane;
    u8 *head;
    u8 *tail;
    u8 *q;
    u32 *p;
    u32 cache;
    u32 available;
    u8 planeCount;
    s32 base;
    u32 sign;
    u32 mask;
    u32 c;
    u32 w;
    u32 v;
    u32 esc;
    s32 x;
    u32 d;
    u8 *r;

    cache     = bs->buf;
    available = bs->bits;
    p         = bs->p;
    if (available < 4) {
        w          = *p;
        planeCount = (cache | (w << available)) & 0xF;
        cache      = w >> (4 - available);
        available  = available + 32 - 4;
        p++;
    } else {
        planeCount = cache & 0xF;
        cache >>= 4;
        available -= 4;
    }
    head    = &queue[68];
    head[0] = 0x10;
    head[1] = 0x60;
    head[2] = 0xB0;
    head[3] = 0x07;
    head[4] = 0x0B;
    head[5] = 0x0F;
    tail    = head + 6;
    base    = 1 << (planeCount - 1);
    for (bitPlane = planeCount; bitPlane > 1; bitPlane--) {
        sign = 1 << (bitPlane - 1);
        mask = sign - 1;
        for (q = head; q < tail;) {
            c = *q;
            if (c == 0) {
                goto next1;
            }
            if (available == 0) {
                w         = *p++;
                available = 31;
                cache     = w >> 1;
            } else {
                w = cache;
                cache >>= 1;
                available--;
            }
            if ((w & 1) == 0) {
                goto next1;
            }
            switch (c & 3) {
                case 0:
                    c >>= 2;
                    *q = ((c + 4) << 2) + 1;
                    goto children1;
                case 1:
                    *q = (c & ~3) + 2;
                    c >>= 2;
                    *tail++ = ((c + 4) << 2) + 2;
                    *tail++ = ((c + 8) << 2) + 2;
                    *tail++ = ((c + 12) << 2) + 2;
                    continue;
                case 2:
                    *q++ = 0;
                    c >>= 2;
                children1:
                    if (available == 0) {
                        cache = *p++;
                        if (cache & 1) {
                            cache >>= 1;
                            available = 31;
                            esc       = 1;
                        } else {
                            v = cache >> 1;
                            cache >>= bitPlane + 1;
                            available = 31 - bitPlane;
                            esc       = 0;
                        }
                    } else {
                        available--;
                        if (cache & 1) {
                            goto escape0;
                        }
                        if (available >= bitPlane) {
                            goto fast0;
                        }
                        w         = *p++;
                        v         = (cache >> 1) | (w << available);
                        cache     = w >> (bitPlane - available);
                        available = available + 32 - bitPlane;
                        esc       = 0;
                        goto got0;
                    escape0:
                        cache >>= 1;
                        esc = 1;
                        goto got0;
                    fast0:
                        v = cache >> 1;
                        cache >>= bitPlane + 1;
                        available -= bitPlane;
                        esc = 0;
                    }
                got0:
                    if (esc) {
                        *--head = (c << 2) + 3;
                    } else {
                        x = base | (v & mask);
                        if (v & sign) {
                            x = -x;
                        }
                        *(u16 *) ((u8 *) cu.h + (c << 1)) = x;
                    }
                    if (available == 0) {
                        cache = *p++;
                        if (cache & 1) {
                            cache >>= 1;
                            available = 31;
                            esc       = 1;
                        } else {
                            v = cache >> 1;
                            cache >>= bitPlane + 1;
                            available = 31 - bitPlane;
                            esc       = 0;
                        }
                    } else {
                        available--;
                        if (cache & 1) {
                            goto escape1;
                        }
                        if (available >= bitPlane) {
                            goto fast1;
                        }
                        w         = *p++;
                        v         = (cache >> 1) | (w << available);
                        cache     = w >> (bitPlane - available);
                        available = available + 32 - bitPlane;
                        esc       = 0;
                        goto got1;
                    escape1:
                        cache >>= 1;
                        esc = 1;
                        goto got1;
                    fast1:
                        v = cache >> 1;
                        cache >>= bitPlane + 1;
                        available -= bitPlane;
                        esc = 0;
                    }
                got1:
                    if (esc) {
                        *--head = ((c + 1) << 2) + 3;
                    } else {
                        x = base | (v & mask);
                        if (v & sign) {
                            x = -x;
                        }
                        *(u16 *) ((u8 *) cu.h + ((c + 1) << 1)) = x;
                    }
                    if (available == 0) {
                        cache = *p++;
                        if (cache & 1) {
                            cache >>= 1;
                            available = 31;
                            esc       = 1;
                        } else {
                            v = cache >> 1;
                            cache >>= bitPlane + 1;
                            available = 31 - bitPlane;
                            esc       = 0;
                        }
                    } else {
                        available--;
                        if (cache & 1) {
                            goto escape2;
                        }
                        if (available >= bitPlane) {
                            goto fast2;
                        }
                        w         = *p++;
                        v         = (cache >> 1) | (w << available);
                        cache     = w >> (bitPlane - available);
                        available = available + 32 - bitPlane;
                        esc       = 0;
                        goto got2;
                    escape2:
                        cache >>= 1;
                        esc = 1;
                        goto got2;
                    fast2:
                        v = cache >> 1;
                        cache >>= bitPlane + 1;
                        available -= bitPlane;
                        esc = 0;
                    }
                got2:
                    if (esc) {
                        *--head = ((c + 2) << 2) + 3;
                    } else {
                        x = base | (v & mask);
                        if (v & sign) {
                            x = -x;
                        }
                        *(u16 *) ((u8 *) cu.h + ((c + 2) << 1)) = x;
                    }
                    if (available == 0) {
                        cache = *p++;
                        if (cache & 1) {
                            cache >>= 1;
                            available = 31;
                            esc       = 1;
                        } else {
                            v = cache >> 1;
                            cache >>= bitPlane + 1;
                            available = 31 - bitPlane;
                            esc       = 0;
                        }
                    } else {
                        available--;
                        if (cache & 1) {
                            goto escape3;
                        }
                        if (available >= bitPlane) {
                            goto fast3;
                        }
                        w         = *p++;
                        v         = (cache >> 1) | (w << available);
                        cache     = w >> (bitPlane - available);
                        available = available + 32 - bitPlane;
                        esc       = 0;
                        goto got3;
                    escape3:
                        cache >>= 1;
                        esc = 1;
                        goto got3;
                    fast3:
                        v = cache >> 1;
                        cache >>= bitPlane + 1;
                        available -= bitPlane;
                        esc = 0;
                    }
                got3:
                    if (esc) {
                        *--head = ((c + 3) << 2) + 3;
                    } else {
                        x = base | (v & mask);
                        if (v & sign) {
                            x = -x;
                        }
                        *(u16 *) ((u8 *) cu.h + ((c + 3) << 1)) = x;
                    }
                    continue;
                case 3:
                    if (available >= bitPlane) {
                        v = cache & (0xFFFFFFFF >> (32 - bitPlane));
                        available -= bitPlane;
                        cache >>= bitPlane;
                    } else {
                        w     = *p;
                        v     = (cache | (w << available)) & (0xFFFFFFFF >> (32 - bitPlane));
                        cache = w >> (bitPlane - available);
                        p++;
                        available = available + 32 - bitPlane;
                    }
                    x = base | (v & mask);
                    if (v & sign) {
                        x = -x;
                    }
                    cu.h[c >> 2] = x;
                    *q           = 0;
                    break;
            }
        next1:
            q++;
        }
        base >>= 1;
    }
    if (planeCount != 0) {
        for (r = head; r < tail;) {
            d = *r;
            if (d == 0) {
                goto next2;
            }
            if (available == 0) {
                w         = *p++;
                available = 31;
                cache     = w >> 1;
            } else {
                w = cache;
                cache >>= 1;
                available--;
            }
            if ((w & 1) == 0) {
                goto next2;
            }
            switch (d & 3) {
                case 0:
                    d >>= 2;
                    *r = ((d + 4) << 2) + 1;
                    goto children2;
                case 1:
                    *r = (d & ~3) + 2;
                    d >>= 2;
                    *tail++ = ((d + 4) << 2) + 2;
                    *tail++ = ((d + 8) << 2) + 2;
                    *tail++ = ((d + 12) << 2) + 2;
                    continue;
                case 2:
                    d >>= 2;
                    *r++ = 0;
                children2:
                    if (available == 0) {
                        w         = *p++;
                        available = 31;
                        cache     = w >> 1;
                    } else {
                        w = cache;
                        cache >>= 1;
                        available--;
                    }
                    if (w & 1) {
                        *--head = (d << 2) + 3;
                    } else {
                        if (available == 0) {
                            w         = *p++;
                            available = 31;
                            cache     = w >> 1;
                        } else {
                            w = cache;
                            cache >>= 1;
                            available--;
                        }
                        *(u16 *) ((u8 *) cu.h + (d << 1)) = -(s32) (w & 1) | 1;
                    }
                    if (available == 0) {
                        w         = *p++;
                        available = 31;
                        cache     = w >> 1;
                    } else {
                        w = cache;
                        cache >>= 1;
                        available--;
                    }
                    if (w & 1) {
                        *--head = ((d + 1) << 2) + 3;
                    } else {
                        if (available == 0) {
                            w         = *p++;
                            available = 31;
                            cache     = w >> 1;
                        } else {
                            w = cache;
                            cache >>= 1;
                            available--;
                        }
                        *(u16 *) ((u8 *) cu.h + ((d + 1) << 1)) = -(s32) (w & 1) | 1;
                    }
                    if (available == 0) {
                        w         = *p++;
                        available = 31;
                        cache     = w >> 1;
                    } else {
                        w = cache;
                        cache >>= 1;
                        available--;
                    }
                    if (w & 1) {
                        *--head = ((d + 2) << 2) + 3;
                    } else {
                        if (available == 0) {
                            w         = *p++;
                            available = 31;
                            cache     = w >> 1;
                        } else {
                            w = cache;
                            cache >>= 1;
                            available--;
                        }
                        *(u16 *) ((u8 *) cu.h + ((d + 2) << 1)) = -(s32) (w & 1) | 1;
                    }
                    if (available == 0) {
                        w         = *p++;
                        available = 31;
                        cache     = w >> 1;
                    } else {
                        w = cache;
                        cache >>= 1;
                        available--;
                    }
                    if (w & 1) {
                        *--head = ((d + 3) << 2) + 3;
                    } else {
                        if (available == 0) {
                            w         = *p++;
                            available = 31;
                            cache     = w >> 1;
                        } else {
                            w = cache;
                            cache >>= 1;
                            available--;
                        }
                        *(u16 *) ((u8 *) cu.h + ((d + 3) << 1)) = -(s32) (w & 1) | 1;
                    }
                    continue;
                case 3:
                    if (available == 0) {
                        w         = *p++;
                        available = 31;
                        cache     = w >> 1;
                    } else {
                        w = cache;
                        cache >>= 1;
                        available--;
                    }
                    cu.h[d >> 2] = -(s32) (w & 1) | 1;
                    *r           = 0;
                    break;
            }
        next2:
            r++;
        }
    }
    bs->p             = p;
    bs->buf           = cache;
    bs->bits          = available;
    dst[1]            = cu.h[1];
    ((u32 *) dst)[1]  = cu.w[2];
    ((u32 *) dst)[2]  = cu.w[4];
    ((u32 *) dst)[3]  = cu.w[6];
    ((u32 *) dst)[4]  = cu.w[1];
    ((u32 *) dst)[5]  = cu.w[3];
    ((u32 *) dst)[6]  = cu.w[5];
    ((u32 *) dst)[7]  = cu.w[7];
    ((u32 *) dst)[8]  = cu.w[12];
    ((u32 *) dst)[9]  = cu.w[22];
    ((u32 *) dst)[10] = cu.w[8];
    ((u32 *) dst)[11] = cu.w[10];
    ((u32 *) dst)[12] = cu.w[13];
    ((u32 *) dst)[13] = cu.w[23];
    ((u32 *) dst)[14] = cu.w[9];
    ((u32 *) dst)[15] = cu.w[11];
    ((u32 *) dst)[16] = cu.w[14];
    ((u32 *) dst)[17] = cu.w[16];
    ((u32 *) dst)[18] = cu.w[24];
    ((u32 *) dst)[19] = cu.w[26];
    ((u32 *) dst)[20] = cu.w[15];
    ((u32 *) dst)[21] = cu.w[17];
    ((u32 *) dst)[22] = cu.w[25];
    ((u32 *) dst)[23] = cu.w[27];
    ((u32 *) dst)[24] = cu.w[18];
    ((u32 *) dst)[25] = cu.w[20];
    ((u32 *) dst)[26] = cu.w[28];
    ((u32 *) dst)[27] = cu.w[30];
    ((u32 *) dst)[28] = cu.w[19];
    ((u32 *) dst)[29] = cu.w[21];
    ((u32 *) dst)[30] = cu.w[29];
    ((u32 *) dst)[31] = cu.w[31];
}
