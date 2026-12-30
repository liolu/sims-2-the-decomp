/* compiler: 1.2/sp2p3  */
/* func_020824a4 from sims-2-the/src/auto/func_020824a4.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;
typedef unsigned long u32;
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

    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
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
extern void Room_FindFreeSpawnPoint(Vec3 *, s32, s32);
extern u32 World_FindNearestActor(u32, Thing *, u32, s32, Fx32, s32, s32);
extern void CActorMapExit_Open(void);
extern u32 gWorld;

/* Places NPC actor at a free spawn point; non-zero alreadyInside = already in the room, else it enters by the
 * closest door, which opens. */
void Npc_PlaceAtSpawnPoint(Thing *actor, s32 alreadyInside, s32 a2) {
    Vec3 spawnPos;
    spawnPos.x.v = 0;
    spawnPos.y.v = 0x5000;
    spawnPos.z.v = 0;
    Room_FindFreeSpawnPoint(&spawnPos, alreadyInside, a2);
    if (spawnPos != actor->pos) {
        actor->pos   = spawnPos;
        actor->dirty = 1;
    }
    if (alreadyInside != 0) {
        return;
    }
    if (World_FindNearestActor(gWorld, actor, 0xf, -1, 0x190000, -1, 0)) {
        CActorMapExit_Open();
    }
}
}
