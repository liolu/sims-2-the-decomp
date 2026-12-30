/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} Fx32;
typedef struct {
    s32 x, y, z;
} Vec3;
typedef struct {
    u16 h;
    u16 pad;
    Vec3 v;
} Elem;
typedef struct {
    u8 n;
    u8 pad;
    u16 a;
    u16 b;
    u16 pad2;
    Elem e[3];
} Key;
typedef struct {
    u8 n;
    u8 pad[3];
    Key *keys;
} Track;

void Palette_CopyColor(u16 *, u16 *);
void RoomLight_CopyLight(Elem *, Elem *);
void Vec3_Normalize(Vec3 *);
u16 Palette_LerpColor(u16, u16, Fx32);

static inline s32 fxmul(s64 a, s64 b) {
    return (s32) ((a * b + 0x800) >> 12);
}

/* Computes lighting result at time dayTime (0 to 1 over the day) between the two neighbouring keys of track track:
 * colors and three normalised directions. */
void RoomLight_Interpolate(void *self, Track *track, Key *result, Fx32 dayTime) {
    u8 c0[4];
    u8 c1[4];
    u8 c2[12];
    u8 c3[12];
    u8 c4[12];
    u8 c5[12];
    u8 tq[12];
    u8 c6[36];
    u32 keyIndex;
    Key *prevKey;
    Key *nextKey;
    Key *onlyKey;
    s32 keyCount;
    s32 x0;
    u32 nextIndex;
    s32 nn;
    s32 blend;
    s32 i;
    s32 tv;
    s32 y0;
    s32 z0;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 rx;
    s32 ry;
    s32 rz;
    s32 mx;
    s32 my;
    s32 mz;
    s32 n2;

    keyCount = track->n;
    if (keyCount == 0) {
        return;
    }
    if (keyCount == 1) {
        onlyKey   = track->keys;
        result->n = onlyKey->n;
        Palette_CopyColor(&result->a, &onlyKey->a);
        Palette_CopyColor(&result->b, &onlyKey->b);
        RoomLight_CopyLight(&result->e[0], &onlyKey->e[0]);
        RoomLight_CopyLight(&result->e[1], &onlyKey->e[1]);
        RoomLight_CopyLight(&result->e[2], &onlyKey->e[2]);
        for (i = 0; i < result->n; i++) {
            Vec3_Normalize(&result->e[i].v);
        }
        return;
    }
    tv       = dayTime.v;
    nn       = keyCount << 12;
    keyIndex = (s32) (((s64) tv * nn + 0x800) >> 12) >> 12;
    if (keyIndex >= keyCount) {
        keyIndex -= keyCount;
    }
    *(s32 *) (c1 + 0x0) = nn;
    *(s32 *) (c3 + 0x0) = nn;
    nextIndex           = keyIndex + 1;
    if (nextIndex >= keyCount) {
        nextIndex -= keyCount;
    }
    prevKey             = &track->keys[keyIndex];
    nextKey             = &track->keys[nextIndex];
    blend               = fxmul(tv, nn) - (keyIndex << 12);
    *(s32 *) (c2 + 0x4) = nn;
    *(s32 *) (c3 + 0x8) = nn;
    *(s32 *) (c2 + 0x0) = blend;
    *(s32 *) (c3 + 0x4) = blend;
    dayTime.v           = blend;
    *(s32 *) (c2 + 0x8) = keyIndex << 12;
    *(s32 *) (c4 + 0x0) = keyIndex << 12;
    result->n           = prevKey->n;
    result->a           = Palette_LerpColor(prevKey->a, nextKey->a, dayTime);
    result->b           = Palette_LerpColor(prevKey->b, nextKey->b, dayTime);
    i                   = 0;
    n2                  = result->n;
    if (i < n2) {
        tv                  = dayTime.v;
        *(s32 *) (tq + 0x8) = tv;
        *(s32 *) (tq + 0x4) = tv;
        *(s32 *) (tq + 0x0) = tv;
        if (i < n2) {
            do {
                *(u16 *) (c0 + 0x0)  = Palette_LerpColor(prevKey->e[i].h, nextKey->e[i].h, dayTime);
                result->e[i].h       = *(u16 *) (c0 + 0x0);
                z0                   = prevKey->e[i].v.z;
                *(s32 *) (c6 + 0xc)  = z0;
                *(s32 *) (c5 + 0x8)  = z0;
                dz                   = nextKey->e[i].v.z - z0;
                y0                   = prevKey->e[i].v.y;
                *(s32 *) (c6 + 0x10) = y0;
                *(s32 *) (c5 + 0x4)  = y0;
                dy                   = nextKey->e[i].v.y - y0;
                x0                   = prevKey->e[i].v.x;
                *(s32 *) (c6 + 0x14) = x0;
                *(s32 *) (c5 + 0x0)  = x0;
                dx                   = nextKey->e[i].v.x - x0;
                *(s32 *) (c6 + 0x0)  = z0;
                mz                   = fxmul(dz, tv);
                rz                   = mz + *(s32 *) (c6 + 0x0);
                *(s32 *) (c6 + 0x20) = rz;
                *(s32 *) (c6 + 0x4)  = y0;
                my                   = fxmul(dy, tv);
                ry                   = my + *(s32 *) (c6 + 0x4);
                *(s32 *) (c6 + 0x1c) = ry;
                *(s32 *) (c6 + 0x8)  = x0;
                mx                   = fxmul(dx, tv);
                rx                   = mx + *(s32 *) (c6 + 0x8);
                *(s32 *) (c6 + 0x18) = rx;
                result->e[i].v.x     = rx;
                *(s32 *) (c4 + 0x4)  = *(s32 *) (c6 + 0x1c);
                result->e[i].v.y     = *(s32 *) (c6 + 0x1c);
                *(s32 *) (c4 + 0x8)  = *(s32 *) (c6 + 0x20);
                result->e[i].v.z     = *(s32 *) (c6 + 0x20);
                Vec3_Normalize(&result->e[i].v);
            } while (++i < result->n);
        }
    }
}
