/* compiler: 1.2/sp2p3  */
#include "game.h"
/* func_02087b84 from sims-2-the/src/auto/func_02087b84.cpp (same code in another game of this workspace), reused by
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
struct Thing {
    u8 pad[0x78];
    Vec3 pos;
    u8 pad2[0xdc - 0x84];
    u8 dirty;
};
extern "C" {
extern s8 data_02121ff0[];
extern s8 data_02121ffc[];
extern s32 gState;
extern s32 gWorld;
extern s32 State_GetFlag(s32 a, s32 b);
extern s32 Mem_New(s32 a, s32 b, s32 c);
extern s32 CActorObject_CtorFromId(s32 a, s32 b);
extern void World_PlaceOnGround(s32 a, Thing *b);

/* During the first mission, creates the nuclear rods (0x17) not yet picked up: 4 in room 3, 3 in room 0x0D; flags
 * from 0x4D and 0x4A. */
void World_SpawnMissionRods(GameWorld *world) {
    s32 flagId;
    s32 rodCount;
    s8 *positions;
    s32 i;
    s32 t;

    positions = data_02121ff0;
    rodCount  = 3;
    flagId    = 0x4a;
    if (world->roomId == 3) {
        positions = data_02121ffc;
        rodCount  = 4;
        flagId    = 0x4d;
    }
    for (i = 0; i < rodCount; i++) {
        if (State_GetFlag(gState, flagId) == 0) {
            Thing *rod = (Thing *) Mem_New(0x214, 0, 4);
            if (rod != 0) {
                rod = (Thing *) CActorObject_CtorFromId((s32) rod, 0x17);
            }
            Vec3 p(positions[0] << 12, positions[1] << 12, positions[2] << 12);
            if (p != rod->pos) {
                rod->pos   = p;
                rod->dirty = 1;
            }
            World_PlaceOnGround(gWorld, rod);
        }
        positions += 3;
        flagId++;
    }
}
}
