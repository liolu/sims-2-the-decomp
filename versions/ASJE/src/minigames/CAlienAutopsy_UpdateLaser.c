/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

typedef volatile u16 vu16;

typedef struct {
    u16 x;
    u16 y;
} Pt;
typedef struct {
    u16 a;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 x, y, w, h;
} Quad;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 held : 1;
    u8 b3 : 1;
    u8 trig : 1;
    u8 rel : 1;
    u8 b6 : 2;
    u8 pad1[0x29];
    u16 x;
    u16 y;
} Touch;

typedef struct {
    u8 x0, x1, x2, x3, x4, x5;
    u16 x6;
    u8 pad8[0x18];
} Def;

typedef struct {
    void *model;
    void *pal;
    s32 f8;
    u16 t;
    u8 id;
    u8 flag;
} Ent;

typedef struct {
    u8 pad0[0x28];
    Ent ent[3];
    u8 pad58[0x120 - 0x58];
    u8 buf[0xc000];
    u8 c120[0xc9e0 - 0xc120];
    u8 padc9e0[0xc9f5 - 0xc9e0];
    u8 c9f5;
    u8 padc9f6[0xca04 - 0xc9f6];
    s32 ca04;
    u8 ca08;
    u8 ca09;
} Obj;

typedef struct {
    Ent *ent;
    Def *def;
    u32 w;
    u32 h;
    u8 *dst;
    s32 src;
    u8 *tmp;
    u8 f1c;
    u8 f1d;
} Ctx;

extern Touch *gStylus;
extern s32 gScreen;
extern u8 data_ov000_0214e87c[];
extern u8 data_ov000_0214e854[];
extern u8 data_ov000_0214ea20[4];
extern u16 data_ov000_0214e828;
extern Def gAutopsyOrgans[];

s32 Stylus_FindRect(Touch *, Pt, void *, s32, s32 *);
void Bg_LoadFileWithControl(U16One, s32, s32, s32, s32, s32, s32, U16Pair, Quad, s32);
void Bg_SetControl(s32, U16One);
s32 Sound_Play(s32);
void Bg_HideLayer(s32);
void Sound_Stop(s32);
s32 Stylus_GetMovement(Touch *, u8 *, u8 *);
void Bg_SetScrollPixels(s32, s32, s32);
void CAlienAutopsy_BurnLine(Obj *, s32, s32, s32, s32);
void CAlienAutopsy_RecolorCut(Obj *, s32, s32, Quad);
void Mem_Set(void *, s32, s32);
void CAlienAutopsy_FloodFillCut(Obj *, Ctx *);
void CAlienAutopsy_SetButtonState(Obj *, s32, s32);
void CAlienAutopsy_UploadCutTile(Obj *, s32, s32);

static inline void Redraw(Obj *o, Quad r) {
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

static inline Quad DefRect(Def *d) {
    Quad q;
    q.x = d->x0 - d->x2;
    q.y = d->x1 - d->x3;
    q.w = d->x4;
    q.h = d->x5;
    return q;
}

/* Tool 0, the laser: burns under the stylus, redraws the touched area and checks in turn whether an organ is
 * completely cut around. */
void CAlienAutopsy_UpdateLaser(Obj *self) {
    u8 startPos[2];
    u8 endPos[2];
    u16 control;
    Touch *stylus;
    Pt touchPos;
    s32 hitButton;
    Quad dirtyRect;
    Quad laserRect;
    Quad frameRect;
    s32 x0, y0, x1, y1;
    s32 i;
    Ctx fill;
    Ent *organ;
    Def *organDef;
    u32 halfHeight;

    stylus = gStylus;
    if (stylus->trig) {
        touchPos.x = stylus->x;
        touchPos.y = stylus->y;
        if (Stylus_FindRect(stylus, touchPos, data_ov000_0214e87c, 3, &hitButton) == 0 &&
            Stylus_FindRect(gStylus, touchPos, data_ov000_0214e854, 2, &hitButton) == 0) {
            self->c9f5  = 1;
            self->ca08  = 0;
            laserRect   = *(Quad *) data_ov000_0214ea20;
            laserRect.y = self->ca08 * 25;
            Bg_LoadFileWithControl((control = data_ov000_0214e828, *(U16One *) &control), 0x225, 1, 0, 0, 0, 0,
                                   (U16Pair) {0, 0}, laserRect, 5);
            *(vu16 *) ((gScreen << 12) + 0x4000010) = 0x60 - gStylus->x;
            *(vu16 *) ((gScreen << 12) + 0x4000012) = 0xbd - gStylus->y;
            Bg_SetControl(0, *(U16One *) &control);
            self->ca04 = Sound_Play(0x30);
        }
    } else if (stylus->rel && self->c9f5 == 1) {
        self->c9f5 = 0;
        Bg_HideLayer(0);
        Sound_Stop(self->ca04);
    }
    if (self->c9f5 == 1) {
        if (Stylus_GetMovement(gStylus, startPos, endPos) == 0) {
            stylus      = gStylus;
            startPos[0] = stylus->x;
            startPos[1] = stylus->y;
            endPos[0]   = startPos[0];
            endPos[1]   = startPos[1];
        }
        self->ca09++;
        if (self->ca09 >= 6) {
            self->ca09 = 0;
        }
        frameRect   = *(Quad *) data_ov000_0214ea20;
        frameRect.y = self->ca09 * 25;
        Bg_LoadFileWithControl(*(U16One *) &data_ov000_0214e828, 0x225, 1, 0, 0, 0, 0, (U16Pair) {0, 0}, frameRect, 5);
        Bg_SetScrollPixels(0, 0x60 - endPos[0], 0xbd - endPos[1]);
        CAlienAutopsy_BurnLine(self, startPos[0], startPos[1], endPos[0], endPos[1]);
        if (startPos[0] < endPos[0]) {
            x0 = startPos[0];
            x1 = endPos[0];
        } else {
            x0 = endPos[0];
            x1 = startPos[0];
        }
        if (startPos[1] < endPos[1]) {
            y0 = startPos[1];
            y1 = endPos[1];
        } else {
            y0 = endPos[1];
            y1 = startPos[1];
        }
        if (x0 >= 2) {
            x0 -= 2;
        } else {
            x0 = 0;
        }
        if (y0 >= 2) {
            y0 -= 2;
        } else {
            y0 = 0;
        }
        if (x1 <= 0xfd) {
            x1 += 2;
        } else {
            x1 = 0xff;
        }
        if (y1 <= 0xfd) {
            y1 += 2;
        } else {
            y1 = 0xff;
        }
        dirtyRect.x = x0;
        dirtyRect.y = y0;
        dirtyRect.w = x1 - x0;
        dirtyRect.h = y1 - y0;
        for (i = 0; i < 3; i++) {
            if (self->ent[i].id != 5 && self->ent[i].t < 0xa00) {
                if (self->ent[i].flag != 0) {
                    CAlienAutopsy_RecolorCut(self, i, 1, dirtyRect);
                } else {
                    CAlienAutopsy_RecolorCut(self, i, 0, dirtyRect);
                    if ((self->ca08 & 3) == i) {
                        organ      = &self->ent[i];
                        fill.ent   = organ;
                        organDef   = &gAutopsyOrgans[organ->id];
                        fill.def   = organDef;
                        fill.w     = (u32) organDef->x4 >> 1;
                        halfHeight = (u32) organDef->x5 >> 1;
                        fill.h     = halfHeight;
                        fill.dst   = self->buf + ((organDef->x1 + halfHeight - organDef->x3) << 8);
                        fill.src   = halfHeight * organDef->x4 + organ->f8;
                        fill.tmp   = self->c120 + halfHeight * 20;
                        fill.f1c   = 0;
                        fill.f1d   = 0;
                        Mem_Set(self->c120, 0, organDef->x5 * 20);
                        CAlienAutopsy_FloodFillCut(self, &fill);
                        self->ent[i].flag = fill.f1c == 0 ? 1 : 0;
                        if (self->ent[i].flag != 0) {
                            CAlienAutopsy_SetButtonState(self, 6, 2);
                            CAlienAutopsy_RecolorCut(self, i, 1, (Quad) {0, 0, 0, 0});
                            Redraw(self, DefRect(&gAutopsyOrgans[self->ent[i].id]));
                        }
                    }
                }
            }
        }
        Redraw(self, dirtyRect);
    }
    self->ca08++;
}
