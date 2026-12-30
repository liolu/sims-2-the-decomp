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
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

struct Cam;

extern "C" {
s64 _ll_sdiv(s64, s64);
void Camera_Update(Cam *);
extern Fx32 gAngleZero;
extern Cam gCamera;
}

struct Rot {
    Fx32 x, y, z;
    /* Angles in degrees, stored in radians (deg * pi / 180). */
    Rot(Fx32 yaw, Fx32 pitch) {
        x.v = _ll_sdiv((s64) pitch.v * 0x3243, 0xb4000);
        y.v = _ll_sdiv((s64) yaw.v * 0x3243, 0xb4000);
        z.v = gAngleZero.v;
    }
    Rot &operator=(const Rot &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

struct Cam {
    u8 pad0[0x238];
    Vec3 *target;
    Vec3 *follow;
    Vec3 offset;
    Vec3 startPos;
    Rot startRot;
};

/* Attaches the camera to the actor position target, with a 10 unit height offset and a tilted start view. */
extern "C" void Camera_FocusOnTarget(Vec3 *target) {
    Vec3 pos(0x2a000, 0x32000, -0x2a000);
    Fx32 pitch;
    Fx32 yaw;
    yaw.v   = 0x86000;
    pitch.v = -0x24000;
    Rot rot(yaw, pitch);
    Vec3 offset(0, 0xa000, 0);

    gCamera.follow   = target;
    gCamera.target   = target;
    gCamera.offset   = offset;
    gCamera.startPos = pos;
    gCamera.startRot = rot;
    Camera_Update(&gCamera);
}
