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
    Vec3(s32 a, s32 b, s32 c) {
        x.v = a;
        y.v = b;
        z.v = c;
    }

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
    u8 unk_00[0x78];
    Vec3 pos;
    u8 unk_84[0xdc - 0x84];
    u8 dirty;
    u8 unk_dd[3];
    u8 unk_e0[4];
};

struct Ent {
    u8 unk_00[0x18];
    u16 f18;
    u8 unk_1a[0x12];
};

struct Slot {
    u8 unk_00[0xa38];
    s32 type;
    u16 f3c;
    u16 f3e;
    u8 f40;
    u8 f41;
    u8 unk_42[6];
    u16 f48;
    u8 unk_4a[2];
};

struct Mgr {
    u8 unk_00[0xf4];
    s32 cur;
    Thing *player;
};

struct O {
    Ent e[0x39];
};

struct G {
    u32 flags;
    u8 unk_04[0x14];
    u8 unk_18[0x2f60];
    u8 b2f78;
};

struct MsgA {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 p21[3];
};

extern "C" {
void CControllerManager_KillByType(void *, s32, s32);
void Actor_PlayAnim(Thing *, s32, s32, s32, s32);
void Actor_PushController(Thing *, s32, MsgA *, s32);
Thing *CActorObject_CtorFromId(Thing *, s32);
void ControllerParams_Dtor(MsgA *);
void CFadeControllerParams_Ctor(MsgA *);
Thing *Mem_New(s32, s32, s32);
s32 Random_GetRange(s32, s32);
s32 State_GetFlag(G *, s32);
void Npc_PlaceAtSpawnPoint(Thing *, s32, s32);
s32 Pocket_FindItem(void *, u16);
void World_PlaceOnGround(Mgr *, Thing *);
Thing *World_CreateNpc(Mgr *, s32);
void Zone_GetRandomPoint(s32, Vec3 *);
s32 World_GetZoneCount(Mgr *, s32);
s32 World_GetZone(Mgr *, s32, u8);
extern Mgr *gWorld;
extern G *gState;
extern s32 gFxZero;

static inline void Anim(Thing *t) {
    MsgA m;
    CFadeControllerParams_Ctor(&m);
    m.f1c = 0x1e;
    m.f20 = 1;
    Actor_PushController(t, 0x46, &m, 0);
    Actor_PlayAnim(t, 0, 1, 1, 0);
    ControllerParams_Dtor(&m);
}

static inline void SetPos(Thing *t, const Vec3 &p) {
    if (p != t->pos) {
        t->pos   = p;
        t->dirty = 1;
    }
}

/* Creates in room roomIndex the actors of the ten quests: victims and kidnappers, aliens, ghost, weeds (0x105),
 * enemy gangs, lost phone (0xFD) or stolen item. */
void Npc_SpawnQuestActors(O *npcList, s32 roomIndex) {
    u8 slot;
    u8 j;
    s32 zoneCount;
    s32 zone;
    Thing *victim;
    Thing *spawned;
    Slot *quest;

    for (slot = 0; slot < 10; slot++) {
        quest = (Slot *) ((u8 *) npcList + slot * 0x4c);
        if (quest->f41 == 0) {
            continue;
        }
        if (quest->f40 != 0 && roomIndex == quest->f3e) {
            victim = World_CreateNpc(gWorld, npcList->e[quest->f3c].f18);
            if (victim != 0) {
                Anim(victim);
            }
            SetPos(victim, Vec3(gFxZero, 0x199, gFxZero));
            Npc_PlaceAtSpawnPoint(victim, 1, -1);
            if (quest->type == 0x877 || quest->type == 0x8b5) {
                CControllerManager_KillByType(victim->unk_e0, 5, 1);
                Actor_PlayAnim(victim, 0x13, 1, 1, 0);
                zoneCount = World_GetZoneCount(gWorld, 4);
                if (zoneCount > 0) {
                    Vec3 q;
                    zone  = World_GetZone(gWorld, 4, Random_GetRange(0, zoneCount - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    Zone_GetRandomPoint(zone, &q);
                    SetPos(victim, q);
                    for (j = 0; j < quest->f48; j++) {
                        spawned = World_CreateNpc(gWorld, j + 0x20);
                        if (spawned != 0) {
                            Anim(spawned);
                        }
                        Zone_GetRandomPoint(zone, &q);
                        SetPos(spawned, q);
                        World_PlaceOnGround(gWorld, spawned);
                    }
                }
            } else if (quest->type == 0x87c) {
                CControllerManager_KillByType(victim->unk_e0, 5, 1);
                Actor_PlayAnim(victim, 0x13, 1, 1, 0);
                zoneCount = World_GetZoneCount(gWorld, 6);
                if (zoneCount > 0) {
                    Vec3 q;
                    zone  = World_GetZone(gWorld, 6, Random_GetRange(0, zoneCount - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    Zone_GetRandomPoint(zone, &q);
                    SetPos(victim, q);
                    for (j = 0; j < quest->f48; j++) {
                        spawned = World_CreateNpc(gWorld, j + 0x18);
                        if (spawned != 0) {
                            Anim(spawned);
                        }
                        if ((gState->flags & 0x20) == 0) {
                            CControllerManager_KillByType(spawned->unk_e0, 0x2f, 1);
                            Actor_PlayAnim(spawned, 0x75, 1, 1, 0);
                        }
                        Zone_GetRandomPoint(zone, &q);
                        SetPos(spawned, q);
                        World_PlaceOnGround(gWorld, spawned);
                    }
                }
            } else if (quest->type == 0x89c) {
                CControllerManager_KillByType(victim->unk_e0, 5, 1);
                Actor_PlayAnim(victim, 0x13, 1, 1, 0);
                zoneCount = World_GetZoneCount(gWorld, 7);
                if (zoneCount > 0) {
                    Vec3 q;
                    zone  = World_GetZone(gWorld, 7, Random_GetRange(0, zoneCount - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    Zone_GetRandomPoint(zone, &q);
                    SetPos(victim, q);
                }
            } else if (quest->type == 0x8b8) {
                CControllerManager_KillByType(victim->unk_e0, 5, 1);
                Actor_PlayAnim(victim, 0xee, 1, 1, 0);
                zoneCount = World_GetZoneCount(gWorld, 8);
                if (zoneCount > 0) {
                    Vec3 q;
                    zone  = World_GetZone(gWorld, 8, Random_GetRange(0, zoneCount - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    Zone_GetRandomPoint(zone, &q);
                    SetPos(victim, q);
                }
            } else if (quest->type == 0x863) {
                zoneCount = World_GetZoneCount(gWorld, 6);
                if (zoneCount > 0) {
                    Vec3 q;
                    zone  = World_GetZone(gWorld, 6, Random_GetRange(0, zoneCount - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    Zone_GetRandomPoint(zone, &q);
                    SetPos(victim, q);
                    spawned = World_CreateNpc(gWorld, 0x37);
                    if (spawned != 0) {
                        Anim(spawned);
                    }
                    Zone_GetRandomPoint(zone, &q);
                    SetPos(spawned, q);
                    World_PlaceOnGround(gWorld, spawned);
                }
            }
            World_PlaceOnGround(gWorld, victim);
        } else if (roomIndex == quest->f3e) {
            if (quest->type == 0x869) {
                zoneCount = World_GetZoneCount(gWorld, 9);
                if (zoneCount > 0) {
                    Vec3 q;
                    zone  = World_GetZone(gWorld, 9, Random_GetRange(0, zoneCount - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    for (j = 0; j < quest->f48; j++) {
                        spawned = Mem_New(0x214, 3, 4);
                        if (spawned != 0) {
                            spawned = CActorObject_CtorFromId(spawned, 0x105);
                        }
                        SetPos(spawned, gWorld->player->pos);
                        Zone_GetRandomPoint(zone, &q);
                        SetPos(spawned, q);
                        World_PlaceOnGround(gWorld, spawned);
                    }
                }
            } else if (quest->type == 0x862 || quest->type == 0x851) {
                if (State_GetFlag(gState, 0x56) != 0) {
                    continue;
                }
                // volatile: the target reloads gWorld after this test (no CSE); plain, nested, switch, goto, inline and
                // volatile-field forms all reuse r0
                if ((*(Mgr *volatile *) &gWorld)->cur == 0xd) {
                    if ((gState->b2f78 == 0 ? 1 : 0) != 1) {
                        continue;
                    }
                }
                zoneCount = World_GetZoneCount(gWorld, 0xc);
                if (zoneCount > 0) {
                    Vec3 q;
                    zone    = World_GetZone(gWorld, 0xc, Random_GetRange(0, zoneCount - 1));
                    q.x.v   = 0;
                    q.y.v   = 0;
                    q.z.v   = 0;
                    spawned = World_CreateNpc(gWorld, 1);
                    if (spawned != 0) {
                        Anim(spawned);
                    }
                    Zone_GetRandomPoint(zone, &q);
                    SetPos(spawned, q);
                    World_PlaceOnGround(gWorld, spawned);
                    for (j = 1; j < quest->f48; j++) {
                        spawned = World_CreateNpc(gWorld, j + 0x20);
                        if (spawned != 0) {
                            Anim(spawned);
                        }
                        Zone_GetRandomPoint(zone, &q);
                        SetPos(spawned, q);
                        World_PlaceOnGround(gWorld, spawned);
                    }
                }
            } else if (quest->type == 0x90b) {
                if (State_GetFlag(gState, 0x56) != 0) {
                    if (gWorld->cur != 0xd) {
                        continue;
                    }
                    if ((gState->b2f78 == 0 ? 1 : 0) == 1) {
                        continue;
                    }
                }
                zoneCount = World_GetZoneCount(gWorld, 0xc);
                if (zoneCount > 0) {
                    Vec3 q;
                    zone  = World_GetZone(gWorld, 0xc, Random_GetRange(0, zoneCount - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    Zone_GetRandomPoint(zone, &q);
                    for (j = 0; j < quest->f48; j++) {
                        spawned = World_CreateNpc(gWorld, j + quest->f3c);
                        if (spawned != 0) {
                            Anim(spawned);
                        }
                        Zone_GetRandomPoint(zone, &q);
                        SetPos(spawned, q);
                        World_PlaceOnGround(gWorld, spawned);
                    }
                }
            } else if (quest->type == 0x867) {
                if (Pocket_FindItem(gState->unk_18, quest->f48) != 6) {
                    continue;
                }
                zoneCount = World_GetZoneCount(gWorld, 0xa);
                if (zoneCount > 0) {
                    Vec3 q;
                    zone    = World_GetZone(gWorld, 0xa, Random_GetRange(0, zoneCount - 1));
                    q.x.v   = 0;
                    q.y.v   = 0;
                    q.z.v   = 0;
                    spawned = Mem_New(0x214, 3, 4);
                    if (spawned != 0) {
                        spawned = CActorObject_CtorFromId(spawned, 0xfd);
                    }
                    SetPos(spawned, gWorld->player->pos);
                    Zone_GetRandomPoint(zone, &q);
                    SetPos(spawned, q);
                    World_PlaceOnGround(gWorld, spawned);
                }
            } else if (quest->type == 0x870 || quest->type == 0x871) {
                if (Pocket_FindItem(gState->unk_18, quest->f48) != 6) {
                    continue;
                }
                zoneCount = World_GetZoneCount(gWorld, 0xa);
                if (zoneCount > 0) {
                    Vec3 q;
                    zone    = World_GetZone(gWorld, 0xa, Random_GetRange(0, zoneCount - 1));
                    q.x.v   = 0;
                    q.y.v   = 0;
                    q.z.v   = 0;
                    spawned = Mem_New(0x214, 3, 4);
                    if (spawned != 0) {
                        spawned = CActorObject_CtorFromId(spawned, quest->f48);
                    }
                    SetPos(spawned, gWorld->player->pos);
                    Zone_GetRandomPoint(zone, &q);
                    SetPos(spawned, q);
                    World_PlaceOnGround(gWorld, spawned);
                }
            }
        }
    }
}
}
