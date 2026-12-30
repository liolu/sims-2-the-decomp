/* compiler: 1.2/sp2p3  */
/* func_020be1f8 from sims-2-the/src/auto/func_020be1f8.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;
typedef long long s64;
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
struct Obj {
    s32 f0, f4, f8, fC, f10, f14, f18;
    s32 f1c;
    s32 f20, f24, f28, f2c;
    u8 pad30[0x170 - 0x30];
    s32 f170;
    s32 f174;
    s32 f178, f17c, f180, f184, f188, f18c, f190, f194, f198;
    s32 f19c;
    u8 pad1a0[8];
    s32 f1a8;
    u8 f1ac;
};
extern "C" {
extern s32 data_02134b9c;
extern s32 data_02134b98;
extern s32 data_02134ba4;
extern s32 data_02134ba0;
extern s64 _ll_sdiv(s64, s64);
extern s32 FX_Div(s32, s32);
extern void MTX_Identity44_(void *);

/* Builds a 3D view: vertical field of view 45 degrees, near plane 1, far plane 10000, everything marked for
 * recompute. */
Obj *View3D_Ctor(Obj *view) {
    Fx32 a, b;
    s32 k      = 0x3243;
    view->f0   = 0;
    view->f4   = 0;
    view->f8   = 0;
    view->fC   = 0;
    view->f10  = 0;
    view->f14  = 0;
    view->f18  = 0;
    view->f1c  = 0x1000;
    view->f20  = 0;
    view->f24  = 0;
    view->f28  = 0;
    view->f2c  = 0;
    view->f170 = 0x1000;
    view->f174 = 0x2710000;
    a          = Fx32(0x2d000);
    view->f178 = _ll_sdiv((s64) a.v * k, 0xb4000);
    view->f17c = 0;
    view->f184 = 0;
    view->f188 = 0;
    view->f18c = 0;
    view->f190 = 0;
    view->f194 = 0;
    view->f198 = 0;
    b          = Fx32(0xc0000);
    view->f19c = FX_Div(0x100000, b.v);
    view->f1a8 = 0;
    view->f1ac = 0;
    MTX_Identity44_((u8 *) view + 0x30);
    s32 p      = data_02134b9c;
    s32 q      = data_02134b98;
    s32 r      = data_02134ba4;
    s32 t      = data_02134ba0;
    view->f184 = t;
    view->f188 = p;
    view->f18c = q;
    view->f190 = r;
    view->f180 = -1;
    return view;
}
}
