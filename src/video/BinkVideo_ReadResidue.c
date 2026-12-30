/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct {
    u32 buf;
    u32 *p;
    u32 bits;
} BitStreamView;

/* Reads the corrections of an 8x8 block bit plane by bit plane, up to maxCount corrections; signed result in coef. */
void BinkVideo_ReadResidue(s8 *coef, BitStreamView *bs, s32 maxCount) {
    u8 list[64];
    u8 queue[132];
    s32 knownCount;
    s32 corrCount;
    u32 *p;
    u32 w;
    u8 planeCount;
    u32 cache;
    u32 available;
    s32 base;
    u32 bitPlane;
    u8 *head;
    u8 *tail;
    s32 j;
    u8 *q;
    u32 c;

    available = bs->bits;
    cache     = bs->buf;
    p         = bs->p;
    corrCount = 0;
    if (available < 3) {
        w          = *p;
        planeCount = (cache | (w << available)) & 7;
        cache      = w >> (3 - available);
        available  = available + 32 - 3;
        p++;
    } else {
        planeCount = cache & 7;
        cache >>= 3;
        available -= 3;
    }
    head       = &queue[68];
    head[0]    = 0x10;
    head[1]    = 0x60;
    head[2]    = 0xB0;
    head[3]    = 0x02;
    tail       = head + 4;
    base       = 1 << (s32) ((u8 *) 0 + planeCount);
    knownCount = 0;
    for (bitPlane = planeCount + 1; bitPlane != 0; bitPlane--) {
        for (j = 0; j < knownCount; j++) {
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
                coef[list[j]] += (coef[list[j]] < 0) ? -base : base;
                if (corrCount++ == maxCount) {
                    goto done;
                }
            }
        }
        for (q = head; q < tail;) {
            c = *q;
            if (c == 0) {
                goto next;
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
                goto next;
            }
            switch (c & 3) {
                case 0:
                    c >>= 2;
                    *q = ((c + 4) << 2) + 1;
                    goto children;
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
                children:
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
                        *--head = (c << 2) + 3;
                    } else {
                        list[knownCount++] = c;
                        if (available == 0) {
                            w         = *p++;
                            available = 31;
                            cache     = w >> 1;
                        } else {
                            w = cache;
                            cache >>= 1;
                            available--;
                        }
                        coef[c] = (w & 1) ? -base : base;
                        if (corrCount++ == maxCount) {
                            goto done;
                        }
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
                        *--head = ((c + 1) << 2) + 3;
                    } else {
                        list[knownCount++] = c + 1;
                        if (available == 0) {
                            w         = *p++;
                            available = 31;
                            cache     = w >> 1;
                        } else {
                            w = cache;
                            cache >>= 1;
                            available--;
                        }
                        coef[(s32) (c + 1)] = (w & 1) ? -base : base;
                        if (corrCount++ == maxCount) {
                            goto done;
                        }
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
                        *--head = ((c + 2) << 2) + 3;
                    } else {
                        list[knownCount++] = c + 2;
                        if (available == 0) {
                            w         = *p++;
                            available = 31;
                            cache     = w >> 1;
                        } else {
                            w = cache;
                            cache >>= 1;
                            available--;
                        }
                        coef[(s32) (c + 2)] = (w & 1) ? -base : base;
                        if (corrCount++ == maxCount) {
                            goto done;
                        }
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
                        *--head = ((c + 3) << 2) + 3;
                    } else {
                        list[knownCount++] = c + 3;
                        if (available == 0) {
                            w         = *p++;
                            available = 31;
                            cache     = w >> 1;
                        } else {
                            w = cache;
                            cache >>= 1;
                            available--;
                        }
                        coef[(s32) (c + 3)] = (w & 1) ? -base : base;
                        if (corrCount++ == maxCount) {
                            goto done;
                        }
                    }
                    continue;
                case 3:
                    list[knownCount++] = c >> 2;
                    if (available == 0) {
                        w         = *p++;
                        available = 31;
                        cache     = w >> 1;
                    } else {
                        w = cache;
                        cache >>= 1;
                        available--;
                    }
                    coef[c >> 2] = (w & 1) ? -base : base;
                    if (corrCount++ == maxCount) {
                        goto done;
                    }
                    *q = 0;
                    break;
            }
        next:
            q++;
        }
        base >>= 1;
    }
done:
    bs->p    = p;
    bs->buf  = cache;
    bs->bits = available;
}
