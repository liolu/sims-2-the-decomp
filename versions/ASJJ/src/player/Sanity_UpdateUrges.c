/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 timer;
    s32 count;
    s32 state;
} Ent;

typedef struct {
    u8 pad[0x10];
    Ent e[5];
    s32 cd;
    s32 sel;
} Obj;

extern s32 gState;
extern s32 data_0211f658[];
extern s32 data_0211f644[];
s32 State_GetFlag(s32, s32);
void State_SetFlag(s32, s32, s32);
s32 Random_Chance(u16);

/* Advances the 5 urges (+0x10, 12 bytes each: counter, delay, state) and, every 1800 frames, triggers one at
 * random according to its weight. */
void Sanity_UpdateUrges(Obj *sanity) {
    s32 hadUrge;
    s32 i;
    Ent *urge;
    s32 bestWeight;
    s32 bestIndex;
    s32 weight;
    s32 j;
    Ent *candidate;

    hadUrge = (sanity->sel != -1);
    if (State_GetFlag(gState, 0x35) != 0) {
        sanity->e[3].timer = data_0211f658[3];
        sanity->e[3].state = 3;
        sanity->sel        = 3;
        State_SetFlag(gState, 0x35, 0);
    }
    urge = sanity->e;
    for (i = 0; i < 5; i++, urge++) {
        if (urge->state < 3) {
            urge->timer++;
            if (urge->state == 0) {
                if (urge->count != 0) {
                    urge->count--;
                    if (urge->count == 0) {
                        urge->timer = data_0211f658[i];
                    }
                }
                if (urge->timer >= data_0211f658[i]) {
                    urge->state = 1;
                    urge->count = 0;
                }
            }
        }
    }
    if (sanity->cd-- != 0) {
        return;
    }
    sanity->cd = 1800;
    if (hadUrge) {
        return;
    }
    bestWeight = 0;
    candidate  = sanity->e;
    for (j = 0; j < 5; j++, candidate++) {
        if (candidate->state >= 1) {
            weight = ((candidate->timer - data_0211f658[j]) / 1800 + 1) * data_0211f644[j];
            if (weight > bestWeight) {
                bestWeight = weight;
                bestIndex  = j;
            }
        }
    }
    if (bestWeight == 0) {
        return;
    }
    if (bestWeight > 100) {
        bestWeight = 100;
    }
    if (Random_Chance(bestWeight) != 0) {
        sanity->e[bestIndex].state = 3;
        sanity->sel                = bestIndex;
    }
}
