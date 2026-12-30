/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x;
    u8 y;
    u8 color;
    u8 alive;
} Brick;

typedef struct {
    Brick bricks[8][4];
    u32 score;
    u32 best;
    s16 padX;
    s8 padVel;
    u8 pad8b;
    s16 x;
    s16 y;
    s8 vx;
    s8 vy;
    u8 held;
    u8 pad93;
    u8 *owner;
    u8 demo;
} Game;

void Sound_PlayAt(s32 id, u8 *pos);
extern Game *gArcadeBustinOut;

/* Bustin' Out: moves the ball and bounces it off walls, paddle and the 32 bricks; a brick is worth 1 point, a lost
 * ball sticks back to the paddle. */
void ArcadeBustinOut_UpdateBall(void) {
    s32 bounced;
    u8 j;
    u8 i;

    if (gArcadeBustinOut->held != 0) {
        gArcadeBustinOut->x = gArcadeBustinOut->padX;
        return;
    }
    gArcadeBustinOut->x += gArcadeBustinOut->vx;
    gArcadeBustinOut->y += gArcadeBustinOut->vy;
    if (gArcadeBustinOut->x < 0) {
        gArcadeBustinOut->x = 0;
        gArcadeBustinOut->vx *= -1;
        Sound_PlayAt(0x1f, gArcadeBustinOut->owner + 0x78);
    }
    if (gArcadeBustinOut->x > 0x70) {
        gArcadeBustinOut->x = 0x70;
        gArcadeBustinOut->vx *= -1;
        Sound_PlayAt(0x1f, gArcadeBustinOut->owner + 0x78);
    }
    if (gArcadeBustinOut->y < 4) {
        gArcadeBustinOut->y = 4;
        gArcadeBustinOut->vy *= -1;
        Sound_PlayAt(0x1f, gArcadeBustinOut->owner + 0x78);
    }
    if (gArcadeBustinOut->y > 0x7c) {
        gArcadeBustinOut->y    = 0x70;
        gArcadeBustinOut->vy   = 0;
        gArcadeBustinOut->vx   = 0;
        gArcadeBustinOut->held = 1;
        Sound_PlayAt(0x20, gArcadeBustinOut->owner + 0x78);
    }
    if (gArcadeBustinOut->x + 8 >= gArcadeBustinOut->padX && gArcadeBustinOut->x + 8 <= gArcadeBustinOut->padX + 0x10 &&
        gArcadeBustinOut->y + 8 >= 0x78) {
        Sound_PlayAt(0x2a, gArcadeBustinOut->owner + 0x78);
        gArcadeBustinOut->vy *= -1;
        if (gArcadeBustinOut->vy > 0) {
            gArcadeBustinOut->vy *= -1;
        }
        gArcadeBustinOut->y = 0x70;
        gArcadeBustinOut->vx += gArcadeBustinOut->padVel / 2;
    }
    bounced = 0;
    for (j = 0; j < 8; j++) {
        for (i = 0; i < 4; i++) {
            if (gArcadeBustinOut->bricks[j][i].alive != 0 && gArcadeBustinOut->x + 0xc > gArcadeBustinOut->bricks[j][i].x &&
                gArcadeBustinOut->x + 4 < gArcadeBustinOut->bricks[j][i].x + 0x10 &&
                gArcadeBustinOut->y + 8 > gArcadeBustinOut->bricks[j][i].y &&
                gArcadeBustinOut->y < gArcadeBustinOut->bricks[j][i].y + 8) {
                Sound_PlayAt(0x28, gArcadeBustinOut->owner + 0x78);
                if (bounced == 0) {
                    gArcadeBustinOut->vy *= -1;
                    bounced = 1;
                }
                gArcadeBustinOut->bricks[j][i].alive = 0;
                if (gArcadeBustinOut->demo == 0) {
                    gArcadeBustinOut->score++;
                    if (gArcadeBustinOut->score >= gArcadeBustinOut->best) {
                        gArcadeBustinOut->best = gArcadeBustinOut->score;
                    }
                }
            }
        }
    }
}
