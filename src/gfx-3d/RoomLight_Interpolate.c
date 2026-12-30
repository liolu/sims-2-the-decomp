/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02085954Fx {
    s32 v;
} Func02085954Fx;

typedef struct Func02085954Vec {
    s32 x;
    s32 y;
    s32 z;
} Func02085954Vec;

typedef struct Func02085954Elem {
    u16 h;
    u16 unk_02;
    Func02085954Vec v;
} Func02085954Elem;

typedef struct Func02085954Key {
    u8 n;
    u8 unk_01;
    u16 a;
    u16 b;
    u16 unk_06;
    Func02085954Elem e[3];
} Func02085954Key;

typedef struct Func02085954Track {
    u8 n;
    u8 unk_01[3];
    Func02085954Key *keys;
} Func02085954Track;

void Palette_CopyColor(u16 *, u16 *);
void RoomLight_CopyLight(Func02085954Elem *, Func02085954Elem *);
void Vec3_Normalize(Func02085954Vec *);
u16 Palette_LerpColor(u16, u16, Func02085954Fx);

static inline s32 fxmul(s64 a, s64 b) {
    return (s32) ((a * b + 0x800) >> 12);
}

/* c0..c6, tq: Fx32/Vec3 temporaries of the original inline operators (sp+0x24..0x8b). The binary keeps their dead
   stores; with typed locals (arrays, structs, a union) the compiler drops them, so they stay raw buffers. */

/* Computes lighting result at time dayTime (0 to 1 over the day) between the two neighbouring keys of track track:
 * colors and three normalised directions. */
void RoomLight_Interpolate(void *self, Func02085954Track *track, Func02085954Key *result, Func02085954Fx dayTime) {
    u8 c0[4];
    u8 c1[4];
    u8 c2[12];
    u8 c3[12];
    u8 c4[12];
    u8 c5[12];
    u8 tq[12];
    u8 c6[36];
    u32 keyIndex;
    Func02085954Key *prevKey;
    Func02085954Key *nextKey;
    Func02085954Key *onlyKey;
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
    ((s32 *) c1)[0] = nn;
    ((s32 *) c3)[0] = nn;
    nextIndex       = keyIndex + 1;
    if (nextIndex >= keyCount) {
        nextIndex -= keyCount;
    }
    prevKey         = &track->keys[keyIndex];
    nextKey         = &track->keys[nextIndex];
    blend           = fxmul(tv, nn) - (keyIndex << 12);
    ((s32 *) c2)[1] = nn;
    ((s32 *) c3)[2] = nn;
    ((s32 *) c2)[0] = blend;
    ((s32 *) c3)[1] = blend;
    dayTime.v       = blend;
    ((s32 *) c2)[2] = keyIndex << 12;
    ((s32 *) c4)[0] = keyIndex << 12;
    result->n       = prevKey->n;
    result->a       = Palette_LerpColor(prevKey->a, nextKey->a, dayTime);
    result->b       = Palette_LerpColor(prevKey->b, nextKey->b, dayTime);
    i               = 0;
    n2              = result->n;
    if (i < n2) {
        tv                          = dayTime.v;
        ((Func02085954Vec *) tq)->z = tv;
        ((Func02085954Vec *) tq)->y = tv;
        ((Func02085954Vec *) tq)->x = tv;
        if (i < n2) {
            do {
                *(u16 *) c0                 = Palette_LerpColor(prevKey->e[i].h, nextKey->e[i].h, dayTime);
                result->e[i].h              = *(u16 *) c0;
                z0                          = prevKey->e[i].v.z;
                ((s32 *) c6)[3]             = z0;
                ((Func02085954Vec *) c5)->z = z0;
                dz                          = nextKey->e[i].v.z - z0;
                y0                          = prevKey->e[i].v.y;
                ((s32 *) c6)[4]             = y0;
                ((Func02085954Vec *) c5)->y = y0;
                dy                          = nextKey->e[i].v.y - y0;
                x0                          = prevKey->e[i].v.x;
                ((s32 *) c6)[5]             = x0;
                ((Func02085954Vec *) c5)->x = x0;
                dx                          = nextKey->e[i].v.x - x0;
                ((s32 *) c6)[0]             = z0;
                mz                          = fxmul(dz, tv);
                rz                          = mz + ((s32 *) c6)[0];
                ((s32 *) c6)[8]             = rz;
                ((s32 *) c6)[1]             = y0;
                my                          = fxmul(dy, tv);
                ry                          = my + ((s32 *) c6)[1];
                ((s32 *) c6)[7]             = ry;
                ((s32 *) c6)[2]             = x0;
                mx                          = fxmul(dx, tv);
                rx                          = mx + ((s32 *) c6)[2];
                ((s32 *) c6)[6]             = rx;
                result->e[i].v.x            = rx;
                ((s32 *) c4)[1]             = ((s32 *) c6)[7];
                result->e[i].v.y            = ((s32 *) c6)[7];
                ((s32 *) c4)[2]             = ((s32 *) c6)[8];
                result->e[i].v.z            = ((s32 *) c6)[8];
                Vec3_Normalize(&result->e[i].v);
            } while (++i < result->n);
        }
    }
}
