/* compiler: 1.2/b56 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Tbl {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    u8 w;
    u8 h;
    u8 pad6[0x1a];
};

struct Ent {
    u8 pad0[8];
    u8 *attr;
    u16 f0c;
    u8 type;
    u8 pad0f;
};

struct Sim {
    void *spr;
    s32 f4;
    Fx32 rot;
    s32 fc;
    u8 f10;
    u8 target;
    u8 x;
    u8 y;
    u8 dirty;
    u8 pad15[3];
};

struct Obj {
    u8 pad0[0x28];
    Ent e[3];
    Sim s[4];
    u8 padb8[0xc9f4 - 0xb8];
    u8 state;
    u8 mode;
    u8 padc9f6[0xca0c - 0xc9f6];
    u8 who;
};

extern "C" {
extern Tbl gAutopsyOrgans[];
extern u8 data_ov000_0214e4ac[];
void CActorSprite_SetResource(void *, void *);
void CActorSprite_SetScale(void *, Fx32, Fx32, s16);
u16 Random_GetUpTo(u16);
}

static inline s32 GetAttr(Ent *e, s32 x, s32 y) {
    const Tbl *t = &gAutopsyOrgans[e->type];
    u8 rx        = t->x0 - t->x1;
    u8 ry        = t->y0 - t->y1;
    if (x >= rx && x < rx + t->w && y >= ry && y < ry + t->h) {
        return e->attr[(y - ry) * t->w + (x - rx)];
    }
    return 0xf;
}

/* Picks at random a still healthy organ and a point inside it for parasite parasiteIndex; target 3 means no organ
 * and the parasite flees. */
extern "C" void CAlienAutopsy_PickParasiteTarget(Obj *self, s32 parasiteIndex) {
    Sim *s;
    s32 candidateCount;
    s32 candidates[4];
    s32 i;
    const Tbl *organDef;

    s              = &self->s[parasiteIndex];
    candidateCount = 0;
    if (s->dirty == 1) {
        s->dirty = 0;
        CActorSprite_SetResource(s->spr, data_ov000_0214e4ac);
        CActorSprite_SetScale(s->spr, Fx32(0x1000), Fx32(0x1000), (s->rot * Fx32(0x517c)).v - 0x4000);
    }
    for (i = 0; i < 3; i++) {
        if (self->e[i].type != 5 && self->e[i].f0c < 0xa00 && (self->mode != 3 || self->who != s->target) &&
            self->state <= 2) {
            candidates[candidateCount++] = i;
        }
    }
    if (candidateCount > 0) {
        s->target = candidates[Random_GetUpTo(candidateCount - 1)];
        organDef  = &gAutopsyOrgans[self->e[s->target].type];
        do {
            s->x = organDef->x0 - organDef->x1 + Random_GetUpTo(organDef->w);
            s->y = organDef->y0 - organDef->y1 + Random_GetUpTo(organDef->h);
        } while (GetAttr(&self->e[s->target], s->x, s->y) != 0xd);
    } else {
        s->target = 3;
    }
}
