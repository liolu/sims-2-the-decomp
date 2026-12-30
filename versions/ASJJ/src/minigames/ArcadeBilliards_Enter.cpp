/* compiler: 1.2/sp2p3 -pragma "opt_loop_invariants off" */
#include "m2c.h"

typedef unsigned long size_t;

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

struct Elem {
    Fx32 x, y, z, w;
    Fx32 s;
    u8 f;
    Elem() :
        x(0),
        y(0),
        z(0),
        w(0) {}
};

struct Mgr {
    u8 *owner;
    Elem e[7];
    u8 pad[2];
    u8 ae;
    u8 af;
    u8 pad2[4];
    s32 b4;
};

extern "C" {
extern Mgr *gArcadeBilliards;
extern u8 *gArcadeBilliardsImage;
extern u8 data_021256c8[];
extern u8 gBilliardsBallStart[][2];
void *Mem_New(size_t size, s32 a, s32 b);
void *Mem_NewArray(size_t size, s32 a, s32 b);
void Mem_Set(void *p, s32 v, s32 n);
void ModelRes_LoadPaletteData(u8 *p, s32 a, u8 *b, s32 c, s32 d, s32 e);
}

inline void *operator new(size_t size, s32 a, s32 b) {
    return Mem_New(size, a, b);
}
inline void *operator new[](size_t size, s32 a, s32 b) {
    return Mem_NewArray(size, a, b);
}

/* Starts the Billiards arcade machine on machine: allocates state and image, places 7 balls from table
 * gBilliardsBallStart and sets the starting bonus to 200. */
extern "C" void ArcadeBilliards_Enter(u8 *machine) {
    s32 i;
    Elem *ball;
    Fx32 x, y, z, w, s;

    gArcadeBilliards = new(3, 4) Mgr;
    Mem_Set(gArcadeBilliards, 0, sizeof(Mgr));
    gArcadeBilliardsImage = new(3, 4) u8[0x1000];
    Mem_Set(gArcadeBilliardsImage, 0, 0x1000);
    gArcadeBilliards->owner = machine;
    ModelRes_LoadPaletteData(gArcadeBilliards->owner + 0x1a4, 1, data_021256c8, 8, 0, 0);
    gArcadeBilliards->b4 = 200;
    gArcadeBilliards->ae = 0x40;
    gArcadeBilliards->af = 0x70;
    z.v                  = 0;
    w.v                  = 0;
    s.v                  = 0x8000;
    for (i = 0; i < 7; i++) {
        ball    = &gArcadeBilliards->e[i];
        x.v     = gBilliardsBallStart[i][0] << 12;
        ball->x = x;
        y.v     = gBilliardsBallStart[i][1] << 12;
        ball->y = y;
        ball->z = z;
        ball->w = w;
        ball->f = (s32) ((i == 0) ? (char *) 0 : (char *) 1);
        ball->s = s;
    }
}
