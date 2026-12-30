/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 score;
    u8 flags;
    u8 rank;
    u8 pad[0x25];
} Pl;

typedef struct {
    u8 pad0[0x15a];
    Pl pl[3];
    u8 pad1d2[0x1ea - 0x1d2];
    u8 mode;
    u8 pad1eb[0x1f2 - 0x1eb];
    s16 val;
    u8 bits[3];
} Obj;

typedef struct {
    void *p;
    u16 h[3];
    u8 b;
    u8 mul;
} Ent;

u16 WH_GetCurrentAid(void);
extern u8 data_ov010_02152ee0;
extern u8 data_ov010_02152ee4;
extern Ent gMooGooHelpPages[];

/* Ranks the 3 players by their fruits (rank at +0x15C) and computes the winnings +0x1F2: rank prize, or tie prize,
 * plus score x level multiplier. */
void CMooGooMonkey_ComputeResults(Obj *self) {
    s32 bestRank;
    s32 bestScore;
    s32 i;
    s32 prizes[3];
    Ent *level;
    s32 score;
    s32 k;
    s32 rank;
    s32 aboveCount;
    s32 prizeIndex;
    u8 rankCounts[3];
    s32 j;
    s32 sum;
    s32 n;
    s32 beatsSomeone;

    prizeIndex = 0;
    bestScore  = 0;
    aboveCount = 0;
    bestRank   = 3;
    for (i = 0; i < 3; i++) {
        rankCounts[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        score        = self->pl[i].score;
        beatsSomeone = 0;
        rank         = 0;
        if (score < bestScore) {
            rank += aboveCount;
        }
        for (j = i + 1; j < 3; j++) {
            if (score < self->pl[j].score) {
                rank++;
            } else if (score > self->pl[j].score) {
                beatsSomeone = 1;
            }
        }
        if (beatsSomeone) {
            aboveCount++;
        }
        if (rank < bestRank) {
            bestScore = score;
            bestRank  = rank;
        }
        if (data_ov010_02152ee0 != 0 && !(self->pl[i].flags & 1)) {
            switch (rank) {
                case 0:
                    self->bits[0] |= 1 << i;
                    break;
                case 1:
                    self->bits[1] |= 1 << i;
                    break;
                case 2:
                    self->bits[2] |= 1 << i;
                    break;
            }
        }
        rankCounts[rank]++;
        self->pl[i].rank = rank;
    }
    level = &gMooGooHelpPages[data_ov010_02152ee4];
    for (k = 0; k < 3; k++) {
        n   = rankCounts[k];
        sum = 0;
        for (j = 0; j < n; j++) {
            if (self->mode & 8) {
                sum += level->b;
            } else {
                sum += level->h[prizeIndex++];
            }
        }
        prizes[k] = sum / n;
    }
    for (k = 0; k < 3; k++) {
        if ((data_ov010_02152ee0 != 0 && k == WH_GetCurrentAid()) || (data_ov010_02152ee0 == 0 && k == 0)) {
            if (!(self->mode & 1)) {
                self->val = prizes[self->pl[k].rank];
                self->val += self->pl[k].score * gMooGooHelpPages[data_ov010_02152ee4].mul;
            }
        }
    }
}
