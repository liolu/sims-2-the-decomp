/* compiler: 1.2/sp2p3 */
#include "game.h"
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
    s32 ToInt() const {
        return (v + 0x800) >> 12;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 a, s32 b) :
        x(a),
        y(b) {}
    Vec2 &operator=(const Vec2 &b) {
        x.v = b.x.v;
        y   = b.y;
        return *this;
    }
};

struct Spr {
    u8 pad[0x14];
    s32 flags;
    u8 pad2[0x50 - 0x18];
    Vec2 pos;
};

struct Obj {
    u8 pad[0x10];
    Spr *a;
    Spr *b;
    Spr *c;
};

struct Img {
    u8 pad[4];
    u16 id;
};

static inline void SetPrio(Spr *s, s32 n) {
    s->flags = (s->flags & ~0xF000) | ((n & 15) << 12);
}

extern "C" {
u8 *Mem_New(s32 a, s32 b, s32 c);
Spr *CActorSprite_CtorAlloc(u8 *p, u16 i);
void CActorSprite_SetResource(Spr *p, void *v);
void CActorSprite_SetFrame(Spr *p, u8 v);
Fx32 Player_GetAspirationProgress(u8 *p);
void Palette_LoadObjFile(u16 id, s32 a, s32 b);
extern GameState *gState;
extern u8 data_ov014_0214ade0[];
extern u8 data_ov014_0214ae18[];
extern u8 data_ov014_0214ae48[];
extern s32 data_ov014_0214adc4[];
extern Img *data_ov014_0214b05c[];
extern Img *data_ov014_0214b04c[];

/* Opens the aspiration page: aspiration icon (gState +0x70), progress gauge and level (gState +0x74), with their
 * palettes. */
void CScreenAspirations_Open(Obj *self) {
    s32 aspirationId;
    u8 *memory;
    s32 moodIndex;
    u16 paletteId;

    aspirationId = gState->aspiration;
    memory       = Mem_New(0x74, 0, 4);
    if (memory != NULL) {
        memory = (u8 *) CActorSprite_CtorAlloc(memory, 0);
    }
    self->a = (Spr *) memory;
    SetPrio(self->a, 1);
    CActorSprite_SetResource(self->a, data_ov014_0214ade0);
    CActorSprite_SetFrame(self->a, aspirationId);
    self->a->pos = Vec2(0x2c000, 0x2a000);
    memory       = Mem_New(0x74, 0, 4);
    if (memory != NULL) {
        memory = (u8 *) CActorSprite_CtorAlloc(memory, 0);
    }
    self->b = (Spr *) memory;
    SetPrio(self->b, 2);
    CActorSprite_SetResource(self->b, data_ov014_0214ae18);
    self->b->pos = Vec2(0x14000, 0x49000);
    if (gState->aspirationLevel < 3) {
        CActorSprite_SetFrame(self->b, (Player_GetAspirationProgress(gState->player) * Fx32(0x14000)).ToInt());
    } else {
        CActorSprite_SetFrame(self->b, 0x14);
    }
    memory = Mem_New(0x74, 0, 4);
    if (memory != NULL) {
        memory = (u8 *) CActorSprite_CtorAlloc(memory, 0);
    }
    self->c = (Spr *) memory;
    SetPrio(self->c, 3);
    CActorSprite_SetResource(self->c, data_ov014_0214ae48);
    self->c->pos = Vec2(0xad000, 0x45000);
    CActorSprite_SetFrame(self->c, gState->aspirationLevel);
    moodIndex = data_ov014_0214adc4[gState->aspirationLevel];
    paletteId = data_ov014_0214b05c[moodIndex]->id;
    Palette_LoadObjFile(data_ov014_0214b04c[moodIndex]->id, 0x20, 0x10);
    Palette_LoadObjFile(paletteId, 0x30, 0x10);
}
}
