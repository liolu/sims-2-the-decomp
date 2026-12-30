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

struct V3 {
    s32 x, y, z;
};

struct Obj {
    V3 a;
    V3 b;
    V3 c;
    u8 d[0x40];
    u8 f64;
    u8 pad65[3];
    s32 f68;
    s32 pad6c;
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7c;
    s32 f80;
    s32 f84;
    u8 f88[0x238 - 0x88];
    s32 f238, f23c, f240, f244, f248, f24c, f250, f254, f258, f25c, f260;
    s32 f264;
    s32 f268;
    s32 f26c, f270, f274, f278, f27c, f280, f284;
    s32 f288, f28c, f290;
    s32 pad294;
    s32 f298, f29c, f2a0;
    s32 pad2a4[3];
    s32 f2b0, f2b4;
    u8 f2b8, f2b9, f2ba, f2bb;
    s32 pad2bc;
    s32 f2c0;
};

extern "C" {
extern V3 gVec3ZeroA;
extern V3 gVec3One;
void Vec3_CopyCtor(void *, void *);
void Rot3_CopyCtor(void *, void *);
void Mtx_CtorEmpty(void *);
void View3D_Ctor(void *);
s64 _ll_sdiv(s64, s64);

/* Builds the camera: state 3, distance 42 (limits 30 to 70), height 16, looks 9 above the target, zoom step 1,
 * rotation step 5 degrees. */
Obj *Camera_Ctor(Obj *camera) {
    V3 t;
    Fx32 a;
    s32 k;
    t.x = 0;
    t.y = 0;
    t.z = 0x64000;
    Vec3_CopyCtor(&camera->a, &t);
    Rot3_CopyCtor(&camera->b, &gVec3ZeroA);
    Vec3_CopyCtor(&camera->c, &gVec3One);
    Mtx_CtorEmpty(camera->d);
    k           = 0x3243;
    camera->f64 = 1;
    camera->f68 = 0;
    a           = Fx32(0x2d000);
    camera->f70 = _ll_sdiv((s64) a.v * k, 0xb4000);
    camera->f74 = 0x800;
    camera->f78 = 0x5dc000;
    camera->f7c = 0;
    camera->f80 = 0;
    camera->f84 = 0;
    View3D_Ctor(camera->f88);
    camera->f238 = 0;
    camera->f23c = 0;
    camera->f240 = 0;
    camera->f244 = 0;
    camera->f248 = 0;
    camera->f24c = 0;
    camera->f250 = 0;
    camera->f254 = 0;
    camera->f258 = 0;
    camera->f25c = 0;
    camera->f260 = 0;
    camera->f268 = camera->f264 = 3;
    camera->f26c                = 0x2a000;
    camera->f270                = 0x9000;
    camera->f274                = 0x10000;
    camera->f278                = 0x1e000;
    camera->f27c                = 0x46000;
    camera->f280                = 0x1000;
    camera->f284                = 0x5000;
    camera->f288                = 0;
    camera->f28c                = 0;
    camera->f290                = 0;
    camera->f298                = 0;
    camera->f29c                = 0;
    camera->f2a0                = 0;
    camera->f2b0                = 0;
    camera->f2b4                = 0;
    camera->f2b8                = 0;
    camera->f2b9                = 0;
    camera->f2ba                = 0;
    camera->f2bb                = 0;
    camera->f2c0                = -1;
    return camera;
}
}
