/* compiler: 1.2/sp2p3 */
#include "game.h"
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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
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
    Vec3 &operator+=(const Vec3 &b) {
        x.v += b.x.v;
        y += b.y;
        z += b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Obj {
    Vec3 pos;
    u8 pad0c[0x64 - 0xc];
    u8 dirty;
    u8 pad65[0x2a8 - 0x65];
    u16 count;
    u8 pad2aa[0x2ba - 0x2aa];
    u8 active;
    u8 b2bb;
    u8 b2bc;
    u8 pad2bd[3];
    s32 handle;
};

extern "C" {
extern GameWorld *gWorld;
s32 Random_GetUpToFast(s32 n);
void CScene_SpawnGroup(s32 a, s32 b);
void CScene_RunScript(s32 a, s32 b);
void Sound_Stop(s32 h);

/* Shakes the camera with random offsets each frame; at the end stops the sound, spawns group +0x2BC and runs
 * script line +0x2BB. */
void Camera_UpdateShake(Obj *camera) {
    if (camera->active == 0) {
        return;
    }
    if (camera->count != 0) {
        Vec3 newPos;
        newPos = camera->pos;
        Vec3 d(Random_GetUpToFast(0x7fff), Random_GetUpToFast(0x7fff), Random_GetUpToFast(0x7fff));
        newPos.x.v += d.x.v;
        newPos.y += d.y;
        newPos.z += d.z;
        if (newPos != camera->pos) {
            camera->pos   = newPos;
            camera->dirty = 1;
        }
        camera->count--;
    }
    if (camera->count == 0) {
        camera->active = 0;
        CScene_SpawnGroup((s32) gWorld->scene, camera->b2bc);
        CScene_RunScript((s32) gWorld->scene, camera->b2bb);
        Sound_Stop(camera->handle);
        camera->handle = -1;
    }
}
}
