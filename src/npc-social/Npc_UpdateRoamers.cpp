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

struct Slot {
    u8 p0[0xa3c];
    u16 f3c;
    u16 f3e;
    u8 f40;
    u8 f41;
    u8 p42[0xa];
};

struct Mgr {
    u8 pad[0xf4];
    s32 cur;
};

struct O {
    Ent e[0x39];
    u8 pad[0xa00 - 0x39 * 0x2c];
    Slot slot[10];
};

struct MsgA {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 p21[3];
};

extern "C" {
s32 Random_GetRange(s32, s32);
void Npc_ChooseDestination(O *, s32);
u32 World_CountNpcs(Mgr *);
Thing *World_CreateNpc(Mgr *, u16);
void CFadeControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);
void Npc_PlaceAtSpawnPoint(Thing *, s32, s32);
void World_PlaceOnGround(Mgr *, Thing *);
extern Mgr *gWorld;
extern u8 gRoomMaxNpcs[];
extern s32 gFxZero;

/* From time to time (3 chances in 1001 per frame), changes the room of absent NPCs and brings in those coming to
 * the current room, if it is not full. */
void Npc_UpdateRoamers(O *table) {
    Vec3 startPos;
    MsgA fadeParams;
    s32 i;
    s32 isRenting;
    u8 k;
    s32 roomId;
    Ent *record;
    Thing *actor;

    if ((u16) Random_GetRange(0, 1000) > 2) {
        return;
    }
    record = table->e;
    for (i = 0; i < 0x39; record++, i++) {
        if ((record->f10 == 3 || record->f10 == 5 || record->f10 == 10) && record->f24 == 0) {
            isRenting = 0;
            for (k = 0; k < 10; k++) {
                Slot *rental = (Slot *) ((u8 *) table + k * 0x4c);
                if (rental->f41 != 0 && rental->f40 != 0 && i == rental->f3c) {
                    record->f4 = rental->f3e;
                    isRenting  = 1;
                    break;
                }
            }
            if (isRenting == 0) {
                Npc_ChooseDestination(table, i);
                roomId = gWorld->cur;
                if (record->f4 == roomId) {
                    if (World_CountNpcs(gWorld) < gRoomMaxNpcs[roomId]) {
                        if (record->f24 == 0) {
                            actor = World_CreateNpc(gWorld, record->f18);
                            if (actor != 0) {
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
                                actor->pos   = startPos;
                                actor->dirty = 1;
                            }
                            Npc_PlaceAtSpawnPoint(actor, 0, -1);
                            World_PlaceOnGround(gWorld, actor);
                        }
                    } else {
                        record->f8 = record->f4;
                    }
                }
            }
        }
    }
}
}
