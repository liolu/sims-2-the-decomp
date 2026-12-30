/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(const Fx32 &a, const Fx32 &b) {
        x.v = a.v;
        y.v = b.v;
    }
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x - b.x, y - b.y);
    }
    Fx32 LenSq() const {
        return x * x + y * y;
    }
};

struct Shot {
    s8 x;
    s8 y;
    s8 dx;
    s8 dy;
    u8 on;
};

struct Enemy {
    s8 frame;
    s8 x;
    s8 y;
    s8 hp;
    s8 wait;
    u8 on;
};

struct Game {
    u8 level;
    u8 pad1[3];
    u8 *screen;
    s8 frame;
    s8 rx;
    s8 ry;
    s8 x;
    s8 y;
    s8 dx;
    s8 dy;
    Shot shots[4];
    u8 pad23;
    u32 score;
    u32 best;
    s8 lives;
    u8 key;
    u8 pad2e[2];
    Enemy en[10];
};

extern "C" {
extern Game *gArcadeMaze;
extern u8 gArcadeMazeMaps[][4][4][8][8];
void ArcadeMaze_SpawnRoomEnemies(void);
s32 Sound_PlayAt(s32, u8 *);
void ArcadeMaze_UpdateEnemies(void);
}

/* Moves every enemy one pixel towards the player every other frame (walls are tile 1), then tests it against the
   player (closer than 16 pixels costs a life, the last one restarts the game) and against the four shots. */

/* Moves the 10 maze enemies toward the player, removes a life on contact and awards 10 points per enemy killed by
 * a shot. */
void ArcadeMaze_UpdateEnemies(void) {
    u8 i;
    u8 j;
    u8 k;

    for (i = 0; i < 10; i++) {
        if (gArcadeMaze->en[i].on != 0) {
            if (gArcadeMaze->en[i].wait == 0) {
                gArcadeMaze->en[i].wait = 1;
                s8 ox                   = gArcadeMaze->en[i].x;
                s8 oy                   = gArcadeMaze->en[i].y;
                if (gArcadeMaze->x < gArcadeMaze->en[i].x) {
                    gArcadeMaze->en[i].x--;
                    if (gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][gArcadeMaze->en[i].y / 16]
                                       [gArcadeMaze->en[i].x / 16] == 1 ||
                        gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][(gArcadeMaze->en[i].y + 16) / 16]
                                       [gArcadeMaze->en[i].x / 16] == 1) {
                        gArcadeMaze->en[i].x = ox;
                    }
                }
                if (gArcadeMaze->x > gArcadeMaze->en[i].x) {
                    gArcadeMaze->en[i].x++;
                    if (gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][gArcadeMaze->en[i].y / 16]
                                       [(gArcadeMaze->en[i].x + 16) / 16] == 1 ||
                        gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][(gArcadeMaze->en[i].y + 16) / 16]
                                       [(gArcadeMaze->en[i].x + 16) / 16] == 1) {
                        gArcadeMaze->en[i].x = ox;
                    }
                }
                if (gArcadeMaze->y < gArcadeMaze->en[i].y) {
                    gArcadeMaze->en[i].y--;
                    if (gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][gArcadeMaze->en[i].y / 16]
                                       [gArcadeMaze->en[i].x / 16] == 1 ||
                        gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][gArcadeMaze->en[i].y / 16]
                                       [(gArcadeMaze->en[i].x + 16) / 16] == 1) {
                        gArcadeMaze->en[i].y = oy;
                    }
                }
                if (gArcadeMaze->y > gArcadeMaze->en[i].y) {
                    gArcadeMaze->en[i].y++;
                    if (gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][(gArcadeMaze->en[i].y + 16) / 16]
                                       [gArcadeMaze->en[i].x / 16] == 1 ||
                        gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][(gArcadeMaze->en[i].y + 16) / 16]
                                       [(gArcadeMaze->en[i].x + 16) / 16] == 1) {
                        gArcadeMaze->en[i].y = oy;
                    }
                }
            } else {
                gArcadeMaze->en[i].wait--;
            }
            Vec2 pos(Fx32(gArcadeMaze->en[i].x << 12), Fx32(gArcadeMaze->en[i].y << 12));
            if ((Vec2(Fx32(gArcadeMaze->x << 12), Fx32(gArcadeMaze->y << 12)) - pos).LenSq() <= Fx32(0x100000)) {
                gArcadeMaze->en[i].on = 0;
                gArcadeMaze->lives--;
                if (gArcadeMaze->lives <= 0) {
                    gArcadeMaze->score = 0;
                    gArcadeMaze->level = 0;
                    gArcadeMaze->rx    = 0;
                    gArcadeMaze->ry    = 0;
                    gArcadeMaze->x     = 0x10;
                    gArcadeMaze->y     = 0x10;
                    gArcadeMaze->dx    = 1;
                    gArcadeMaze->dy    = 0;
                    gArcadeMaze->lives = 10;
                    gArcadeMaze->frame = 0;
                    gArcadeMaze->key   = 0;
                    for (k = 0; k < 4; k++) {
                        gArcadeMaze->shots[k].on = 0;
                    }
                    ArcadeMaze_SpawnRoomEnemies();
                    return;
                }
            } else {
                for (j = 0; j < 4; j++) {
                    if (gArcadeMaze->shots[j].on != 0 && gArcadeMaze->shots[j].x + 8 > gArcadeMaze->en[i].x &&
                        gArcadeMaze->shots[j].x + 8 < gArcadeMaze->en[i].x + 16 &&
                        gArcadeMaze->shots[j].y + 8 > gArcadeMaze->en[i].y &&
                        gArcadeMaze->shots[j].y + 8 < gArcadeMaze->en[i].y + 16) {
                        Sound_PlayAt(0x28, gArcadeMaze->screen + 0x78);
                        gArcadeMaze->en[i].hp--;
                        gArcadeMaze->shots[j].on = 0;
                        if (gArcadeMaze->en[i].hp <= 0) {
                            gArcadeMaze->en[i].on = 0;
                            gArcadeMaze->score += 10;
                            if (gArcadeMaze->score > gArcadeMaze->best) {
                                gArcadeMaze->best = gArcadeMaze->score;
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
}
