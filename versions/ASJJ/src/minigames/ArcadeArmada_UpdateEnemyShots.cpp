/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "m2c.h"

struct Rect {
    union {
        struct {
            u8 x0, y0, x1, y1;
        };
        u32 w;
    };
    Rect() {}
    Rect(const Rect &r) {
        w = r.w;
    }
};

typedef struct {
    u8 x, y, type;
} Obj;

typedef struct {
    u8 pad0[0x74];
    Obj objs[16];
    u8 pad1[0xa8 - 0xa4];
    s32 a8;
    u8 pad2[0xc0 - 0xac];
    u8 c0;
    u8 c1;
} Game;

extern "C" {
extern Game *gArcadeArmada;
extern Rect data_02124364[];
extern u8 gArmadaEnemyShotSpeeds[];

void Sound_PlayAt(s32, s32);
}

static inline s32 Overlap(Rect a, Rect b) {
    if (a.x1 <= b.x0 || a.y1 <= b.y0 || a.x0 >= b.x1 || a.y0 >= b.y1) {
        return 0;
    }
    return 1;
}

/* Moves the 16 enemy shots (+0x74, speeds gArmadaEnemyShotSpeeds); contact with the player (x +0xC0, y 0x70) sets
 * the hit flag +0xC1 and plays sound 0x1F. */
extern "C" void ArcadeArmada_UpdateEnemyShots(void) {
    s32 i;
    Obj *shot;
    Rect a;
    Rect b;
    Rect c;
    Rect d;

    for (i = 0; i < 16; i++) {
        shot = &gArcadeArmada->objs[i];
        if (shot->type == 4) {
            continue;
        }
        shot->y += gArmadaEnemyShotSpeeds[shot->type];
        a.x0 = shot->x + data_02124364[shot->type].x0;
        a.y0 = shot->y + data_02124364[shot->type].y0;
        a.x1 = shot->x + data_02124364[shot->type].x1;
        a.y1 = shot->y + data_02124364[shot->type].y1;
        b.x0 = gArcadeArmada->c0;
        b.y0 = 0x70;
        b.x1 = gArcadeArmada->c0 + 8;
        b.y1 = 0x78;
        c    = a;
        d    = b;
        if (Overlap(c, d)) {
            gArcadeArmada->c1 = 1;
            shot->type        = 4;
            Sound_PlayAt(0x1f, gArcadeArmada->a8 + 0x78);
        } else if (shot->y >= 0x7b) {
            shot->type = 4;
        }
    }
}
