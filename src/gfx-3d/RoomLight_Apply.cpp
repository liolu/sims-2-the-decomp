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
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

struct GXRgb {
    u16 r : 5;
    u16 g : 5;
    u16 b : 5;
    u16 a : 1;
};

struct GLight {
    Vec3 dir;
    u16 col;
    u16 pad;
};

struct G {
    u8 pad[0x1c0];
    GLight lights[4];
};

struct SLight {
    GXRgb col;
    u16 pad;
    Vec3 dir;
};

struct Set {
    u8 n;
    u8 p1;
    GXRgb amb;
    GXRgb f4;
    u16 p6;
    SLight lights[3];
};

struct Obj {
    u8 p0[8];
    Set sets[2];
};

extern "C" {
extern G *gRenderer;
extern Fx32 gFxZero;
void NNS_G3dGlbMaterialColorDiffAmb(u16, u16, s32);
void NNS_G3dGlbMaterialColorSpecEmi(u16, u16, s32);

/* Applies room lighting set setIndex (0 or 1) to the 3D renderer: light directions, colors and ambient; 2 = all
 * black with the emission color. */
void RoomLight_Apply(Obj *lighting, s32 setIndex) {
    s32 i;
    G *renderer;
    Set *lightSet;

    switch (setIndex) {
        case 0:
        case 1:
            lightSet = &lighting->sets[setIndex];
            if (lightSet->n == 0) {
                return;
            }
            for (i = 0; i < lighting->sets[setIndex].n; i++) {
                renderer                = gRenderer;
                renderer->lights[i].col = *(u16 *) &lighting->sets[setIndex].lights[i].col;
                renderer->lights[i].dir = lighting->sets[setIndex].lights[i].dir;
            }
            if (lightSet->n < 4) {
                GXRgb black;
                black.r = 0;
                black.g = 0;
                black.b = 0;
                black.a = 0;
                Vec3 d(gFxZero.v, gFxZero.v, 0xe66);
                for (i = lightSet->n; i < 4; i++) {
                    renderer                = gRenderer;
                    renderer->lights[i].col = *(u16 *) &black;
                    renderer->lights[i].dir = d;
                }
            }
            NNS_G3dGlbMaterialColorDiffAmb(0x7fff, *(u16 *) &lighting->sets[setIndex].amb, 0);
            break;
        case 2: {
            GXRgb black;
            black.r = 0;
            black.g = 0;
            black.b = 0;
            black.a = 0;
            Vec3 d(gFxZero.v, gFxZero.v, 0xe66);
            for (i = 0; i < 4; i++) {
                renderer                = gRenderer;
                renderer->lights[i].col = *(u16 *) &black;
                renderer->lights[i].dir = d;
            }
            NNS_G3dGlbMaterialColorDiffAmb(*(u16 *) &black, *(u16 *) &black, 0);
            NNS_G3dGlbMaterialColorSpecEmi(*(u16 *) &black, *(u16 *) &lighting->sets[1].f4, 0);
            break;
        }
    }
}
}
