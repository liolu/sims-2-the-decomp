/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern "C" {
s32 FX_Div(s32, s32);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct VO {
    virtual void f0();
    virtual void f1();
};

struct Spr {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x10 - 0x8];
    u32 f10;
    u8 pad14[0x50 - 0x14];
    Fx32 x;
    Fx32 y;
    u8 pad58[0x64 - 0x58];
    Fx32 z;
};

struct Ent {
    Spr *obj;
    u8 pad4[8 - 4];
    Fx32 f8;
    u8 padc[0x14 - 0xc];
    Fx32 f14;
    u8 used;
    u8 pad19;
    u16 id;
};

struct Touch {
    u8 flags;
    u8 pad1[0x2a - 1];
    u16 x;
    u16 y;
};

struct Info {
    u8 pad[8];
    u16 f8;
};

struct Obj {
    u8 pad0[0x24];
    u8 f24;
    u8 f25;
    u16 cur;
    Ent ent[10];
    u16 x;
    u16 y;
    void *f144;
    void *f148;
    void *f14c;
    s32 f150;
    s32 f154;
    u8 f158;
    u8 f159;
    u8 pad15a[0x15e - 0x15a];
    u16 f15e;
    u16 f160;
    u8 f162;
    u8 f163;
    u8 f164;
    u8 pad165[0x168 - 0x165];
    s32 f168;
    Spr *f16c;
    u8 f170;
    u8 pad171[0x178 - 0x171];
    Spr *f178;
    s32 f17c;
    Spr *f180;
    u16 f184;
    u16 f186;
    s8 f188;
    u8 pad189[0x18c - 0x189];
    s32 f18c;
    u8 f190;
};

extern "C" {
s32 Sound_IsPlaying(s32);
s32 Sound_Play(s32);
void Input_ClearKeys(s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
s32 Npc_HasQuest(s32, s32, s32);
void Npc_CountVerminCaught(s32, s32, s32);
void CVacuumMGMenu_SpawnObject(Obj *);
void CActorSprite_SetScale(Spr *, Fx32, Fx32, s32);
void CVacuumMGMenu_AddDust(Obj *);
Info *ObjectDef_GetEntry(s32);
void CActorSprite_SetPriority(Spr *, s32);
void *CActorSprite_PlayAnimScript(void *, u16, s32);
void CVacuumMGMenu_ReleaseObject(Obj *, u16);
void CVacuumMGMenu_UpdateObjects(Obj *, u16, u16);
void CVacuumMGMenu_UpdateMicBlow(Obj *);
void CVacuumMGMenu_UpdateCollect(Obj *);
void Text_FormatNumber(s32, u8 *);
void Text_SetFirstString(u8 *);
s32 Text_GetString(s32);
void CActorSprite_SetText(s32, s32);
void Bg_ClearLayer(s32);
extern Touch *gStylus;
extern s32 gPad;
extern s32 gGame;
extern GameState *gState;
extern u16 data_ov017_0214c4ec[];
extern u16 data_ov017_0214c4a4;
}

static inline void Release(Obj *o, u8 i) {
    if (o->ent[i].used != 0) {
        o->ent[i].used = 0;
        if (o->ent[i].obj != 0) {
            if (o->ent[i].obj != 0) {
                ((VO *) o->ent[i].obj)->f1();
            }
        }
        o->ent[i].obj = 0;
    }
}

/* Vacuum minigame loop: exit, spawns up to 5 objects when +0x25 is set, objects dragged into the chute and their
 * reward (table data_ov017_0214c4ec), mic blow and earnings display. */
extern "C" void CVacuumMGMenu_Update(Obj *self) {
    u8 textBuffer[0x44];
    u16 x;
    u16 y;
    u8 i;
    Touch *stylus;

    x          = 0;
    self->f154 = self->f150;
    y          = x;
    if (self->f190 != 0 && Sound_IsPlaying(self->f18c) == 0) {
        self->f18c = Sound_Play(0x113);
        self->f190 = 0;
    }
    self->f159 = 0;
    stylus     = gStylus;
    if ((((u32) (stylus->flags << 27)) >> 31) != 0) {
        x       = stylus->x;
        y       = stylus->y;
        self->x = x;
        self->y = y;
        if (x > 0xe0 && x < 0x108 && y > 4 && y < 0x2c) {
            self->f178->f4 &= ~1;
            Input_ClearKeys(gPad);
            Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
            return;
        }
        self->f24 = 1;
    }
    if (self->f25 != 0) {
        if (Npc_HasQuest(((s32) gState) + 0x21dc, 0x86c, -1) != 0) {
            Sound_Play(0x4a);
        } else {
            Sound_Play(0x158);
        }
        for (i = 0; i < 5; i++) {
            CVacuumMGMenu_SpawnObject(self);
        }
    }
    stylus = gStylus;
    if ((((u32) (stylus->flags << 29)) >> 31) != 0) {
        x       = stylus->x;
        y       = stylus->y;
        self->x = x;
        self->y = y;
        if (self->f24 != 0 && self->cur != 10) {
            if (self->ent[self->cur].id > 0x188) {
                self->ent[self->cur].obj->x = Fx32(x << 12);
                self->ent[self->cur].obj->y = Fx32(y << 12);
                self->ent[self->cur].f14    = self->ent[self->cur].f8 / Fx32(0x3c000) + Fx32(0x199);
                CActorSprite_SetScale(self->ent[self->cur].obj, Fx32(0x1000), Fx32(0x1000), 0);
                self->ent[self->cur].obj->f10 = (self->ent[self->cur].obj->f10 & ~0x300) | 0x300;
            } else {
                Release(self, self->cur);
                if (self->ent[self->cur].obj != 0) {
                    ((VO *) self->ent[self->cur].obj)->f1();
                }
                self->ent[self->cur].obj = 0;
                CVacuumMGMenu_AddDust(self);
                self->cur = 10;
            }
        }
    } else {
        if (self->x > 0x6b && self->x < 0x93 && self->y > 0x85 && self->y < 0xc1 && self->cur != 10 && self->f162 == 0 &&
            self->f170 == 0) {
            self->f162 = 1;
            self->f164 = 1;
            if (self->ent[self->cur].id == 0x1a0) {
                self->f168 = 3;
                self->f160 = data_ov017_0214c4ec[self->ent[self->cur].id - 0x186];
                self->f184 = self->f160;
                self->f186 = 0x221;
            } else if (self->ent[self->cur].id == 0x18a && Npc_HasQuest(((s32) gState) + 0x21dc, 0x86c, -1) != 0) {
                Npc_CountVerminCaught(((s32) gState) + 0x21dc, 0x86c, -1);
                self->f184 = 0;
                self->f186 = 0x31d;
            } else if (self->ent[self->cur].id > 0x188) {
                self->f168 = 1;
                self->f160 = data_ov017_0214c4ec[self->ent[self->cur].id - 0x186];
                self->f184 = self->f160;
                self->f186 = ObjectDef_GetEntry(self->ent[self->cur].id)->f8;
            }
            if (self->f16c != 0) {
                if (self->f16c != 0) {
                    ((VO *) self->f16c)->f1();
                }
            }
            self->f15e    = self->ent[self->cur].id;
            self->f16c    = self->ent[self->cur].obj;
            self->f16c->x = Fx32(0x7f000);
            self->f16c->y = Fx32(0xa3000);
            self->f16c->z = Fx32(0x3000);
            CActorSprite_SetPriority(self->f16c, 3);
            self->ent[self->cur].obj = 0;
            Release(self, self->cur);
            self->cur = 10;
            self->f24 = 0;
            CActorSprite_PlayAnimScript(self->f148, data_ov017_0214c4a4, 0);
        }
        if (self->f24 != 0) {
            self->f24 = 0;
            if (self->cur != 10) {
                CVacuumMGMenu_ReleaseObject(self, self->cur);
                Sound_Play(0x164);
                self->cur = 10;
            }
        }
    }
    CVacuumMGMenu_UpdateObjects(self, x, y);
    CVacuumMGMenu_UpdateMicBlow(self);
    CVacuumMGMenu_UpdateCollect(self);
    if (self->f154 != self->f150) {
        Text_FormatNumber(self->f150, textBuffer);
        Text_SetFirstString(textBuffer);
        CActorSprite_SetText(self->f17c, Text_GetString(0x1c));
    }
    if (self->f188 <= 0) {
        return;
    }
    self->f188--;
    if (self->f188 > 0) {
        return;
    }
    Bg_ClearLayer(1);
    self->f180->f4 &= ~1;
}
