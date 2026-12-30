/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct R4 {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
};

struct Tbl {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    u8 w;
    u8 h;
    u8 pad6[0x14];
    u16 f1a;
    u8 pad1c[4];
};

struct Ent {
    u8 pad0[8];
    u8 *attr;
    u16 f0c;
    u8 type;
    u8 pad0f;
};

struct Obj {
    u8 pad0[0x28];
    Ent e[3];
    u8 pad58[0xc8];
    u8 map[1];
};

extern "C" {
extern Tbl gAutopsyOrgans[];
}

static inline R4 GetRect(const Tbl *t) {
    R4 r;
    r.x = t->x0 - t->x1;
    r.y = t->y0 - t->y1;
    r.w = t->w;
    r.h = t->h;
    return r;
}

/* Computes the money earned for organ i: base value +0x1A of its definition, bonus or penalty per cut pixel, then
 * reduction by damage (0 to 0xA00); minimum 1. */
extern "C" s32 CAlienAutopsy_ComputeOrganValue(Obj *self, s32 i) {
    Ent *organ;
    const Tbl *organDef;
    s32 x;
    R4 organRect;
    u8 *attr;
    u8 *burnRow;
    s32 y;
    s32 value;

    organ     = &self->e[i];
    organDef  = &gAutopsyOrgans[organ->type];
    value     = organDef->f1a * 4;
    organRect = GetRect(&gAutopsyOrgans[self->e[i].type]);
    burnRow   = self->map + organRect.y * 256 + organRect.x;
    attr      = self->e[i].attr;

    for (y = 0; y < organDef->h; y++) {
        for (x = 0; x < organDef->w; x++) {
            if (burnRow[x] >= 0xc0) {
                switch (attr[x]) {
                    case 1:
                    case 2:
                    case 12:
                        value -= 2;
                        break;
                    case 3:
                        value -= 1;
                        break;
                    case 4:
                        value += 4;
                        break;
                    case 13:
                        value -= 3;
                        break;
                }
            }
        }
        burnRow += 0x100;
        attr += organDef->w;
    }
    value = value * (0xa00 - organ->f0c) / 0xc800;
    if (value <= 0) {
        value = 1;
    }
    return value;
}
