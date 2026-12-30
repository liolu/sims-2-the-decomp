/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s8 x;
    s8 y;
    s8 dx;
    s8 dy;
    u8 on;
} Shot;

typedef struct {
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
} Game;

typedef struct {
    u16 f0;
    u16 held;
    u16 f4;
    u16 pressed;
} Pad;

extern Game *gArcadeMaze;
extern u8 gArcadeMazeMaps[][4][4][8][8];
extern Pad *gPad;
void ArcadeMaze_SpawnRoomEnemies(void);
s32 Sound_PlayAt(s32, u8 *);

/* Moves the player: picks up the key (tile 3), opens the door (tile 4), walks with the pad, changes room at the edges,
   stops at the walls (tile 1), fires a shot with B and moves the four shots. */

/* D-pad moves the player by 4 pixels and changes room at the edges; B fires. The key is worth 150 points, the exit
 * 300 and leads to the next level (4 levels). */
void ArcadeMaze_UpdatePlayer(void) {
    s8 moveX      = 0;
    s8 moveY      = 0;
    s8 oldX       = gArcadeMaze->x;
    s8 oldY       = gArcadeMaze->y;
    u8 rightCell  = (oldX + 16) / 16;
    u8 bottomCell = (oldY + 16) / 16;
    u8 leftCell   = oldX / 16;
    u8 topCell    = oldY / 16;
    u8 i;
    u8 j;
    u8 k;

    if (gArcadeMaze->key == 0) {
        if (gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][topCell][leftCell] == 3 ||
            gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][topCell][rightCell] == 3 ||
            gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][bottomCell][leftCell] == 3 ||
            gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][bottomCell][rightCell] == 3) {
            gArcadeMaze->score += 150;
            if (gArcadeMaze->score > gArcadeMaze->best) {
                gArcadeMaze->best = gArcadeMaze->score;
            }
            gArcadeMaze->key = 1;
        }
    }
    if (gArcadeMaze->key != 0) {
        if (gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][topCell][leftCell] == 4 ||
            gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][topCell][rightCell] == 4 ||
            gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][bottomCell][leftCell] == 4 ||
            gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][bottomCell][rightCell] == 4) {
            gArcadeMaze->score += 300;
            if (gArcadeMaze->score > gArcadeMaze->best) {
                gArcadeMaze->best = gArcadeMaze->score;
            }
            gArcadeMaze->level++;
            if (gArcadeMaze->level >= 4) {
                gArcadeMaze->level = 0;
            }
            gArcadeMaze->rx    = 0;
            gArcadeMaze->ry    = 0;
            gArcadeMaze->x     = 0x10;
            gArcadeMaze->y     = 0x10;
            gArcadeMaze->dx    = 1;
            gArcadeMaze->dy    = 0;
            gArcadeMaze->lives = 10;
            gArcadeMaze->frame = 0;
            gArcadeMaze->key   = 0;
            for (i = 0; i < 4; i++) {
                gArcadeMaze->shots[i].on = 0;
            }
            ArcadeMaze_SpawnRoomEnemies();
            return;
        }
    }
    if (gPad->held & 0x10) {
        gArcadeMaze->x += 4;
        moveX = 1;
    } else if (gPad->held & 0x20) {
        gArcadeMaze->x -= 4;
        moveX = -1;
    }
    if (gPad->held & 0x80) {
        gArcadeMaze->y += 4;
        moveY = 1;
    } else if (gPad->held & 0x40) {
        gArcadeMaze->y -= 4;
        moveY = -1;
    }
    if (gArcadeMaze->x + 15 >= 0x80) {
        gArcadeMaze->y = oldY;
        gArcadeMaze->rx++;
        gArcadeMaze->x = 0;
        ArcadeMaze_SpawnRoomEnemies();
        for (i = 0; i < 4; i++) {
            gArcadeMaze->shots[i].on = 0;
        }
        return;
    }
    if (gArcadeMaze->x < 0) {
        gArcadeMaze->y = oldY;
        gArcadeMaze->rx--;
        gArcadeMaze->x = 0x70;
        ArcadeMaze_SpawnRoomEnemies();
        for (i = 0; i < 4; i++) {
            gArcadeMaze->shots[i].on = 0;
        }
        return;
    }
    if (gArcadeMaze->y + 15 >= 0x80) {
        gArcadeMaze->x = oldX;
        gArcadeMaze->ry++;
        gArcadeMaze->y = 0;
        ArcadeMaze_SpawnRoomEnemies();
        for (i = 0; i < 4; i++) {
            gArcadeMaze->shots[i].on = 0;
        }
        return;
    }
    if (gArcadeMaze->y < 0) {
        gArcadeMaze->x = oldX;
        gArcadeMaze->ry--;
        gArcadeMaze->y = 0x70;
        ArcadeMaze_SpawnRoomEnemies();
        for (i = 0; i < 4; i++) {
            gArcadeMaze->shots[i].on = 0;
        }
        return;
    }
    if (moveX == 1 && (gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][gArcadeMaze->y / 16]
                                      [(gArcadeMaze->x + 15) / 16] == 1 ||
                       gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][(gArcadeMaze->y + 15) / 16]
                                      [(gArcadeMaze->x + 15) / 16] == 1)) {
        gArcadeMaze->x = oldX;
    } else if (moveX == -1 && (gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][gArcadeMaze->y / 16]
                                              [gArcadeMaze->x / 16] == 1 ||
                               gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx]
                                              [(gArcadeMaze->y + 15) / 16][gArcadeMaze->x / 16] == 1)) {
        gArcadeMaze->x = oldX;
    }
    if (moveY == -1 &&
        (gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][gArcadeMaze->y / 16]
                        [(gArcadeMaze->x + 15) / 16] == 1 ||
         gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][gArcadeMaze->y / 16][gArcadeMaze->x / 16] ==
             1)) {
        gArcadeMaze->y = oldY;
    } else if (moveY == 1 && (gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][(gArcadeMaze->y + 15) / 16]
                                             [(gArcadeMaze->x + 15) / 16] == 1 ||
                              gArcadeMazeMaps[gArcadeMaze->level][gArcadeMaze->ry][gArcadeMaze->rx][(gArcadeMaze->y + 15) / 16]
                                             [gArcadeMaze->x / 16] == 1)) {
        gArcadeMaze->y = oldY;
    }
    if (moveX != 0 || moveY != 0) {
        gArcadeMaze->dx = moveX;
        gArcadeMaze->dy = moveY;
    }
    if (gPad->pressed & 2) {
        for (j = 0; j < 4; j++) {
            if (gArcadeMaze->shots[j].on == 0) {
                Sound_PlayAt(0x27, gArcadeMaze->screen + 0x78);
                gArcadeMaze->shots[j].on = 1;
                gArcadeMaze->shots[j].x  = gArcadeMaze->x;
                gArcadeMaze->shots[j].y  = gArcadeMaze->y;
                gArcadeMaze->shots[j].dx = gArcadeMaze->dx << 3;
                gArcadeMaze->shots[j].dy = gArcadeMaze->dy << 3;
                break;
            }
        }
    }
    for (k = 0; k < 4; k++) {
        if (gArcadeMaze->shots[k].on != 0) {
            gArcadeMaze->shots[k].on = 1;
            gArcadeMaze->shots[k].x += gArcadeMaze->shots[k].dx;
            gArcadeMaze->shots[k].y += gArcadeMaze->shots[k].dy;
            if (gArcadeMaze->shots[k].x < 0 || gArcadeMaze->shots[k].x > 0x80) {
                gArcadeMaze->shots[k].on = 0;
            }
            if (gArcadeMaze->shots[k].y < 0 || gArcadeMaze->shots[k].y > 0x80) {
                gArcadeMaze->shots[k].on = 0;
            }
        }
    }
}
