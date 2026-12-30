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
    void Copy(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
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
    u8 pad3[3];
    u8 anim[4];
};

struct Ent {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    u16 f18;
    u8 p1a[0xa];
    s32 f24;
    s32 f28;
};

struct Spot {
    Vec3 pos;
};

struct Mgr {
    u8 pad[0xf4];
    s32 cur;
};

struct O {
    Ent e[0x39];
    u8 pad[0xd06 - 0x39 * 0x2c];
    s16 guest;
};

struct MsgA {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 p21[3];
};

extern "C" {
extern Mgr *gWorld;
extern u8 gRoomMaxNpcs[];
extern s32 gFxZero;

void Npc_SpawnQuestActors(O *, s32);
s32 World_GetZoneCount(Mgr *, s32);
Spot *World_GetZone(Mgr *, s32, u8);
void Zone_GetRandomPoint(Spot *, Vec3 *);
s32 Random_GetRange(s32, s32);
u32 World_CountNpcs(Mgr *);
Thing *World_CreateNpc(Mgr *, s32);
void CFadeControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);
void CControllerManager_KillByType(void *, s32, s32);
void Npc_PlaceAtSpawnPoint(Thing *, s32, s32);
void World_PlaceOnGround(Mgr *, Thing *);

/* On entering room room, creates the quest actors, the defeated NPC in jail (+0xD06, room 14) then every NPC that
 * is there, within the gRoomMaxNpcs limit. */
void Npc_SpawnForRoom(O *table, s32 room) {
    Vec3 spawnPos;
    Vec3 startPos;
    s32 i;
    Ent *record;

    Npc_SpawnQuestActors(table, room);
    if (table->guest != 0x3f && room == 14) {
        s32 zoneCount = World_GetZoneCount(gWorld, 7);
        if (zoneCount > 0) {
            Thing *actor = World_CreateNpc(gWorld, table->guest);
            Spot *spot;
            if (actor != 0) {
                MsgA fadeParams;
                CFadeControllerParams_Ctor(&fadeParams);
                fadeParams.f1c = 0x1e;
                fadeParams.f20 = 1;
                Actor_PushController(actor, 0x46, &fadeParams, 0);
                Actor_PlayAnim(actor, 0, 1, 1, 0);
                ControllerParams_Dtor(&fadeParams);
            }
            spot         = World_GetZone(gWorld, 7, Random_GetRange(0, zoneCount - 1));
            spawnPos.x.v = 0;
            spawnPos.y.v = 0;
            spawnPos.z.v = 0;
            Zone_GetRandomPoint(spot, &spawnPos);
            if (spawnPos != actor->pos) {
                actor->pos   = spawnPos;
                actor->dirty = 1;
            }
            CControllerManager_KillByType(actor->anim, 0x2f, 1);
            Actor_PlayAnim(actor, 0x75, 1, 1, 0);
        }
    }
    record = table->e;
    for (i = 0; i < 0x39; record++, i++) {
        if (record->f10 == 3 || record->f10 == 5 || record->f10 == 10 || record->f10 == 1 || record->f10 == 2) {
            if (i == 13 && record->f4 == 13) {
                record->f4 = 7;
            }
            if (room == record->f4) {
                if (World_CountNpcs(gWorld) >= gRoomMaxNpcs[room]) {
                    return;
                }
                if (record->f24 == 0) {
                    Thing *actor = World_CreateNpc(gWorld, record->f18);
                    if (actor != 0) {
                        MsgA fadeParams;
                        CFadeControllerParams_Ctor(&fadeParams);
                        fadeParams.f1c = 0x1e;
                        fadeParams.f20 = 1;
                        Actor_PushController(actor, 0x46, &fadeParams, 0);
                        Actor_PlayAnim(actor, 0, 1, 1, 0);
                        ControllerParams_Dtor(&fadeParams);
                    }
                    startPos.x.v = gFxZero;
                    startPos.y.v = 0x199;
                    startPos.z.v = gFxZero;
                    if (startPos != actor->pos) {
                        actor->pos.Copy(startPos);
                        actor->dirty = 1;
                    }
                    Npc_PlaceAtSpawnPoint(actor, 1, -1);
                    World_PlaceOnGround(gWorld, actor);
                }
            }
        }
    }
}
}
