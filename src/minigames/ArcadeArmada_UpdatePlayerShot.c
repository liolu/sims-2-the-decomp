/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" -pragma "opt_loop_invariants off" -pragma "opt_dead_assignments off" */
#include "m2c.h"

/* byte rectangle, copied as one word */
typedef union {
    struct {
        u8 x0, y0, x1, y1;
    } r;
    u32 w;
} Rect;

typedef struct {
    u8 x, y, type, state;
} Ent;

typedef struct {
    Ent ents[29];
    u8 pad74[0xa4 - 0x74];
    Ent player;
    u8 *sound;
    u8 padAC[0xbc - 0xac];
    s32 score;
    u8 padC0[3];
    u8 left;
} Game;

extern Game *gArcadeArmada;
extern Rect data_02124838[];
extern Rect data_02124868[];
extern u8 data_021247fc[];
extern u8 data_02124808[];

s32 Random_GetUpTo(s32);
void Sound_PlayAt(s32, void *);

static inline s32 Overlap(Rect a, Rect b) {
    if (a.r.x1 <= b.r.x0 || a.r.y1 <= b.r.y0 || a.r.x0 >= b.r.x1 || a.r.y0 >= b.r.y1) {
        return 0;
    }
    return 1;
}

/* Space Armada arcade: moves the player shot up 6 pixels per frame and tests the 29 targets; adds the points
 * (table data_02124808) or a random bonus for the saucer. */
void ArcadeArmada_UpdatePlayerShot(void) {
    s32 i;
    s32 off;
    Ent *shot;
    Ent *target;
    Rect a;
    Rect b;
    Rect c;
    Rect d;
    u32 word;

    shot = &gArcadeArmada->player;
    if (shot->type == 4) {
        return;
    }
    if (shot->y < 6) {
        shot->type = 4;
        return;
    }
    shot->y -= 6;
    for (i = 0, off = 0; i < 29; i++, off += 4) {
        target = (Ent *) ((u8 *) gArcadeArmada + (u32) off);
        if (target->type < 5) {
            a.r.x0 = shot->x + data_02124838[shot->type].r.x0;
            a.r.y0 = shot->y + data_02124838[shot->type].r.y0;
            a.r.x1 = shot->x + data_02124838[shot->type].r.x1;
            a.r.y1 = shot->y + data_02124838[shot->type].r.y1;
            word   = a.w;
            b.r.x0 = target->x + data_02124868[target->type].r.x0;
            b.r.y0 = target->y + data_02124868[target->type].r.y0;
            b.r.x1 = target->x + data_02124868[target->type].r.x1;
            b.r.y1 = target->y + data_02124868[target->type].r.y1;
            c.w    = word;
            d.w    = b.w;
            if (Overlap(c, d)) {
                if (target->type == 4) {
                    gArcadeArmada->score += data_021247fc[Random_GetUpTo(3)];
                } else {
                    gArcadeArmada->score += data_02124808[target->type];
                    gArcadeArmada->left--;
                }
                Sound_PlayAt(0x2c, gArcadeArmada->sound + 0x78);
                shot->type    = 4;
                target->type  = 6;
                target->state = 8;
                return;
            }
        }
    }
}
