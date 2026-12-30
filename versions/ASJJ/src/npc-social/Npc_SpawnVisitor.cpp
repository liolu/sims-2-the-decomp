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

struct Mgr {
    u8 pad[0xf4];
    s32 cur;
};

struct O {
    Ent e[0x39];
    u8 pad[0xd04 - 0x39 * 0x2c];
    u8 cnt;
};

struct MsgA {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 p21[3];
};

extern "C" {
s32 Random_GetRange(s32, s32);
s32 Hotel_IsRoomBuilt(u8 *, s32);
u32 World_CountNpcs(Mgr *);
Thing *World_CreateNpc(Mgr *, u16);
void CFadeControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);
void Npc_PlaceAtSpawnPoint(Thing *, s32, s32);
void World_PlaceOnGround(Mgr *, Thing *);
extern GameState *gState;
extern s32 data_0211fcc4[];
extern Mgr *gWorld;
extern u8 gRoomMaxNpcs[];
extern s32 gFxZero;

/* Randomly brings an NPC of state 0 as a visitor (state 10) into a public room 1, 4, 16, 24, 26 or 31; five at
 * most, before 11 pm. */
void Npc_SpawnVisitor(O *table) {
    Vec3 startPos;
    MsgA fadeParams;
    s16 tries;
    u16 i;
    s32 roomId;
    Thing *actor;
    s32 *roomPtr;
    if ((u8) Random_GetRange(0, 1000) >= 20) {
        return;
    }
    i     = Random_GetRange(0, 0x38);
    tries = 30;
    while (table->e[i].f10 != 0) {
        i = Random_GetRange(0, 0x38);
        tries--;
        if (tries <= 0) {
            return;
        }
    }
    if (*(u32 *) gState->time >= 0x17) {
        return;
    }
    if (table->cnt >= 5) {
        return;
    }
    table->cnt++;
    ((Ent *) ((s32) table + i * 0x2c))->f10 = 10;
    ((Ent *) ((u8 *) table + i * 0x2c))->f4 = data_0211fcc4[Random_GetRange(0, 5)];
    roomPtr                                 = (s32 *) ((u8 *) &table->e[0].f4 + i * 0x2c);
    if (Hotel_IsRoomBuilt(gState->hotel, *roomPtr) == 0) {
        do {
            table->e[i].f4 = data_0211fcc4[Random_GetRange(0, 5)];
        } while (Hotel_IsRoomBuilt(gState->hotel, table->e[i].f4) == 0);
    }
    roomId = gWorld->cur;
    if (roomId != *roomPtr) {
        return;
    }
    if (table->e[i].f24 != 0) {
        return;
    }
    if (World_CountNpcs(gWorld) >= gRoomMaxNpcs[roomId]) {
        return;
    }
    actor = World_CreateNpc(gWorld, i);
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
    Npc_PlaceAtSpawnPoint(actor, 0, 0);
    World_PlaceOnGround(gWorld, actor);
}
}
