/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 Random_GetRange(s32 lo, s32 hi);
void Sound_PlayAt(s32 id, u8 *pos);

typedef struct {
    u8 pad0[0x88];
    s16 pos;
    s8 vel;
    u8 pad8b;
    s16 target;
    u8 pad8e[2];
    s8 f90;
    s8 f91;
    u8 f92;
    u8 pad93;
    u8 *f94;
    u8 f98;
} Obj;

typedef struct {
    u16 cur;
    u16 trg;
} Keys;

extern Keys *gPad;
extern Obj *gArcadeBustinOut;

/* Bustin' Out: left/right accelerate the paddle (speed 12 at most) and B launches the ball; in demo mode the
 * paddle moves by itself toward the position at +0x8C. */
void ArcadeBustinOut_UpdatePaddle(void) {
    Obj *game;

    gArcadeBustinOut->pos += gArcadeBustinOut->vel;
    if (gArcadeBustinOut->pos < 0) {
        gArcadeBustinOut->pos = 0;
        gArcadeBustinOut->vel *= -1;
        Sound_PlayAt(0x21, gArcadeBustinOut->f94 + 0x78);
    } else if (gArcadeBustinOut->pos > 0x70) {
        gArcadeBustinOut->pos = 0x70;
        gArcadeBustinOut->vel *= -1;
        Sound_PlayAt(0x21, gArcadeBustinOut->f94 + 0x78);
    }
    if (gArcadeBustinOut->f98 == 0) {
        if (gPad->trg & 0x20) {
            gArcadeBustinOut->vel -= 2;
            if (gArcadeBustinOut->vel < -12) {
                gArcadeBustinOut->vel = -12;
            }
        }
        if (gPad->trg & 0x10) {
            gArcadeBustinOut->vel += 2;
            if (gArcadeBustinOut->vel > 12) {
                gArcadeBustinOut->vel = 12;
            }
        }
        if ((gPad->trg & 2) && gArcadeBustinOut->f92 != 0) {
            gArcadeBustinOut->f92 = 0;
            gArcadeBustinOut->f91 = -2;
            game                  = gArcadeBustinOut;
            game->f90             = Random_GetRange(-2, 2) + game->vel / 4;
        }
    } else {
        if (gArcadeBustinOut->target < gArcadeBustinOut->pos + gArcadeBustinOut->vel) {
            gArcadeBustinOut->vel -= 2;
            if (gArcadeBustinOut->vel < -12) {
                gArcadeBustinOut->vel = -12;
            }
        } else if (gArcadeBustinOut->target > gArcadeBustinOut->pos + gArcadeBustinOut->vel) {
            gArcadeBustinOut->vel += 2;
            if (gArcadeBustinOut->vel > 12) {
                gArcadeBustinOut->vel = 12;
            }
        }
        if (gArcadeBustinOut->f92 != 0) {
            gArcadeBustinOut->f92 = 0;
            gArcadeBustinOut->f91 = -2;
            game                  = gArcadeBustinOut;
            game->f90             = Random_GetRange(-2, 2) + game->vel / 4;
        }
    }
    if (gArcadeBustinOut->vel > 0) {
        gArcadeBustinOut->vel--;
    }
    if (gArcadeBustinOut->vel < 0) {
        gArcadeBustinOut->vel++;
    }
}
