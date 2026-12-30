/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

struct Fx32 {
    s32 v;
};

struct Sub {
    virtual void f0();
};

struct Obj {
    u8 pad0[8];
    s32 f8;
    s32 fc;
    s32 f10;
    u8 pad14[0x24 - 0x14];
    Sub sub;
    u8 pad28[0x44 - 0x28];
    s32 f44;
    s32 f48;
    u8 f4c;
    u8 f4d;
    u16 f4e;
    u16 f50;
};

struct Actor {
    s32 x, y, z;
    u8 pad[0x64 - 0xc];
    u8 dirty;
};

struct Q {
    u8 pad[0x78];
    Actor actor;
};

struct G1 {
    u8 pad[0x6c];
    u8 f6c[0xf4 - 0x6c];
    s32 ff4;
    Q *q;
    s32 ffc;
};

struct G3 {
    volatile u32 flags;
    u8 pad4[0x18 - 4];
    u8 f18[0x44 - 0x18];
    s32 v44[3];
    u8 pad50[0x2164 - 0x50];
    s32 sa;
    s32 sb;
    u8 pad216c[0x2f78 - 0x216c];
    u8 f2f78;
};

struct Cam {
    u8 pad[0x27c];
    s32 f27c;
};

extern "C" {
extern G3 *gState;
extern G1 *gWorld;
extern Cam gCamera;
extern u8 *gRenderer;

void State_Reset(G3 *);
void Npc_AssignRooms(void *);
void Render3D_SetVramMode(u8 *, s32, s32);
void Bg_ShowLayer(s32);
void Hotel_CleanAllRooms(void *);
void Dust_ClearAllRooms(void *);
void Ick_ClearAll(void *);
void World_LoadRoom(G1 *, s32);
void World_PlaceOnGround(G1 *, Q *);
void CScene_PlaceAtEntrance(s32, Q *, s32);
void CAnimationControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void Actor_PushController(Q *, s32, void *, void *);
void Sanity_ResetAfterCollapse(void *);
void ControllerParams_Dtor(void *);
void Player_RestorePosition(void *, Q *);
void CFailureControllerParams_Ctor(void *);
void CMap_ResetCamera(Obj *, Actor *, s32);
void World_ResetZones(G1 *);
s32 CScene_GetScripts(s32);
void RoomScripts_SpawnStartGroups(s32);
void Waypoint_ResolveLinks(void *);
void RoomScripts_RunStartScripts(s32);
void Npc_SpawnForRoom(void *, s32);
void Dust_EnterRoom(void *, s32);
void Fire_EnterRoom(void *, s32);
void Ick_SpawnInRoom(void *, s32);
void Player_SpawnRoomPickups(void *, s32);
void CMap_UpdateAmbience(Obj *, s32);
void CHudDisplay_Init(void *);
s32 FX_Div(s32, s32);
void CMoodMeter_SetRatio(void *, Fx32, s32);
void CMap_PlayWardrobeExit(Obj *);
void Sound_Play(s32);

static inline int VNe(const s32 *a, s32 *s, const s32 *b) {
    s32 t0, t1, t2;
    if ((t0 = b[0], s[0] = t0, a[0] != t0) || (t1 = b[1], s[1] = t1, a[1] != t1) || (t2 = b[2], s[2] = t2, a[2] != t2)) {
        return 1;
    }
    return 0;
}

/* Opens the map: +8 = arrival mode (5 new game, 6 resume), +0xC = room, +0x10 = entrance; sets the camera for the
 * room, loads the room and places the player. */
void CMap_Start(Obj *self) {
    u8 locals[0x110];
    s32 roomId;
    Q *player;
    s32 st;
    s32 a;
    s32 b;
    s32 t;
    G3 *state;

    st     = self->f8;
    roomId = self->fc;
    if ((u32) (st - 5) <= 1) {
        if (st == 5) {
            State_Reset(gState);
        }
    } else {
        Npc_AssignRooms(((GameState *) gState)->npcs);
    }
    a = 1;
    if (roomId == 26 || roomId == 16 || roomId == 0 || roomId == 4) {
        a = 2;
    }
    if (roomId == 9 || roomId == 5 || roomId == 19 || roomId == 2 || roomId == 21) {
        *(s32 *) (locals + 0x0)  = 0x46000;
        *(s32 *) (locals + 0x1c) = 0x46000;
        gCamera.f27c             = 0x46000;
    } else if (roomId == 0 || roomId == 1 || roomId == 4 || roomId == 6 || roomId == 10 || roomId == 14 || roomId == 22 ||
               roomId == 23 || roomId == 25 || roomId == 27 || roomId == 29 || roomId == 30 || roomId == 31 || roomId == 13) {
        *(s32 *) (locals + 0x4)  = 0x2a000;
        *(s32 *) (locals + 0x20) = 0x2a000;
        gCamera.f27c             = 0x2a000;
    } else {
        *(s32 *) (locals + 0x8)  = 0x32000;
        *(s32 *) (locals + 0x24) = 0x32000;
        gCamera.f27c             = 0x32000;
    }
    b = 0x3000;
    switch (roomId) {
        case 21:
        case 28:
        case 31:
            b = 0x3000;
            break;
        case 0:
        case 1:
        case 9:
            b = 0x6000;
            break;
        case 15:
            b = 0x9000;
            break;
        case 12:
            b = 0x9000;
            break;
        case 2:
        case 3:
        case 5:
        case 6:
        case 8:
        case 10:
        case 11:
        case 13:
        case 14:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 24:
        case 25:
        case 26:
        case 27:
        case 29:
        case 30:
        case 32:
            b = 0x14000;
            break;
    }
    Render3D_SetVramMode(gRenderer, a, b);
    Bg_ShowLayer(0);
    *(volatile u16 *) 0x4000008 = (*(volatile u16 *) 0x4000008 & ~3) | 3;
    if (gState->flags & 0x100) {
        gState->flags &= ~0x100;
        Hotel_CleanAllRooms(((GameState *) gState)->hotel);
        Dust_ClearAllRooms((u8 *) gState + 0x4530);
        Ick_ClearAll((u8 *) gState + 0x45e4);
    }
    World_LoadRoom(gWorld, roomId);
    player = gWorld->q;
    if (self->f8 == 6) {
        s32 *savedPos = gState->v44;
        if (VNe(savedPos, (s32 *) (locals + 0x34), &player->actor.x)) {
            t                        = savedPos[0];
            *(s32 *) (locals + 0x40) = t;
            player->actor.x          = t;
            t                        = savedPos[1];
            *(s32 *) (locals + 0x44) = t;
            player->actor.y          = t;
            t                        = savedPos[2];
            *(s32 *) (locals + 0x48) = t;
            player->actor.z          = t;
            player->actor.dirty      = 1;
        }
        *(s32 *) (locals + 0x10)                                  = 0x4000;
        *(s32 *) (locals + 0x2c)                                  = 0x4000;
        t                                                         = player->actor.y + 0x4000;
        *(s32 *) (locals + 0xc)                                   = t;
        *(s32 *) (locals + 0x30)                                  = t;
        ((CFailureControllerParams *) (locals + 0xA0))->isFading  = player->actor.x;
        ((CFailureControllerParams *) (locals + 0xA0))->fadeAlpha = t;
        ((CFailureControllerParams *) (locals + 0xA0))->unk_24    = player->actor.z;
        if (VNe((s32 *) (locals + 0xbc), (s32 *) (locals + 0x4c), &player->actor.x)) {
            t                        = ((CFailureControllerParams *) (locals + 0xA0))->isFading;
            *(s32 *) (locals + 0x58) = t;
            player->actor.x          = t;
            t                        = ((CFailureControllerParams *) (locals + 0xA0))->fadeAlpha;
            *(s32 *) (locals + 0x5c) = t;
            player->actor.y          = t;
            t                        = ((CFailureControllerParams *) (locals + 0xA0))->unk_24;
            *(s32 *) (locals + 0x60) = t;
            player->actor.z          = t;
            player->actor.dirty      = 1;
        }
        World_PlaceOnGround(gWorld, player);
    } else {
        CScene_PlaceAtEntrance(gWorld->ffc, player, self->f10);
        World_PlaceOnGround(gWorld, player);
    }
    st = self->f8;
    if (st == 14) {
        CAnimationControllerParams_Ctor(locals + 0x64);
        CWaitForControllerParams_Ctor(locals + 0xc8);
        if (self->fc != 14) {
            ((CAnimationControllerParams *) (locals + 0x64))->animId = 0x6d;
            Actor_PushController(player, 3, locals + 0x64, 0);
            ((CWaitForControllerParams *) (locals + 0xC8))->duration = 0x1e;
            ((CWaitForControllerParams *) (locals + 0xC8))->waitAnim = 0x6c;
            Actor_PushController(player, 8, locals + 0xc8, 0);
        }
        Sanity_ResetAfterCollapse((u8 *) &((GameState *) gState)->sanity);
        ControllerParams_Dtor(locals + 0xc8);
        ControllerParams_Dtor(locals + 0x64);
    } else if (st == 15) {
        Player_RestorePosition(gState->f18, player);
    }
    if (self->fc == 10) {
        CFailureControllerParams_Ctor(locals + 0xa0);
        ((CFailureControllerParams *) (locals + 0xA0))->isRespawn = 1;
        ((CFailureControllerParams *) (locals + 0xA0))->cause     = 6;
        Actor_PushController(player, 0x33, locals + 0xa0, 0);
        ControllerParams_Dtor(locals + 0xa0);
    }
    CMap_ResetCamera(self, &player->actor, roomId);
    World_ResetZones(gWorld);
    RoomScripts_SpawnStartGroups(CScene_GetScripts(gWorld->ffc));
    Waypoint_ResolveLinks(gWorld->f6c);
    RoomScripts_RunStartScripts(CScene_GetScripts(gWorld->ffc));
    state = gState;
    if (state->f2f78 != 0) {
        Npc_SpawnForRoom((u8 *) state + 0x21dc, self->fc);
    }
    Dust_EnterRoom((u8 *) gState + 0x4530, gWorld->ff4);
    Fire_EnterRoom((u8 *) gState + 0x4620, gWorld->ff4);
    Ick_SpawnInRoom((u8 *) gState + 0x45e4, gWorld->ff4);
    Player_SpawnRoomPickups(gState->f18, gWorld->ff4);
    self->f4d = 1;
    self->f44 = -1;
    self->f48 = -1;
    self->f4e = 0x2a0;
    self->f50 = 0x2a0;
    CMap_UpdateAmbience(self, 1);
    self->f4c = 1;
    CHudDisplay_Init(&self->sub);
    t                        = gState->sb;
    *(s32 *) (locals + 0x18) = t;
    *(s32 *) (locals + 0x28) = t;
    *(s32 *) (locals + 0x14) = FX_Div(gState->sa, t);
    CMoodMeter_SetRatio(&self->sub, *(Fx32 *) (locals + 0x14), 0);
    self->sub.f0();
    if ((u32) (self->f8 - 16) <= 1) {
        CMap_PlayWardrobeExit(self);
    }
    if (gState->flags & 0x80000) {
        Sound_Play(0x4e);
        gState->flags &= ~0x80000;
    }
}
}
