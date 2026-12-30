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

struct Path {
    u8 pad[8];
    s32 f8;
    s32 fc;
};

struct Thing {
    u8 pad[0x128];
    u8 f128[8];
    Path *path;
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
    u8 pad[0xf4];
    s32 id;
};

struct Spot {
    u8 pad[0x19];
    u8 dir;
};

extern "C" {
extern GameState *gState;
extern World *gWorld;
s32 Npc_GetRoomBill(O *o, s32 idx);
void Screen_PushCurrent(s32);
void Screen_PopCurrent(void);
s32 World_GetZoneCount(World *, s32);
Spot *World_GetZone(World *, s32, u8);
void Zone_GetRandomPoint(Spot *, Vec3 *);
s32 Random_GetRange(s32, s32);
void CControllerManager_SendMessage(void *, s32, Vec3 *, s32);

/* Frees rented room number guestSlot (0 to 4) and sends the guest to an exit; a non-zero doesPay means they pay,
 * half if angry. */
void Npc_RemoveGuest(O *npcs, s32 guestSlot, s32 doesPay) {
    s32 state = npcs->slots[npcs->e[guestSlot].slot].state;
    s32 zoneCount;
    u8 i;
    Thing *guest;

    if ((state == 2 || state == 5) && doesPay != 0) {
        s32 payment = Npc_GetRoomBill(npcs, guestSlot) * npcs->e[guestSlot].cnt;
        switch (npcs->slots[npcs->e[guestSlot].slot].type) {
            case 1:
                payment = (Fx32(payment << 12) * Fx32(0x800)).Int();
                break;
            case 4:
                break;
        }
        ((Money *) &gState->money)->Add(payment);
    }
    Screen_PushCurrent(0);
    guest = npcs->slots[npcs->e[guestSlot].slot].thing;
    if (guest != 0) {
        Vec3 exitPos;
        Path *route = guest->path;
        if (route != 0) {
            route->f8 = 0;
            route->fc = 0;
        }
        zoneCount = World_GetZoneCount(gWorld, 0x12);
        exitPos.x = -0x1000;
        exitPos.y = 0;
        exitPos.z = 0x2d000;
        if (zoneCount > 0) {
            if (gWorld->id == 0xd) {
                for (i = 0; i < zoneCount; i++) {
                    Spot *s = World_GetZone(gWorld, 0x12, i);
                    if (s->dir == 5) {
                        Zone_GetRandomPoint(s, &exitPos);
                        break;
                    }
                }
            } else {
                Zone_GetRandomPoint(World_GetZone(gWorld, 0x12, Random_GetRange(0, zoneCount - 1)), &exitPos);
            }
        }
        CControllerManager_SendMessage(guest->f128, 0x1f, &exitPos, 2);
    }
    Screen_PopCurrent();
    npcs->slots[npcs->e[guestSlot].slot].state = 0;
    npcs->e[guestSlot].slot                    = 0x3f;
    npcs->e[guestSlot].kind                    = 0x21;
}
}
