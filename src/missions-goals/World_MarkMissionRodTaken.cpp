/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    void SetX(Fx32 a) {
        x = a;
    }
    void SetZ(Fx32 a) {
        z = a;
    }
    void SetXZ(const Vec3 &p) {
        SetX(p.x);
        SetZ(p.z);
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Obj {
    u8 pad[0x78];
    Vec3 pos;
};

struct Mgr {
    u8 pad[0xf4];
    s32 mode;
};

// The position of the object on the ground plane, at the height of the tile.
static inline void Flatten(Vec3 &out, const Vec3 &pos, const Vec3 &tile) {
    out.y = tile.y;
    out.SetXZ(pos);
}

extern "C" {
extern s32 gFxZero;
extern s32 gState;
extern s8 data_0212212c[];
extern s8 data_02122138[];
s32 State_GetFlag(s32, s32);
void State_SetFlag(s32, s32, s32);

/* Sets the flag of the nuclear rod located at the position of object rod, so that it does not reappear. */
void World_MarkMissionRodTaken(Mgr *world, Obj *rod) {
    s32 id        = 0x4a;
    s32 n         = 3;
    s8 *positions = data_0212212c;
    s32 i;
    if (world->mode == 3) {
        positions = data_02122138;
        n         = 4;
        id        = 0x4d;
    }
    for (i = 0; i < n; i++, positions += 3, id++) {
        if (State_GetFlag(gState, id) == 0) {
            Vec3 tile;
            Vec3 flat;
            const Vec3 &pos = rod->pos;
            tile.x.v        = positions[0] << 12;
            tile.y.v        = gFxZero;
            tile.z.v        = positions[2] << 12;
            Flatten(flat, pos, tile);
            if (flat == tile) {
                State_SetFlag(gState, id, 1);
            }
        }
    }
}
}
