/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y, type, state;
} Ent;

typedef struct {
    u8 x, y, type;
} Shot;

typedef struct {
    Ent ents[29];
    Shot shots[16];
    Ent player;
    u8 *sound;
    u8 padAC[0xbc - 0xac];
    s32 score;
    u8 c0;
    u8 over;
    u8 c2;
    u8 left;
    u8 drop;
    u8 timer;
    u8 period;
    s8 dir;
    u8 turned;
    u8 frame[5];
    u8 frameTimer[5];
    s8 frameDir[5];
    s8 ufoDir;
    u8 d9;
} Game;

extern Game *gArcadeArmada;
extern const u8 data_0212433c[];

s32 Random_GetUpTo(s32);
void Sound_PlayAt(s32, void *);

static inline void Shoot(Ent *e, u8 type) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (gArcadeArmada->shots[i].type == 4) {
            Shot *s = &gArcadeArmada->shots[i];
            s->type = type;
            s->x    = e->x + 4;
            s->y    = e->y + 8;
            Sound_PlayAt(0x2b, gArcadeArmada->sound + 0x78);
            break;
        }
    }
}

/* Moves the 28 invaders (4 rows of 7) and the bonus saucer: they speed up as their number (+0xC3) drops, go down
 * 12 pixels at the edge and fire at random; reaching y 0x60 = game lost. */
void ArcadeArmada_UpdateInvaders(void) {
    s32 move = 0;
    s32 fall = 0;
    s32 i;
    s32 r;
    s32 c;
    s32 atEdge;
    s32 row;
    s32 col;
    s32 step;
    Ent *invader;
    Ent *p;
    Ent *ufo;

    gArcadeArmada->period = gArcadeArmada->left * 7 / 28 + 1;
    for (i = 0; i < 5; i++) {
        gArcadeArmada->frameTimer[i]--;
        if (gArcadeArmada->frameTimer[i] == 0) {
            gArcadeArmada->frameTimer[i] = data_0212433c[i];
            gArcadeArmada->frame[i] += gArcadeArmada->frameDir[i];
            if (gArcadeArmada->frame[i] == 0 || gArcadeArmada->frame[i] >= 2) {
                gArcadeArmada->frameDir[i] = -gArcadeArmada->frameDir[i];
            }
        }
    }
    if (gArcadeArmada->drop != 0) {
        gArcadeArmada->drop--;
        if (gArcadeArmada->drop == 4) {
            fall               = 1;
            gArcadeArmada->dir = -gArcadeArmada->dir;
            Sound_PlayAt(0x2a, gArcadeArmada->sound + 0x78);
            for (r = 3; r >= 0; r--) {
                for (c = 0; c < 7; c++) {
                    if (gArcadeArmada->ents[r * 7 + c].y >= 0x60) {
                        gArcadeArmada->over = 1;
                        r                   = -1;
                        c                   = 8;
                    }
                }
            }
        }
    } else {
        gArcadeArmada->timer--;
        if (gArcadeArmada->timer == 0) {
            atEdge               = 0;
            gArcadeArmada->timer = gArcadeArmada->period;
            if (gArcadeArmada->dir < 0) {
                col  = 0;
                step = 1;
            } else {
                col  = 6;
                step = -1;
            }
            for (; col >= 0 && col < 7; col += step) {
                for (row = 0; row < 4; row++) {
                    invader = &gArcadeArmada->ents[row * 7 + col];
                    if (invader->type < 4) {
                        row = 5;
                        col = 8;
                        if (invader->x <= 2 || invader->x >= 0x72) {
                            atEdge = 1;
                        }
                    }
                }
            }
            if (atEdge && gArcadeArmada->turned == 0) {
                gArcadeArmada->drop   = 8;
                gArcadeArmada->turned = 1;
            } else {
                gArcadeArmada->turned = 0;
                move                  = 1;
            }
        }
    }
    for (i = 0; i < 29; i++) {
        p = &gArcadeArmada->ents[i];
        if (p->type == 6) {
            p->state--;
            if (p->state == 0) {
                p->type = 5;
            }
        } else if (p->type < 4) {
            if (Random_GetUpTo(700) == 0) {
                if (Random_GetUpTo(10) == 0) {
                    Shoot(p, Random_GetUpTo(1) + 1);
                } else {
                    Shoot(p, 0);
                }
            }
            if (move) {
                p->x += gArcadeArmada->dir;
            }
            if (fall) {
                p->y += 12;
            }
        }
    }
    ufo = &gArcadeArmada->ents[28];
    if (ufo->type < 5) {
        if (ufo->x < -gArcadeArmada->ufoDir || ufo->x + gArcadeArmada->ufoDir >= 0x70) {
            ufo->type = 5;
        } else {
            ufo->x += gArcadeArmada->ufoDir;
        }
    }
}
