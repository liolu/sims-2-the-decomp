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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s32 Int() const {
        return v >> 12;
    }
};

static inline Fx32 operator+(Fx32 a, s32 b) {
    return Fx32(a.v + b);
}

struct Vec3 {
    s32 x, y, z;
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

struct Thing {
    u8 pad[0x128];
    u8 f128[8];
};

struct Slot {
    u8 pad[0x10];
    s32 state;
    u8 pad14[6];
    u8 type;
    u8 pad1b[9];
    Thing *thing;
    u8 pad28[4];
};

struct Ent {
    s32 kind;
    u8 slot;
    u8 cnt;
    u8 pad6[2];
};

struct O {
    Slot slots[57];
    u8 pad[0x9e4 - 57 * 0x2c];
    Ent e[5];
};

struct World {
    u8 pad[0xf8];
    s32 player;
};

struct Rate {
    Fx32 mul;
    s32 f4[4];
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
extern GameState *gState;
extern World *gWorld;
extern s32 gGame;
extern s32 gScreen;
extern Rate data_02132400[];
s32 Npc_GetRoomBill(O *o, s32 idx);
s32 Random_GetRange(s32, s32);
void Text_SetNumberParam(s32, s32);
void CControllerManager_SendMessage(void *, s32, Vec3 *, s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);

static inline void Swap(void) {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

static inline void SendMsg(s32 pl, u8 e, u16 id) {
    Msg m;
    m.s.d  = 0x58;
    m.s.e  = e;
    m.s.f0 = 0;
    m.s.f1 = 0;
    m.s.f2 = 1;
    m.s.a  = id;
    m.s.b  = 0;
    m.s.c  = 0;
    Game_OpenMenu(gGame, 0xe, 1, pl, m.w[0], m.w[1]);
}

/* Collects the stay of NPC npcId (state 2) according to mood: price x nights, half if angry, tip otherwise; says
 * one of texts 0x9D7 and following, then frees the room. */
void Npc_CheckOut(O *npcs, s32 npcId) {
    u8 i;

    if (npcs->slots[npcId].state != 2) {
        return;
    }
    for (i = 0; i < 5; i++) {
        if (npcId == npcs->e[i].slot) {
            s32 payment = Npc_GetRoomBill(npcs, i) * npcs->e[i].cnt;
            Thing *guest;
            switch (npcs->slots[npcs->e[i].slot].type) {
                case 4:
                    payment = (Fx32(payment << 12) * (data_02132400[npcs->e[i].slot].mul + 0x1199)).Int();
                    break;
                case 1:
                    payment = (Fx32(payment << 12) * Fx32(0x800)).Int();
                    break;
                case 3:
                    payment = (Fx32(payment << 12) * (data_02132400[npcs->e[i].slot].mul + 0x10cc)).Int();
                    break;
                case 2:
                    payment = (Fx32(payment << 12) * (data_02132400[npcs->e[i].slot].mul + 0x1333)).Int();
                    break;
                case 0:
                default:
                    payment = (Fx32(payment << 12) * (data_02132400[npcs->e[i].slot].mul + 0x1266)).Int();
                    break;
            }
            ((Money *) &gState->money)->Add(payment);
            npcs->slots[npcId].state = 0;
            Swap();
            guest = npcs->slots[npcs->e[i].slot].thing;
            if (guest != 0) {
                Vec3 v;
                u8 mood;
                s32 textId;
                v.x = 0;
                v.y = 0;
                v.z = 0x48000;
                CControllerManager_SendMessage(guest->f128, 0x1f, &v, 2);
                mood = npcs->slots[npcId].type;
                if (mood > 4) {
                    mood = 0;
                }
                textId = 0x9d7 + mood * 3 + Random_GetRange(0, 2);
                Text_SetNumberParam(payment, 2);
                SendMsg(gWorld->player, npcId, textId);
            }
            Swap();
            npcs->e[i].slot = 0x3f;
            npcs->e[i].kind = 0x21;
            return;
        }
    }
}
}
