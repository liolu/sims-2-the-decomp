/* compiler: 1.2/sp2p3  */
/* func_020ba100 from sims-2-the/src/auto/func_020ba100.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;
extern "C" s32 FX_Div(s32, s32);
struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
};
struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};
struct G {
    u8 pad0[0x68];
    Vec3 *target;
    u8 pad6c[0x23c - 0x6c];
    Vec3 *src;
    u8 pad240[0x264 - 0x240];
    s32 state;
    s32 prev;
    u8 pad26c[0x270 - 0x26c];
    Fx32 yoff;
    u8 pad274[0x298 - 0x274];
    Vec3 pos;
    Fx32 speed;
    u8 pad2a8[0x2b8 - 0x2a8];
    u8 b2b8;
    u8 b2b9;
    u8 b2ba;
    u8 b2bb;
};
extern "C" {
extern Fx32 Vec3_Length(const Vec3 *);
extern void Camera_OnStateChange(G *);

/* Moves the camera's look toward target target in frames frames (state 6); scriptLine = script line to run on
 * arrival. */
void Camera_StartLookTransition(G *g, Vec3 *target, Fx32 frames, u8 scriptLine) {
    g->b2b8   = 1;
    g->target = target;
    g->pos    = *g->src;
    g->pos.y += g->yoff;
    Vec3 dv  = g->pos - *g->target;
    g->speed = Vec3_Length(&dv) / frames;
    g->b2bb  = scriptLine;
    g->prev  = g->state;
    g->state = 6;
    Camera_OnStateChange(g);
}
}
