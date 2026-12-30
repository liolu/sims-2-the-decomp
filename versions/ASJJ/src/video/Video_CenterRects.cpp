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
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
};

struct Obj {
    u8 pad[0x20];
    s32 w;
    s32 h;
    Vec3 a;
    Vec3 b;
    Vec3 c;
};

/* Centers the source and destination rectangles of the video in the 256 x 192 pixel screen. */
extern "C" void Video_CenterRects(Obj *player) {
    s32 marginX = 0x100 - player->w;
    if (marginX < 0) {
        player->a.x = Fx32(-(marginX / 2) << 12);
        player->b   = Vec3(0, 0, 0);
        player->c.x = Fx32(0x100000);
    } else {
        player->a.x = Fx32(0);
        player->b.x = Fx32((marginX / 2 & ~3) << 12);
        player->c.x = Fx32(player->w << 12);
    }
    s32 marginY = 0xc0 - player->h;
    if (marginY < 0) {
        player->a.y = Fx32(-(marginY / 2) << 12);
        player->b.y = Fx32(0);
        player->c.y = Fx32(0x100000);
    } else {
        player->a   = Vec3(0, 0, 0);
        player->b.y = Fx32((marginY / 2 & ~3) << 12);
        player->c.y = Fx32(player->h << 12);
    }
}
