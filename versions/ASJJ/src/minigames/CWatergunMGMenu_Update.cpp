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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Spr {
    virtual ~Spr();
    u32 f4;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
};

struct Flags {
    u8 pad[4];
    u32 f4;
};

struct Touch {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad[0x29];
    u16 x;
    u16 y;
};

struct Pad {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
};

struct World {
    u8 pad[0xf8];
    u8 *f8;
    u8 *GetPlayer() const {
        return f8;
    }
};

struct Cam {
    u8 pad[0x18];
    Fx32 f18;
    Fx32 f1c;
};

struct Ent {
    u8 pad[4];
    u32 f4;
    u8 pad8[2];
    u16 fa;
    u16 fc;
    u8 pade[0x130 - 0xe];
    s32 f130;
};

struct Obj {
    u8 pad[0x24];
    Fx32 f24;
    s32 f28;
    s32 f2c;
    Flags *f30;
    u8 f34;
    u8 f35;
    u8 f36;
    u8 pad37;
    Spr *s38;
    Spr *s3c;
    Spr *s40;
    u8 pad44[0x6c - 0x44];
    Spr *f6c;
    u8 f70;
    u8 pad71[3];
    s32 f74;
    u8 f78;
    s8 f79;
    u8 f7a;
    u8 f7b;
    s8 f7c;
    u8 pad7d[3];
    s32 f80;
    s32 f84;
    u8 f88;
};

extern "C" {
void CWatergunMGMenu_PressButton(Obj *, u32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
s32 Sound_Play(s32);
void CControllerManager_SendMessage(u8 *, s32, void *, s32);
void Screen_PushCurrent(s32);
s32 World_GetZoneCount(World *, s32);
s32 World_GetZone(World *, s32, u8);
s32 Zone_Contains(s32, u8 *);
s32 World_IsNearWaterSource(World *, u8 *, Fx32);
void Screen_PopCurrent(void);
void CWatergunMGMenu_ShowHelp(Obj *, s32);
s32 Sound_IsPlaying(s32);
void Sound_Stop(s32);
void CWatergunMGMenu_UpdateButtons(Obj *);
Ent *World_FindNearestActor(World *, u8 *, s32, s32, Fx32, s32, s32);
u8 *ObjectDef_GetEntry(s32);
void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, u8 *);
void CActorSprite_SetPriority(Spr *, s32);
void Bg_SetScrollX(s32, s32);
void Bg_ClearLayer(s32);
extern Touch *gStylus;
extern s32 gGame;
extern World *gWorld;
extern Cam *gState;
extern Pad *gPad;
extern s32 gScreen;
}

static inline void Toggle(void) {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

static inline void ShowBtn(Obj *o) {
    Spr *s = o->s40;
    if (o->f70 != 0) {
        s->f4 |= 1;
    } else {
        s->f4 &= ~1;
    }
}

static inline void StopLoop(Obj *o) {
    o->f35 = 0;
    if (Sound_IsPlaying(o->f74) != 0) {
        Sound_Stop(o->f74);
    }
    o->f88 = 0;
}

static inline s32 IsOk(Ent *e) {
    if (e->f130 != 0 || (e->fc == 0xb && e->fa == 0x104) || e->fc == 2) {
        return 1;
    }
    return 0;
}

static inline void MakeIcon(Obj *o, s32 id, Fx32 x, Fx32 y) {
    u8 *spr = ObjectDef_GetEntry(id);
    Spr *q  = (Spr *) Mem_New(0x74, 0, 4);
    if (q != 0) {
        q = CActorSprite_CtorAlloc(q, 0);
    }
    o->f6c = q;
    CActorSprite_SetPaletteSlot(o->f6c, 5);
    CActorSprite_SetResource(o->f6c, spr);
    o->f6c->x.v = x.v;
    o->f6c->y.v = y.v;
    CActorSprite_SetPriority(o->f6c, 1);
}

/* Water gun loop: pumps the pressure (State+0x1C, 125 max), refills the water (State+0x18, 100) near a water spot,
 * shoots with A or the button and shows the target. */
extern "C" void CWatergunMGMenu_Update(Obj *self) {
    s32 oldPump;
    Touch *stylus;
    u32 x;
    s32 stylusShot;
    s32 nearWater;
    s32 zoneCount;
    u8 i;
    u32 y;
    u8 *p;
    s32 iconId;
    Ent *target;
    Pad *pad;

    oldPump   = self->f24.v;
    self->f36 = 0;
    stylus    = gStylus;
    if (stylus->b4) {
        x = stylus->x;
        y = stylus->y;
        if (x > 0xda && x < 0xfe && y > 10 && y < 0x2e && self->f78 == 0) {
            CWatergunMGMenu_PressButton(self, 0);
            Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
            Sound_Play(0x15d);
        } else if (x > 0x88 && x < 0xac && y > 0x2d && y < 0x51 && self->f78 == 0) {
            CWatergunMGMenu_PressButton(self, 3);
            self->f70 = self->f70 == 0;
            Sound_Play(0x15e);
            Toggle();
            p = gWorld->f8;
            if (p != 0) {
                CControllerManager_SendMessage(p + 0x128, 0x15, 0, 2);
            }
            Toggle();
            ShowBtn(self);
        } else if (x > 0x46 && x < 0x6a && y > 0x9e && y < 0xc2 && self->f78 == 0) {
            self->f78 = 1;
            CWatergunMGMenu_PressButton(self, 4);
            Sound_Play(0x15e);
        } else if (x > 12 && x < 0x34 && y > 0x9e && y < 0xc6 && self->f78 == 0) {
            nearWater = 0;
            Screen_PushCurrent(nearWater);
            zoneCount = World_GetZoneCount(gWorld, 0xe);
            if (zoneCount > 0) {
                for (i = nearWater; i < zoneCount; i++) {
                    s32 r = World_GetZone(gWorld, 0xe, i);
                    if (Zone_Contains(r, gWorld->f8 + 0x78) != 0) {
                        nearWater = 1;
                        break;
                    }
                }
            }
            if (World_IsNearWaterSource(gWorld, gWorld->f8, Fx32(0xe1000)) != 0) {
                nearWater = 1;
            }
            if (nearWater != 0) {
                p = gWorld->f8;
                if (p != 0) {
                    CControllerManager_SendMessage(p + 0x128, 0x16, 0, 2);
                }
                gState->f18 = Fx32(0x64000);
                Sound_Play(0x153);
            }
            Screen_PopCurrent();
            if (nearWater != 0) {
                CWatergunMGMenu_PressButton(self, 2);
            }
        } else if (self->f78 != 0 && self->f7a == 0) {
            if (x > 12 && x < 0x34 && y > 0x9e && y < 0xc6) {
                CWatergunMGMenu_ShowHelp(self, 0x681);
                Sound_Play(0x15e);
            } else if (x > 0x32 && x < 0xe6 && y > 0x5d && y < 0x93) {
                CWatergunMGMenu_ShowHelp(self, 0x67f);
                Sound_Play(0x15e);
            } else if (x > 0xda && x < 0xfe && y > 0x9e && y < 0xc2) {
                CWatergunMGMenu_ShowHelp(self, 0x682);
                Sound_Play(0x15e);
            } else if (x > 0x88 && x < 0xac && y > 0x2d && y < 0x51) {
                CWatergunMGMenu_ShowHelp(self, 0x680);
                Sound_Play(0x15e);
            } else if (x > 0x5e && x < 0x70 && y > 6 && y < 0x56) {
                CWatergunMGMenu_ShowHelp(self, 0x67e);
                Sound_Play(0x15e);
            } else if (x > 0x21 && x < 0x53 && y > 6 && y < 0x56) {
                CWatergunMGMenu_ShowHelp(self, 0x67d);
                Sound_Play(0x15e);
            } else if (self->f7a == 0) {
                self->f78 = 0;
                CWatergunMGMenu_PressButton(self, 4);
                Sound_Play(0x15d);
            }
        }
        if (y >= 0x5d && y <= 0x93 && self->f78 == 0) {
            self->f34 = 1;
            self->f7c = 0;
            self->f80 = Sound_Play(0x151);
        }
    }
    stylusShot = 0;
    self->f35  = stylusShot;
    pad        = gPad;
    if ((pad->f2 & 1) && gState->f18 > Fx32(0) && gState->f1c > Fx32(0)) {
        self->f88 = 1;
        self->f35 = 1;
        if (Sound_IsPlaying(self->f74) == 0) {
            self->f74 = Sound_Play(0x26e);
        }
    } else {
        if (pad->f6 & 1) {
            Sound_Play(0x150);
        }
        if (self->f88 == 1) {
            StopLoop(self);
        }
    }
    stylus = gStylus;
    if (stylus->b2) {
        x = stylus->x;
        y = stylus->y;
        if (self->f34 != 0) {
            if (x < 0x32) {
                x = 0x32;
            }
            if (x > 0xe6) {
                x = 0xe6;
            }
            Fx32 old  = self->f24;
            self->f24 = Fx32((s32) ((x - 0x32) << 12));
            Fx32 d    = old - self->f24;
            if (d < Fx32(0)) {
                d *= Fx32(-0x1000);
            }
            if (d > Fx32(0x5000)) {
                if (old < self->f24) {
                    self->f7c = -1;
                } else if (old > self->f24) {
                    self->f7c = 1;
                } else {
                    self->f7c = 0;
                }
            } else {
                self->f7c = 0;
            }
            if (self->f7c != 0) {
                if (self->f80 == 0 || Sound_IsPlaying(self->f80) == 0) {
                    self->f80 = Sound_Play(0x152);
                }
            }
            Fx32 e2 = old - self->f24;
            if (e2 < Fx32(0)) {
                e2 *= Fx32(-0x1000);
            }
            gState->f1c += e2 * Fx32(0x199);
            if (gState->f1c > Fx32(0x7d000)) {
                gState->f1c = Fx32(0x7d000);
            }
        } else if (self->f78 == 0) {
            if (x > 0xda && x < 0xfe && y > 0x9e && y < 0xc2 && gState->f18 > Fx32(0) && gState->f1c > Fx32(0)) {
                self->f88 = 2;
                self->f35 = 1;
                if (Sound_IsPlaying(self->f74) == 0) {
                    self->f74 = Sound_Play(0x26e);
                }
                stylusShot = 1;
            } else {
                if (x > 0xda && x < 0xfe && y > 0x9e && y < 0xc2) {
                    if (self->f84 == 0 || Sound_IsPlaying(self->f84) == 0) {
                        self->f84 = Sound_Play(0x150);
                    }
                }
                if (self->f88 == 2) {
                    StopLoop(self);
                }
            }
        }
    } else if (self->f34 != 0) {
        self->f34 = 0;
    }
    if (stylusShot == 0 && self->f88 == 2) {
        StopLoop(self);
    }
    if (self->f30 != 0 && (self->f30->f4 & 0x82) == 0x82) {
        self->f70 = self->f70 == 0;
        Toggle();
        p = gWorld->f8;
        if (p != 0) {
            CControllerManager_SendMessage(p + 0x128, 0x15, 0, 2);
        }
        Toggle();
        ShowBtn(self);
    }
    CWatergunMGMenu_UpdateButtons(self);
    if (self->f28 == -1 && self->f70 != 0) {
        self->f70 = 0;
        ShowBtn(self);
    }
    if (self->f28 == -1) {
        if (self->f6c != 0) {
            delete self->f6c;
            self->f6c = 0;
        }
        Screen_PushCurrent(0);
        target = World_FindNearestActor(gWorld, gWorld->GetPlayer(), -1, -1, Fx32(0x384000), -1, 1);
        iconId = -1;
        if (target != 0 && (target->f4 & 1) == 1) {
            if (IsOk(target)) {
                u16 ty = target->fc;
                iconId = target->fa;
                switch (ty) {
                    case 0xb:
                        iconId += 0x3b;
                        break;
                    case 2:
                        iconId += 2;
                        break;
                }
            }
        }
        Screen_PopCurrent();
        if (iconId != -1) {
            MakeIcon(self, iconId, Fx32(0xc3000), Fx32(0x42000));
        }
    }
    iconId = self->f28;
    if (iconId != -1) {
        switch (self->f2c) {
            case 0xb:
                iconId += 0x3b;
                break;
            case 2:
                iconId += 2;
                break;
        }
        if (self->f6c != 0) {
            delete self->f6c;
        }
        MakeIcon(self, iconId, Fx32(0xc3000), Fx32(0x42000));
    }
    if (self->f6c == 0 && self->f70 != 0) {
        self->f70 = 0;
        ShowBtn(self);
    }
    Bg_SetScrollX(1, (-0x4a - (oldPump >> 12)) << 16);
    self->s38->y = (Fx32(0x1000) - gState->f1c * Fx32(0x20)) * Fx32(0x50000) + Fx32(0x6000);
    self->s3c->y = (Fx32(0x1000) - gState->f18 * Fx32(0x28)) * Fx32(0x50000) + Fx32(0x6000);
    if (gStylus->b4 && self->f79 != 0 && self->f78 != 0 && self->f7b == 0) {
        self->f79 = 0;
        Bg_ClearLayer(0);
        self->f78 = 0;
        self->f7a = 0;
        CWatergunMGMenu_PressButton(self, 4);
        Sound_Play(0x15e);
    }
    if (self->f7b != 0) {
        self->f7b = 0;
    }
}
