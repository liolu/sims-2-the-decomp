/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void *Mem_New(u32 a, u32 b, u32 c);
void *Particle_ProjectileEmitterCtor(void *a, void *b, void *c, s32 d);

typedef struct {
    u16 a;
    u16 pad;
    u32 b;
    u32 c;
    u32 d;
} Cfg;

/* Creates effect 3: a projectile emitter, image 0x21D4, attached to the actor given by *args (+0x1D0); the water
 * gun of the room. */
void Particle_CreateProjectileEffect(void **slot, u32 *args) {
    Cfg cfg;
    void *emitter;
    cfg.b   = 0;
    cfg.c   = 0;
    cfg.d   = 0;
    cfg.a   = 0x21d4;
    emitter = Mem_New(0x1d8, 3, 4);
    if (emitter != 0) {
        emitter = Particle_ProjectileEmitterCtor(emitter, &cfg.b, &cfg, 1);
    }
    *slot                           = emitter;
    *(u32 *) ((u8 *) *slot + 0x1d0) = *args;
}
