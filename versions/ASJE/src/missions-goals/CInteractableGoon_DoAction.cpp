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
};

struct Money {
    s32 cur;
    s32 gain;
    s32 loss;
    u8 flag;
    void Add(s32 d) {
        cur += d;
        if (cur > 0xF423F) {
            cur = 0xF423F;
        } else if (cur < 0) {
            cur = 0;
        }
        if (d > 0) {
            flag = 1;
            gain += d;
            if (gain > 0xF423F || gain < 0) {
                gain = 0xF423F;
            }
        } else {
            loss -= d;
            if (loss > 0xF423F || loss < 0) {
                loss = 0xF423F;
            }
        }
    }
};

struct Slot {
    u8 pad[8];
    s32 f8;
    s32 fc;
    u8 pad10[0x2c - 0x10];
};

struct Obj {
    u8 pad0[0xa];
    u16 id;
    u8 pad1[0xe0 - 0xc];
    u8 flags[8];
};

struct Handler {
    u8 pad[4];
    Obj *obj;
    s32 n;
    s32 cur;
    u8 buf[1];
};

struct World;

struct Spot {
    u8 pad[0x19];
    u8 dir;
    u8 arg;
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    u8 rest[0x34 - 0x1c];
};

struct Msg1e {
    u8 raw[0x1c];
};

extern "C" {
extern GameState *gState;
extern World *gWorld;
extern s32 gScreen;
void CControllerManager_KillByType(void *, s32, s32);
void Npc_CountKidnapperDefeated(u8 *);
void IInteractable_RemoveAction(Handler *, s32);
s32 World_GetZoneCount(World *, s32);
Spot *World_GetZone(World *, s32, u8);
void Zone_GetRandomPoint(Spot *, Vec3 *);
s32 Random_GetRange(s32, s32);
s32 Hotel_IsRoomBuilt(u8 *, s32);
s32 Room_IsPublic(u8 *, s32);
void CWaypointControllerParams_Ctor(Msg1b *);
void CKillControllerParams_Ctor(Msg1e *);
void Actor_PushController(Obj *, s32, void *, void *);
void Actor_PlayAnim(Obj *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);

/* Action 0x4F "Payoff": pays the goon 1500, resolves kidnapping quest 0x87C, then the goon leaves the room through
 * a random exit. */
s32 CInteractableGoon_DoAction(Handler *self, s32 slot) {
    if (self->buf[slot] == 0x4f) {
        Money *wallet = (Money *) &gState->money;
        if (wallet->cur >= 1500) {
            s32 zoneCount;
            wallet->Add(-1500);
            Npc_CountKidnapperDefeated(gState->npcs);
            IInteractable_RemoveAction(self, 0x4f);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            zoneCount = World_GetZoneCount(gWorld, 0x12);
            Vec3 v(0, 0, 0);
            if (zoneCount > 0) {
                Spot *spot = World_GetZone(gWorld, 0x12, Random_GetRange(0, (u8) (zoneCount - 1)));
                Zone_GetRandomPoint(spot, &v);
                if (Hotel_IsRoomBuilt(gState->hotel, spot->dir) != 0 && Room_IsPublic(gState->npcs, spot->dir) != 0) {
                    ((Slot *) gState->npcs)[self->obj->id].f8 = spot->dir;
                    ((Slot *) gState->npcs)[self->obj->id].fc = spot->arg;
                }
            }
            Msg1b moveParams;
            Msg1e killParams;
            CWaypointControllerParams_Ctor(&moveParams);
            moveParams.pos = v;
            CKillControllerParams_Ctor(&killParams);
            CControllerManager_KillByType(self->obj->flags, 8, 1);
            Actor_PushController(self->obj, 0x1e, &killParams, 0);
            Actor_PlayAnim(self->obj, 0, 1, 1, 0);
            Actor_PushController(self->obj, 0x1b, &moveParams, 0);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            ControllerParams_Dtor(&killParams);
            ControllerParams_Dtor(&moveParams);
            return 4;
        }
    }
    return 0;
}
}
