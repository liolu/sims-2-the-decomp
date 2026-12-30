/* compiler: 1.2/sp2p3  */
#include "game.h"
/* func_02040c1c from sims-2-the/src/auto/func_02040c1c.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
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
};
typedef struct {
    s32 v;
} W;
struct G {
    u8 pad[0x23c];
    s32 p;
    Vec3 v;
};
extern "C" {
extern s32 CScene_GetScripts(void *);
extern s32 CameraPath_GetPoint(s32, s32);
extern u8 CameraPath_GetPointCount(s32);
extern void Camera_StartPath(void *, s32, u8, W);
extern s32 ScriptGroup_GetActor(s32, u8);
extern G gCamera;
extern GameWorld *gWorld;

/* Script command 0x37: makes the camera follow room path p2 for p0 (u16), aiming at actor (p3,p4). */
void Script_OpPlayCameraPath(u8 *context, u8 *params) {
    s32 tmp;
    s32 path;
    s32 points;
    u8 pointCount;
    u8 pathIndex;
    u8 groupIndex;
    u8 actorIndex;
    W duration;

    pathIndex  = params[2];
    tmp        = CScene_GetScripts(gWorld->scene);
    path       = *(s32 *) (*(u8 **) (tmp + 4) + 0x34) + pathIndex * 8;
    duration.v = *(u16 *) params << 12;
    points     = CameraPath_GetPoint(path, 0);
    pointCount = CameraPath_GetPointCount(path);
    Camera_StartPath(&gCamera, points, pointCount, duration);
    groupIndex = params[3];
    actorIndex = params[4];
    if (groupIndex == 0xFF) {
        tmp = (s32) gWorld->player;
    } else {
        tmp = ScriptGroup_GetActor(*(s32 *) (*(u8 **) (context + 4) + 0x28) + (groupIndex * 8), actorIndex);
    }
    if (tmp == 0) {
        return;
    }
    gCamera.p = tmp + 0x78;
    gCamera.v = Vec3(Fx32(0), Fx32(0xB000), Fx32(0));
}
}
