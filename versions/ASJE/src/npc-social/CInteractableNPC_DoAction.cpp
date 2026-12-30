/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "classes.h"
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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    Fx32 Abs() const {
        if (*this < Fx32(0)) {
            return -*this;
        }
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
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

static inline Vec3 Id(const Vec3 &v) {
    return v;
}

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

struct Box {
    Fx32 v[6];
};

struct Tri;

struct Hit {
    Tri *tri;
    s32 f4;
    Fx32 dist;
    bool Ok() const {
        return dist < Fx32(0x2000);
    }
};

struct Col {
    u8 pad[0x38];
    void *mesh;
};

struct Obj {
    u8 pad0[0xa];
    u16 id;
    u8 pad1[0x78 - 0xc];
    Vec3 pos;
};

struct World {
    u8 pad[0xf4];
    s32 mode;
    Obj *player;
    Col *col;
};

struct Handler {
    u8 pad[4];
    Obj *obj;
    s32 n;
    s32 cur;
    u8 buf[1];
};

struct Blk {
    u8 raw[0x1c];
    u16 v;
    u8 rest[0x4c - 0x1e];
};

struct MsgS {
    u16 a;
    u8 b;
    u8 c;
    u16 d;
    u8 e;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 5;
};

struct Msg {
    union {
        MsgS s;
        s32 w[2];
    };
};

extern "C" {
extern u8 *gState;
extern World *gWorld;
extern s32 gGame;
extern s32 gScreen;
s32 CControllerManager_IsControllerActive(void *, s32, s32);
void CControllerManager_KillByType(void *, s32, s32);
void IInteractable_RemoveAction(Handler *, s32);
s32 Fire_GetCount(u8 *, s32);
void Npc_CompleteRescueQuest(u8 *);
void CInteractableNPC_BuildActions(Handler *, Obj *);
void Box_FromCenter(Box *out, const Vec3 *c, const Vec3 *h);
void Collision_SweepBox(void *a, Box *b, const Vec3 *dir, Hit *hit);
s32 IInteractable_DoAction(Handler *, s32);
void Sound_Play(s32);
void State_SetInputLock(Obj *, s32, s32);
void CWaitForControllerParams_Ctor(Blk *);
void Actor_PushController(Obj *, s32, Blk *, void *);
void Game_OpenMenu(s32, s32, s32, void *, s32, s32);
void ControllerParams_Dtor(Blk *);
s32 Hotel_IsStatueOfferingActive(u8 *);
s32 State_GetFlag(u8 *, s32);
s32 Npc_IsConversationRepeatable(u8 *, s32);
void CControllerManager_SendMessage(void *, s32, void *, s32);
void Npc_GetActionRequest(u8 *, s32, s32 *, u8 *);
void Npc_SetActionRequest(u8 *, s32, s32, s32);
void CScene_RunScript(Col *, u8);
void Game_ShowPopup(s32, s32, s32, s32, s32, s32);
void Npc_CheckOut(u8 *, s32);
void Npc_RemoveGuestById(u8 *, s32, s32);

static inline void MakeBox(Box *b, const Vec3 &c, const Vec3 &h) {
    Box_FromCenter(b, &c, &h);
}

static inline void SendMsg(Obj *pl) {
    Msg m;
    m.s.f0 = 0;
    m.s.f1 = 0;
    m.s.e  = 0xd;
    m.s.d  = 0x58;
    m.s.f2 = 1;
    m.s.a  = 0xc35;
    m.s.b  = 0;
    m.s.c  = 0;
    Game_OpenMenu(gGame, 0xe, 1, pl, m.w[0], m.w[1]);
}

/* NPC actions: 3 social, 5 gift, 6 conversation, 7 pay, 0x2D check in, 0x2E departure, 0x48 evict, 0x4E rescue,
 * 0x5C disturb. Marks the NPC as met (record +0x14, bit 0). */
s32 CInteractableNPC_DoAction(Handler *menu, s32 actionIndex) {
    u8 *record;
    u8 *state;
    s32 cost;
    u8 scriptId;
    Blk waitParams;

    record = gState + 0x21dc + menu->obj->id * 0x2c;
    ((NpcRecord *) record)->npcFlags |= 1;
    switch (menu->buf[actionIndex]) {
        case 0x5c:
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            if (CControllerManager_IsControllerActive((u8 *) menu->obj + 0xe0, 8, 0) != 0) {
                CControllerManager_KillByType((u8 *) menu->obj + 0xe0, 8, 1);
                IInteractable_RemoveAction(menu, 0x5c);
            }
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            return 4;
        case 0x4e:
            if (Fire_GetCount(gState + 0x4620, gWorld->mode) != 0) {
                return 0;
            }
            Npc_CompleteRescueQuest(((GameState *) gState)->npcs);
            menu->n   = 0;
            menu->cur = 0;
            CInteractableNPC_BuildActions(menu, menu->obj);
            return 4;
        case 3: {
            Obj *o          = menu->obj;
            Obj *hero       = gWorld->player;
            Fx32 heightDiff = hero->pos.y - o->pos.y;
            if (heightDiff.Abs() < Fx32(0x2000)) {
                Vec3 p = Id(gWorld->player->pos);
                Vec3 dir(0, 0, 0);
                Vec3 center = Id(p);
                Box box;
                Hit hit;
                center.y += Fx32(0x4000);
                dir = menu->obj->pos - gWorld->player->pos;
                MakeBox(&box, center, Vec3(0x1000, 0x1000, 0x1000));
                Collision_SweepBox(gWorld->col->mesh, &box, &dir, &hit);
                if (!hit.Ok()) {
                    return IInteractable_DoAction(menu, actionIndex);
                }
            }
            Sound_Play(0x171);
            return 0;
        }
        case 5:
            State_SetInputLock(gWorld->player, 1, 0);
            CWaitForControllerParams_Ctor(&waitParams);
            waitParams.v = 0;
            Actor_PushController(gWorld->player, 8, &waitParams, 0);
            Game_OpenMenu(gGame, 0xd, 1, menu->obj, 0, 0);
            ControllerParams_Dtor(&waitParams);
            return 0;
        case 6:
            if (menu->obj->id == 0xd && Hotel_IsStatueOfferingActive(((GameState *) gState)->hotel) == 0 &&
                State_GetFlag(gState, 0x26) != 0) {
                SendMsg(gWorld->player);
            } else {
                if (Npc_IsConversationRepeatable(((GameState *) gState)->conversations, menu->obj->id) == 0) {
                    IInteractable_RemoveAction(menu, 6);
                }
                CControllerManager_SendMessage((u8 *) menu->obj + 0x128, 0xb, gWorld->player, 2);
            }
            return 5;
        case 7:
            Npc_GetActionRequest(((GameState *) gState)->conversations, menu->obj->id, &cost, &scriptId);
            state = gState;
            if (((GameState *) state)->money >= cost) {
                Npc_SetActionRequest(((GameState *) state)->conversations, menu->obj->id, 0, 0);
                menu->n   = 0;
                menu->cur = 0;
                ((Money *) &((GameState *) gState)->money)->Add(-cost);
                if (scriptId != 0) {
                    CScene_RunScript(gWorld->col, scriptId);
                }
                CInteractableNPC_BuildActions(menu, menu->obj);
                return 4;
            }
            Game_ShowPopup(gGame, 0x139, -1, 0, 0, 1);
            return 0;
        case 0x2d:
            Game_OpenMenu(gGame, 0x29, 1, 0, menu->obj->id, 0);
            return 6;
        case 0x2e:
            Npc_CheckOut(((GameState *) gState)->npcs, (u8) menu->obj->id);
            menu->n   = 0;
            menu->cur = 0;
            return 4;
        case 0x48:
            Npc_RemoveGuestById(((GameState *) gState)->npcs, (u8) menu->obj->id, 0);
            menu->n   = 0;
            menu->cur = 0;
            return 4;
    }
    return 0;
}
}
