/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern "C" s32 FX_Div(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Sub {
    virtual void f0();
};

struct Obj {
    u8 pad[0x24];
    Sub sub;
    u8 pad2[0x4c - 0x28];
    u8 f4c;
};

struct Q {
    u8 pad[4];
    u32 f4;
    u8 pad8[0x214 - 8];
    u8 f214[4];
    u16 flag : 1;
    u16 mode : 4;
};

struct G1 {
    u8 pad[0xf8];
    Q *q;
};

struct G2 {
    u8 pad[8];
    s32 f8;
    u8 padc[0xdac - 0xc];
    s32 *fdac;
};

struct Pair {
    Fx32 a;
    Fx32 b;
    Fx32 Ratio() const {
        return a / b;
    }
};

struct G3 {
    u8 pad[0x216c];
    Pair s;
    u8 pad2[0x21b4 - 0x216c];
    s32 id;
};

static inline u16 GetMode(Q *q) {
    return q->flag == 1 ? q->mode : 5;
}

extern "C" {
extern u32 data_027e0004;
extern G1 *gWorld;
extern G2 *gGame;
extern G3 *gState;

void World_Update(void *);
void State_Update(void *);
void CMap_UpdateAmbience(Obj *, s32);
void Bubble_Hide(void *);
void Bubble_Show(void *, void *, s32, u16, s32);
void CMoodMeter_SetRatio(void *, Fx32, s32);
void Npc_UpdateAll(void *);
void Phone_Update(void *);

/* Updates the game map: runs the room, the NPC table, the Sanity meter and the player's bubble; does nothing if
 * the game is paused (data_027e0004 bit 8). */
void CMap_Update(Obj *self) {
    Q *player;
    s32 menuId;
    u16 m;

    if ((data_027e0004 & 8) == 8) {
        return;
    }
    World_Update(gWorld);
    if (gGame->f8 != 0) {
        return;
    }
    State_Update(gState);
    CMap_UpdateAmbience(self, 0);
    player = gWorld->q;
    if (self->f4c == 1) {
        if ((player->f4 & 0x800000) != 0x800000) {
            Bubble_Hide(player->f214);
        } else if (gState->id != -1 && gState->s.a > Fx32(0)) {
            if (player->flag != 1) {
                Bubble_Show(player->f214, player, 1, gState->id, 0);
            }
        } else {
            if (GetMode(player) == 1) {
                Bubble_Hide(player->f214);
            }
        }
        CMoodMeter_SetRatio(&self->sub, gState->s.Ratio(), 0);
    }
    self->sub.f0();
    Npc_UpdateAll(((GameState *) gState)->npcs);
    if (gGame->fdac != 0) {
        menuId = gGame->fdac[1];
    } else {
        menuId = 50;
    }
    if (menuId == 12) {
        Phone_Update((u8 *) gState + 0x3038);
    }
}
}
