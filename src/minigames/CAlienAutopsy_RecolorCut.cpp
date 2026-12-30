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

/* Recolours the already cut pixels (>= 0xC0) of organ organIndex inside the given rectangle; mode 1 separates
 * clean trace (0xC3) from overshoot (0xC4). */
extern "C" void CAlienAutopsy_RecolorCut(Obj *self, s32 organIndex, s32 mode, R4 clipRect) {
    R4 organRect;
    s32 originY, originX;
    s32 x0, y0, x1, y1;
    s32 w, h;
    s32 x, y;
    u8 *attr;
    u8 *burnRow;
    const Tbl *organDef;

    organDef  = &gAutopsyOrgans[self->e[organIndex].type];
    organRect = GetRect(&gAutopsyOrgans[self->e[organIndex].type]);
    x0        = organRect.x;
    y0        = organRect.y;
    originX   = x0;
    originY   = y0;
    x1        = x0 + organRect.w - 1;
    y1        = y0 + organRect.h - 1;
    if (clipRect.x != 0 || clipRect.y != 0 || clipRect.w != 0 || clipRect.h != 0) {
        if (x0 > clipRect.x + clipRect.w) {
            return;
        }
        if (y0 > clipRect.y + clipRect.h) {
            return;
        }
        if (x1 < clipRect.x) {
            return;
        }
        if (y1 < clipRect.y) {
            return;
        }
        if (x0 < clipRect.x) {
            x0 = clipRect.x;
        }
        if (y0 < clipRect.y) {
            y0 = clipRect.y;
        }
        if (x1 > clipRect.x + clipRect.w) {
            x1 = clipRect.x + clipRect.w;
        }
        if (y1 > clipRect.y + clipRect.h) {
            y1 = clipRect.y + clipRect.h;
        }
    }
    attr    = self->e[organIndex].attr + (y0 - originY) * organDef->w;
    burnRow = self->map + y0 * 256;
    w       = x1 - x0;
    h       = y1 - y0;
    burnRow += x0;
    attr += x0 - originX;
    if (mode == 1) {
        for (y = 0; y <= h; y++) {
            for (x = 0; x <= w; x++) {
                if (burnRow[x] >= 0xc0) {
                    if (attr[x] <= 2) {
                        burnRow[x] = 0xc3;
                    } else if (attr[x] <= 4) {
                        burnRow[x] = 0xc4;
                    } else if (attr[x] <= 13) {
                        burnRow[x] = 0xc1;
                    }
                }
            }
            burnRow += 0x100;
            attr += organDef->w;
        }
    } else {
        for (y = 0; y <= h; y++) {
            for (x = 0; x <= w; x++) {
                if (burnRow[x] >= 0xc0) {
                    if (attr[x] <= 4) {
                        burnRow[x] = 0xc2;
                    } else if (attr[x] <= 13) {
                        burnRow[x] = 0xc1;
                    }
                }
            }
            burnRow += 0x100;
            attr += organDef->w;
        }
    }
}
