/* compiler: 1.2/sp2p3  */
/* func_0204b594 from sims-2-the/src/auto/func_0204b594.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;
struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};
struct Range {
    u8 pad[0x2C];
    s32 min;
    s32 max;
    s32 r;
};
struct Obj {
    Fx32 x0;
    Fx32 x4;
    Fx32 x8;
    Fx32 xc;
    u8 pad10[4];
    Fx32 x14;
    u8 pad18[0x28 - 0x18];
    Fx32 x28;
    u8 pad2c[4];
    Fx32 x30;
    Fx32 x34;
    u8 pad38[8];
    Range *x40;
};
struct Global {
    u8 pad[0x10];
    Fx32 x10;
};
extern "C" {
extern Global gCamera;
extern s32 Random_GetRangeFast(s32, s32);
}

/* Advances a rising particle by one frame according to its speed and lifetime. */
extern "C" s32 Particle_StepRising(Obj *particle) {
    if (particle->x34 == Fx32(0)) {
        particle->x34 = Fx32(-Random_GetRangeFast(particle->x40->min, particle->x40->max));
        particle->xc  = Fx32(Random_GetRangeFast(-particle->x40->r, particle->x40->r));
        particle->x14 = Fx32(Random_GetRangeFast(-particle->x40->r, particle->x40->r));
    }
    particle->x4 -= particle->x34;
    particle->x0 -= particle->xc;
    particle->x8 -= particle->x14;
    particle->x30 -= Fx32(0x1000);
    particle->x28 = gCamera.x10;
    return (particle->x30.v >> 12) <= 0;
}
