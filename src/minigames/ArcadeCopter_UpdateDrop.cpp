/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    s32 Int() const {
        return v >> 12;
    }
};

struct MapInfo {
    u16 *tiles;
    u8 w;
    u8 h;
};

/* Created by ArcadeCopter_Enter; ArcadeCopter_UpdateHelicopter moves the cursor, ArcadeCopter_IsInCloud tests the shot against
 * a tile map */
struct AimScreen {
    u8 *owner;
    s32 state;
    s32 unk_08;
    Fx32 x;
    Fx32 y;
    Fx32 speedX;
    Fx32 speedY;
    Fx32 shotX;
    Fx32 shotY;
    Fx32 targetX;
    s32 map;
    Fx32 mapX;
    Fx32 mapY;
    s32 frame;
    s32 frameEnd;
    s32 level;
    s32 unk_40;
    s32 unk_44;
    s32 score;
    s32 best;
    s32 shots;
    u8 hits[5];
};

extern "C" {
extern AimScreen *gArcadeCopter;
extern Fx32 data_0213f940[];
extern Fx32 data_0213f92c[];
extern MapInfo data_021260c0;
extern MapInfo data_02126138[];
extern s32 data_0212616c[];
s32 Random_Chance(s32 n);
s32 Random_GetRange(s32 lo, s32 hi);
s32 Sound_PlayAt(s32 sound, void *pos);
s32 ArcadeCopter_IsInCloud(void);
}

static inline s32 LevelIndex() {
    return gArcadeCopter->level - 1;
}

static inline void Reset() {
    gArcadeCopter->targetX = Fx32(0x34000);
    gArcadeCopter->x       = Fx32(0x34000);
    gArcadeCopter->y       = Fx32(0x10000);
    gArcadeCopter->score   = 0;
    gArcadeCopter->level   = 1;
    gArcadeCopter->state   = 0;
    gArcadeCopter->unk_08  = 0;
    gArcadeCopter->speedX  = Fx32(0);
    gArcadeCopter->speedY  = Fx32(0);
    gArcadeCopter->shots   = 0;
    gArcadeCopter->map     = -1;
}

/* Per-frame update: slide the target and the background map, end the round when the animation is over, and
   move the shot until it hits the target (state 2), misses beside it (4, 5) or falls short of it (3) */

/* Copter machine: moves the cart and cloud and drops the character; landing in the hay scores level x height,
 * missing fails; 5 successes advance a level (10 at most). */
extern "C" void ArcadeCopter_UpdateDrop(void) {
    if (gArcadeCopter->state != 4 && gArcadeCopter->state != 5) {
        gArcadeCopter->targetX += data_0213f940[LevelIndex()];
        if (gArcadeCopter->targetX.Int() >= 0x80) {
            gArcadeCopter->targetX = Fx32((-data_021260c0.w * 8) << 12);
        }
    }

    if (gArcadeCopter->map < 0) {
        if (Random_Chance(10)) {
            gArcadeCopter->map  = Random_GetRange(0, 2);
            gArcadeCopter->mapX = Fx32(0x80000);
            gArcadeCopter->mapY = Fx32(Random_GetRange(0x10, 0x50) << 12);
        }
    } else {
        gArcadeCopter->mapX -= Fx32(0x400);
        if (data_02126138[gArcadeCopter->map].w * 8 + gArcadeCopter->mapX.Int() < 0) {
            gArcadeCopter->map = -1;
        }
    }

    if (gArcadeCopter->frame == gArcadeCopter->frameEnd) {
        if (gArcadeCopter->state == 4 || gArcadeCopter->state == 5) {
            Reset();
        } else if (gArcadeCopter->state == 2 || gArcadeCopter->state == 3) {
            if (gArcadeCopter->shots < 5) {
                Sound_PlayAt(0x23, gArcadeCopter->owner + 0x78);
                gArcadeCopter->state = 0;
            } else {
                bool all = true;
                for (s32 i = 0; i < 5; i++) {
                    if (!gArcadeCopter->hits[i]) {
                        all = false;
                        break;
                    }
                }
                if (all) {
                    gArcadeCopter->level++;
                    if (gArcadeCopter->level > 10) {
                        gArcadeCopter->level = 10;
                    }
                    gArcadeCopter->shots = 0;
                    gArcadeCopter->state = 0;
                    Sound_PlayAt(0x23, gArcadeCopter->owner + 0x78);
                } else {
                    Reset();
                }
            }
        }
    }

    if (gArcadeCopter->state == 0) {
        gArcadeCopter->shotX = gArcadeCopter->x + Fx32(0x12000);
        gArcadeCopter->shotY = gArcadeCopter->y + Fx32(0xb000);
    }
    if (gArcadeCopter->state != 1) {
        return;
    }

    s32 hit    = 0;
    Fx32 speed = data_0213f92c[data_0212616c[LevelIndex()]];
    if (ArcadeCopter_IsInCloud()) {
        s32 slowLevel = data_0212616c[LevelIndex()] - 1;
        if (slowLevel < 0) {
            slowLevel = 0;
        }
        speed = data_0213f92c[slowLevel];
    }
    if (gArcadeCopter->shotX >= gArcadeCopter->targetX + Fx32(-0x4000) &&
        gArcadeCopter->shotX < gArcadeCopter->targetX + Fx32(0xc000)) {
        hit = 1;
    } else if (gArcadeCopter->shotX >= gArcadeCopter->targetX + Fx32(0xc000) &&
               gArcadeCopter->shotX < gArcadeCopter->targetX + Fx32(0x12000)) {
        hit = 2;
    } else if (gArcadeCopter->shotX >= gArcadeCopter->targetX + Fx32(0x12000) &&
               gArcadeCopter->shotX < gArcadeCopter->targetX + Fx32(0x20000)) {
        hit = 3;
    }
    gArcadeCopter->shotY += speed;
    if (gArcadeCopter->shotY > Fx32(0x78000)) {
        gArcadeCopter->shotY = Fx32(0x78000);
    }

    if (hit != 0 && gArcadeCopter->shotY >= Fx32(0x6e000)) {
        switch (hit) {
            case 1:
                Sound_PlayAt(0x21, gArcadeCopter->owner + 0x78);
                gArcadeCopter->state = 2;
                gArcadeCopter->score += gArcadeCopter->level * gArcadeCopter->unk_44;
                gArcadeCopter->hits[gArcadeCopter->shots++] = 1;
                gArcadeCopter->frame                        = 0;
                gArcadeCopter->frameEnd                     = 0x30;
                break;
            case 2:
                Sound_PlayAt(0x1f, gArcadeCopter->owner + 0x78);
                gArcadeCopter->state                        = 4;
                gArcadeCopter->hits[gArcadeCopter->shots++] = 0;
                gArcadeCopter->frame                        = 0;
                gArcadeCopter->frameEnd                     = 0x30;
                break;
            case 3:
                Sound_PlayAt(0x1f, gArcadeCopter->owner + 0x78);
                gArcadeCopter->state                        = 5;
                gArcadeCopter->hits[gArcadeCopter->shots++] = 0;
                gArcadeCopter->frame                        = 0;
                gArcadeCopter->frameEnd                     = 0x30;
                break;
        }
    } else if (gArcadeCopter->shotY == Fx32(0x78000)) {
        Sound_PlayAt(0x1f, gArcadeCopter->owner + 0x78);
        gArcadeCopter->state                        = 3;
        gArcadeCopter->hits[gArcadeCopter->shots++] = 0;
        gArcadeCopter->frame                        = 0;
        gArcadeCopter->frameEnd                     = 0x30;
    }
    if (gArcadeCopter->score > gArcadeCopter->best) {
        gArcadeCopter->best = gArcadeCopter->score;
    }
}
