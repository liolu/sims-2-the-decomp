/* compiler: 1.2/sp2p3 */
#include "m2c.h"
void Palette_QueueObjFile(u16, s32, s32);
void Palette_LoadObjFile(u16, s32, s32);
extern s32 gScreen;
extern s32 data_027e0004;
typedef struct Q {
    u8 pad[4];
    u16 x4;
    u8 x6;
} Q;
typedef struct Sub {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Sub;
typedef struct P {
    u8 pad0[4];
    u32 flags;
    u8 pad8[8];
    u32 pad10 : 13;
    u32 bit13 : 1;
    u32 pad10b : 18;
    u32 pad14 : 12;
    u32 pal : 4;
    u32 pad14b : 16;
    Sub sub;
    u8 pad1c[4];
    Q *q;
} P;

/* Binds to the sprite an 8-byte resource: tile file, cell file, palette (+4) and frame duration (+6). */
void CActorSprite_SetResource(P *self, Q *resource) {
    self->sub.b = resource->x6;
    if (self->q != resource) {
        self->q = resource;
        self->flags |= 0x80;
    }

    if (self->sub.d != 0 || (self->flags & 0x80)) {
        Sub *s;
        self->sub.d = 0;
        self->sub.a = self->sub.b;
        s           = &self->sub;
        if (s->c != s->d || (self->flags & 0x80)) {
            self->flags |= 0x80;
        }
    }

    self->flags &= ~0x400000;
    if (resource->x4 == 0xFFFF) {
        return;
    }
    if (data_027e0004 & (0x20 << gScreen)) {
        if (self->bit13 == 1) {
            Palette_LoadObjFile(resource->x4, 0, 0x100);
            return;
        }
        Palette_LoadObjFile(resource->x4, self->pal << 4, 0x10);
        return;
    }
    if (self->bit13 == 1) {
        Palette_QueueObjFile(resource->x4, 0, 0x100);
        return;
    }
    Palette_QueueObjFile(resource->x4, self->pal << 4, 0x10);
}
