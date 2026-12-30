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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(Fx32 ax, Fx32 ay, Fx32 az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Rot3 {
    Fx32 x, y, z;
    Rot3() {}
    Rot3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Rot3 &operator=(const Rot3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator==(const Rot3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Thing {
    u8 pad[0x78];
    Vec3 pos;
    Rot3 rot;
    u8 pad2[0xdc - 0x90];
    u8 dirty;
};

struct Owner {
    u8 pad[0x3c];
    void *res;
};

extern "C" {
s16 **RoomScripts_FindEntrance(void *res, u16 id);

/* Places actor actor at entrance number id of the room: position and angle are read from the script file. */
void CScene_PlaceAtEntrance(Owner *self, Thing *actor, s32 id) {
    s16 **entrance = RoomScripts_FindEntrance(self->res, id);
    if (entrance == 0) {
        return;
    }
    Vec3 pos((*entrance)[0] << 12, (*entrance)[1] << 12, (*entrance)[2] << 12);
    if (pos != actor->pos) {
        actor->pos   = pos;
        actor->dirty = 1;
    }
    Fx32 angleX, angleY, angleZ;
    angleZ.v = (*entrance)[5];
    angleY.v = (*entrance)[4];
    angleX.v = (*entrance)[3];
    Rot3 ang(angleX, angleY, angleZ);
    Rot3 r(actor->rot.x, ang.x, actor->rot.z);
    if (r == actor->rot) {
        return;
    }
    actor->rot   = r;
    actor->dirty = 1;
}
}
