/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y, w, h;
} R4;

typedef struct {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    u8 w;
    u8 h;
    u8 pad6[0x1a];
} Tbl;

typedef struct {
    u8 pad0[8];
    u8 *attr;
    u16 f0c;
    u8 type;
    u8 flag;
} Ent;

typedef struct {
    u8 pad0[0x28];
    Ent e[3];
} Obj;

extern Tbl gAutopsyOrgans[];
s32 FX_DivS32(s32, s32);
s32 FX_Div(s32, s32);
void CAlienAutopsy_RecolorCut(Obj *, s32, s32, R4);
void CAlienAutopsy_UploadCutTile(Obj *, s32, s32);
void CAlienAutopsy_BurnPoint(Obj *, s32, s32, s32);

static inline s32 GetAttr(Obj *o, u32 i, u8 px, u8 py) {
    Ent *e       = &o->e[i];
    const Tbl *t = &gAutopsyOrgans[e->type];
    s32 y        = py;
    s32 x        = px;
    u8 ry        = t->y0 - t->y1;
    u8 rx        = t->x0 - t->x1;
    if (x >= rx && x < rx + t->w && y >= ry && y < ry + t->h) {
        return e->attr[(y - ry) * t->w + (x - rx)];
    }
    return 0xf;
}

static inline R4 GetRect(const Tbl *t) {
    R4 r;
    r.x = t->x0 - t->x1;
    r.y = t->y0 - t->y1;
    r.w = t->w;
    r.h = t->h;
    return r;
}

static inline void Redraw(Obj *o, R4 r) {
    s32 x, y;
    s32 x0 = r.x >> 3;
    s32 y0 = r.y >> 3;
    s32 w  = (r.w + 7) >> 3;
    s32 h  = (r.h + 7) >> 3;
    for (y = 0; y <= h; y++) {
        for (x = 0; x <= w; x++) {
            CAlienAutopsy_UploadCutTile(o, x0 + x, y0 + y);
        }
    }
}

static inline u16 Sqrt(u32 n) {
    *(volatile u16 *) 0x40002b0 = 0;
    *(volatile u32 *) 0x40002b8 = n;
    while (*(volatile u16 *) 0x40002b0 & 0x8000) {
    }
    return *(volatile u16 *) 0x40002b4;
}

/* Traces the laser from (x0, y0) to (x1, y1) point by point; touching the inside of an organ raises its damage, up
 * to 0xA00 where it is lost. */
void CAlienAutopsy_BurnLine(Obj *self, s32 x0, s32 y0, s32 x1, s32 y1) {
    s32 dx, dy;
    s32 length;
    s32 strength;
    s32 stepX, stepY;
    s32 pointX, pointY;
    s32 fixedX, fixedY;
    s32 j;
    u32 i;
    s32 tissue;
    u8 midX, midY;

    dx     = x1 - x0;
    dy     = y1 - y0;
    length = dx < 0 ? -dx : dx;
    if ((dy < 0 ? -dy : dy) > length) {
        length = dy < 0 ? -dy : dy;
    }
    if (length > 0) {
        strength = FX_DivS32(0x10000, Sqrt(length));
        stepX    = FX_Div(dx << 12, length << 12);
        stepY    = FX_Div(dy << 12, length << 12);
        fixedX   = x0 << 12;
        fixedY   = y0 << 12;
        pointX   = x0;
        pointY   = y0;
        for (j = 0; j <= length; j++) {
            CAlienAutopsy_BurnPoint(self, pointX, pointY, strength);
            fixedY += stepY;
            fixedX += stepX;
            pointY = (fixedY + 0x800) >> 12;
            pointX = (fixedX + 0x800) >> 12;
        }
    } else {
        CAlienAutopsy_BurnPoint(self, x0, y0, 0x10000);
    }
    midX = (x0 + x1) >> 1;
    midY = (y0 + y1) >> 1;
    for (i = 0; i < 3; i++) {
        if (self->e[i].type != 5 && self->e[i].f0c < 0xa00) {
            tissue = GetAttr(self, i, midX, midY);
            if (tissue == 0xd) {
                self->e[i].f0c += 14;
            } else if (tissue == 0xc) {
                self->e[i].f0c += 7;
            } else if (tissue == 4) {
                self->e[i].f0c += 2;
            } else if (tissue == 3) {
                self->e[i].f0c += 1;
            }
            if (self->e[i].f0c >= 0xa00) {
                self->e[i].f0c = 0xa00;
                if (self->e[i].flag != 0) {
                    CAlienAutopsy_RecolorCut(self, i, 0, (R4) {0, 0, 0, 0});
                    Redraw(self, GetRect(&gAutopsyOrgans[self->e[i].type]));
                }
            }
        }
    }
}
