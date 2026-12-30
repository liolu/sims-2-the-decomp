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
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

struct Sub {
    u8 pad[0xc0];
};

struct Obj {
    Vec3 pos;
    s32 a0, a1, a2, a3;
    Fx32 f1c;
    Fx32 f20;
    u16 ids[2];
    s32 f28;
    Fx32 f2c, f30, f34, f38, f3c, f40;
    s32 f44;
    Sub subs[2];
    s32 f1c8;
    u8 n;
};

extern "C" {
void __cxa_vec_ctor(void *p, s32 n, s32 size, void *ctor, void *dtor);
void ModelAnim_Load(void *s, s32 id, s32 a, s32 b);
void Particle_RegisterEmitter(Obj *o);
void ModelAnim_Dtor(void);
void ModelAnim_Ctor(void);

/* Common emitter constructor: position +0, rate +0x1C, lifetime +0x20, duration +0x44 (-1 = endless), textures
 * +0x48. */
Obj *Particle_EmitterCtor(Obj *emitter, Fx32 period, s32 step, const Vec3 *startPos, Fx32 life, u16 *ids, u32 count) {
    u8 i;
    emitter->pos = *startPos;
    emitter->a0  = 0;
    emitter->a1  = 0;
    emitter->a2  = 0;
    emitter->a3  = 0;
    emitter->f1c = period;
    emitter->f20 = life;
    emitter->f28 = step;
    __cxa_vec_ctor(emitter->subs, 2, 0xc0, (void *) ModelAnim_Ctor, (void *) ModelAnim_Dtor);
    emitter->n = count;
    for (i = 0; i < count; i++) {
        emitter->ids[i] = ids[i];
        ModelAnim_Load(&emitter->subs[i], emitter->ids[i], 0, 0);
    }
    emitter->f20 = Fx32(0x1e000);
    emitter->f2c = Fx32(0x60);
    emitter->f30 = Fx32(0x40);
    emitter->f34 = Fx32(0x10);
    emitter->f38 = Fx32(0x1000);
    emitter->f3c = Fx32(0x1000);
    emitter->f40 = Fx32(0x1000);
    emitter->f44 = -1;
    Particle_RegisterEmitter(emitter);
    return emitter;
}
}
