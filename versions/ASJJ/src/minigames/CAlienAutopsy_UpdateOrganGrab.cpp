/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct R4 {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
};

struct Spr {
    virtual void f0();
    virtual void Release();
    volatile u32 flags;
    u8 pad8[0x10 - 0x8];
    u32 pad10_0 : 8;
    u32 mode : 2;
    u32 pad10_10 : 22;
    u8 pad14[0x50 - 0x14];
    Fx32 x;
    Fx32 y;
};

struct Layout {
    Spr **objs;
};

struct Touch {
    u8 b0 : 4;
    u8 press : 1;
    u8 release : 1;
    u8 b6 : 2;
    u8 pad1[0x2a - 1];
    u16 x;
    u16 y;
};

struct Tbl {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    u8 w;
    u8 h;
    u16 f6;
    u8 anim0[8];
    u8 anim1[8];
    u16 f18;
    u16 f1a;
    Fx32 scale;
};

struct Ent {
    Spr *spr;
    void *pal;
    u8 *attr;
    u16 f0c;
    u8 type;
    u8 flag;
};

struct Obj {
    u8 pad0[0x24];
    Layout *lay;
    Ent e[3];
    u8 pad58[0xc9e8 - 0x58];
    void *c9e8;
    s32 c9ec;
    u8 padc9f0[0xc9f4 - 0xc9f0];
    u8 c9f4;
    u8 c9f5;
    u8 padc9f6[0xc9fd - 0xc9f6];
    u8 c9fd[2];
    u8 padc9ff;
    u8 ca00;
    u8 padca01[0xca0c - 0xca01];
    u8 ca0c;
};

extern "C" {
extern Touch *gStylus;
extern Tbl gAutopsyOrgans[];
extern u8 data_ov000_0214e4a0[];
extern u8 data_ov000_0214e4b4[];
extern u8 data_ov000_0214e4bc[];
extern u16 data_ov000_0214e4c4[];
s32 Stylus_IsInRect(Touch *, void *, s32, s32);
void CActorSprite_PlayAnimScript(Spr *, u16, s32);
void CActorSprite_StartScaleTween(Spr *, Fx32, Fx32, s32);
void CActorSprite_SetScale(Spr *, Fx32, Fx32, s16);
s32 Sound_Play(s32);
void CActorSprite_SetFrame(Spr *, s32);
void CActorSprite_SetPriority(Spr *, s32);
void CActorSprite_FreeAffine(Spr *);
void CActorSprite_SetResource(Spr *, void *);
void Text_SetFirstNumber(s32);
void Text_SetFont(s32, s32, s32);
s32 Text_GetString(s32);
void CActorSprite_SetText(void *, s32);
void CActorSprite_CenterTextAt(void *, u8, u8);
void CAlienAutopsy_SetButtonState(Obj *, s32, s32);
void CAlienAutopsy_RecolorCut(Obj *, s32, s32, R4);
void CAlienAutopsy_UploadCutTile(Obj *, s32, s32);
s32 CAlienAutopsy_ComputeOrganValue(Obj *, s32);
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

static inline u8 GetAttr(Obj *o, u32 i, u16 x, u16 y) {
    Ent *e       = &o->e[i];
    const Tbl *t = &gAutopsyOrgans[e->type];
    u8 rx        = t->x0 - t->x1;
    u8 ry        = t->y0 - t->y1;
    if (x >= rx && x < rx + t->w && y >= ry && y < ry + t->h) {
        return *(e->attr + (x - rx) + (y - ry) * t->w);
    }
    return 0xf;
}

/* Tool 1: grabs a fully cut organ and drops it in the cooler (area data_ov000_0214e4b4), which adds its value to
 * the earnings +0xC9EC. */
extern "C" void CAlienAutopsy_UpdateOrganGrab(Obj *self) {
    Touch *stylus = gStylus;
    u16 x         = stylus->x;
    u16 y         = stylus->y;
    Ent *organ;

    switch (self->c9f5) {
        case 3: {
            organ = &self->e[self->ca0c];
            if (stylus->release) {
                Tbl *organDef = &gAutopsyOrgans[organ->type];
                if (Stylus_IsInRect(stylus, data_ov000_0214e4b4, 1, 0) != 0) {
                    CActorSprite_PlayAnimScript(self->lay->objs[11], data_ov000_0214e4c4[7], 0);
                    Fx32 zoom = organDef->scale * Fx32(0x800);
                    CActorSprite_StartScaleTween(organ->spr, zoom, zoom, 8);
                    Sound_Play(0x109);
                    CAlienAutopsy_RecolorCut(self, self->ca0c, 0, (R4) {0, 0, 0, 0});
                    Redraw(self, GetRect(&gAutopsyOrgans[self->e[self->ca0c].type]));
                    self->c9ec += CAlienAutopsy_ComputeOrganValue(self, self->ca0c);
                    Text_SetFirstNumber(self->c9ec);
                    Text_SetFont(3, 0, 0);
                    CActorSprite_SetText(self->c9e8, Text_GetString(0x1c));
                    CActorSprite_CenterTextAt(self->c9e8, data_ov000_0214e4a0[0], data_ov000_0214e4a0[1]);
                    self->c9f5 = 4;
                } else {
                    if (Stylus_IsInRect(gStylus, data_ov000_0214e4bc, 1, 0) != 0) {
                        CActorSprite_SetFrame(self->lay->objs[4], 1);
                        self->c9fd[1] = 0x1e;
                        Sound_Play(0x171);
                    }
                    organ->spr->x = Fx32(organDef->x0 << 12);
                    organ->spr->y = Fx32(organDef->y0 << 12);
                    CActorSprite_SetResource(organ->spr, organDef->anim0);
                    CActorSprite_SetPriority(organ->spr, 3);
                    CActorSprite_FreeAffine(organ->spr);
                    self->lay->objs[11]->flags &= ~1;
                    CAlienAutopsy_SetButtonState(self, 8, 0);
                    self->ca0c = 3;
                    self->c9f5 = 0;
                }
            } else {
                organ->spr->x          = Fx32(x << 12);
                organ->spr->y          = Fx32(y << 12);
                self->lay->objs[11]->x = Fx32(x << 12);
                self->lay->objs[11]->y = Fx32(y << 12);
                if ((self->lay->objs[11]->flags & 0x400000) == 0x400000) {
                    CActorSprite_PlayAnimScript(self->lay->objs[11], data_ov000_0214e4c4[5], 0);
                }
            }
            break;
        }
        case 4:
            if ((self->lay->objs[11]->flags & 0x400000) == 0x400000) {
                organ = &self->e[self->ca0c];
                organ->spr->flags &= ~1;
                organ->type = 5;
                self->lay->objs[11]->flags &= ~1;
                CAlienAutopsy_SetButtonState(self, 8, 0);
                self->ca0c = 3;
                self->c9f5 = 0;
            }
            break;
        case 0:
            if (stylus->press) {
                organ = self->e;
                s32 i;
                for (i = 0; i < 3; i++, organ++) {
                    if (organ->type != 5) {
                        Tbl *organDef = &gAutopsyOrgans[organ->type];
                        if (self->e[i].flag != 0 && organ->f0c < 0xa00 && GetAttr(self, i, x, y) < 0xe) {
                            self->ca00 = 1;
                            self->ca0c = i;
                            CActorSprite_SetResource(organ->spr, organDef->anim1);
                            CActorSprite_SetPriority(organ->spr, 1);
                            Fx32 zoom;
                            zoom = organDef->scale * Fx32(0x1000);
                            if (zoom > Fx32(0x2000)) {
                                zoom = Fx32(0x2000);
                            }
                            CActorSprite_SetScale(organ->spr, zoom, zoom, 0);
                            zoom = organDef->scale * Fx32(0x1400);
                            if (zoom > Fx32(0x2000)) {
                                zoom = Fx32(0x2000);
                            }
                            CActorSprite_StartScaleTween(organ->spr, zoom, zoom, 8);
                            organ->spr->mode = 3;
                            organ->spr->x    = Fx32(x << 12);
                            organ->spr->y    = Fx32(y << 12);
                            self->c9f5       = 3;
                            CActorSprite_PlayAnimScript(self->lay->objs[11], data_ov000_0214e4c4[6], 0);
                            self->lay->objs[11]->flags |= 0x11;
                            self->lay->objs[11]->x = Fx32(x << 12);
                            self->lay->objs[11]->y = Fx32(y << 12);
                            CAlienAutopsy_SetButtonState(self, 8, 2);
                            Sound_Play(0x31);
                            break;
                        }
                    }
                }
            }
            break;
    }
}
