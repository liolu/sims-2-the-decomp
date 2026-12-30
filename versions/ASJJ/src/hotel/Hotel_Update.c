/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[0x67];
    u8 b5f;
    u8 pad60[0x22c8 - 0x60];
    s32 mode;
    u8 pad22cc[0x44d4 - 0x22cc];
    s32 t44d4;
    u8 pad44d8[0x480c - 0x44d8];
    s32 now;
} G;

typedef struct {
    u8 id;
    u8 val;
} Pair;

typedef struct {
    u8 pad0[0x218];
    u32 bits[2];
    volatile s32 t[33];
    u8 pad2a4[0x2c8 - 0x2a4];
    s32 c2c8;
    s32 t2cc;
    s32 c2d0;
    s32 t2d4;
    s32 pad2d8;
    s32 t2dc;
    u8 pad2e0[0x336 - 0x2e0];
    Pair pairs[1];
} Obj;

extern G *gState;

s32 State_GetFlag(G *g, s32 id);
s32 Random_Chance(s32 n);
void Npc_SetMood(void *p, s32 a, s32 b);
void State_SetFlag(G *g, s32 a, s32 b);

static inline s32 Lookup(Obj *o, s32 id) {
    s32 j;
    for (j = 0; j < 1; j++) {
        if (id == o->pairs[j].id) {
            return o->pairs[j].val;
        }
    }
    return 0x58;
}

static inline void SetBit(u32 *bits, s32 n) {
    u32 mask     = 1 << (n & 31);
    bits[n >> 5] = (bits[n >> 5] & ~mask) | mask;
}

/* Updates the hotel with the time: fuel, offerings, end of constructions (date +0x220 per room, sets the
 * associated flag) and the mood of character 5 (Bigfoot). */
void Hotel_Update(Obj *hotel) {
    s32 i;
    s32 flagId;

    if (hotel->c2c8 != 0 && gState->now > hotel->t2cc) {
        hotel->c2c8 = hotel->c2c8 - 1;
        if (hotel->c2c8 != 0) {
            hotel->t2cc = gState->now + (gState->b5f * 0x1c20 + 0x3f480);
        }
    }
    if (State_GetFlag(gState, 0x26) != 0 && hotel->c2d0 >= 5 && gState->now > hotel->t2d4) {
        hotel->c2d0 = hotel->c2d0 - 5;
        if (hotel->c2d0 >= 5) {
            hotel->t2d4 = gState->now + 0x93a80;
        }
    }
    if (gState->mode == 3 && hotel->t2dc + 0x15180 < gState->now) {
        if (Random_Chance(0x32) != 0) {
            Npc_SetMood((u8 *) ((u32) gState + 0x21e4) + 0xdc, 3, 1);
        }
        hotel->t2dc = gState->now - 0x15108;
    }
    for (i = 0; i < 0x21; i++) {
        if (hotel->t[i] != (s32) 0x80000000 && gState->now >= hotel->t[i]) {
            SetBit(hotel->bits, i);
            flagId = Lookup(hotel, i);
            if (flagId != 0x58) {
                State_SetFlag(gState, flagId, 1);
                if (i == hotel->pairs[0].id) {
                    hotel->pairs[0].id  = 0x21;
                    hotel->pairs[0].val = 0x58;
                }
            }
            if (i == 0x1c) {
                gState->t44d4 = gState->now;
            }
            hotel->t[i] = 0x80000000;
        }
    }
}
