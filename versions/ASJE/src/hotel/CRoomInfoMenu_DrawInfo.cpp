/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s32 Int() const {
        return v >> 12;
    }
};

struct Tm {
    s32 v;
    Tm() {}
    s32 Since(s32 base) const {
        return (s32) ((s64) v - base);
    }
};

struct Dt {
    s32 y, m, d, w;
};

struct Rec {
    u8 pad[0x1a];
    u8 b1a;
    u8 pad1b[0x2c - 0x1b];
};

struct Item {
    u8 id;
    u8 pad[3];
};

struct Grp {
    Item items[21];
    s32 n;
};

struct Game {
    u8 pad[0x68];
    s32 f68;
    u8 pad6c[0x21dc - 0x6c];
    Rec rec[1];
    u8 pad21dc[0x2f78 - 0x21dc - 0x2c];
    u8 st;
    u8 pad2f79[0x41f8 - 0x2f79];
    Grp grp[1];
    u8 pad4250[0x480c - 0x41f8 - 0x58];
    s32 now;
};

struct O {
    u8 pad[0x30];
    u16 kind;
    u16 idx;
};

extern "C" {
void Bg_ClearLayer(s32);
void Text_SetFont(s32, s32, s32);
void *Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, void *, s32);
s32 Npc_IsRoomVacant(Rec *, s32);
Tm Npc_GetStayEndTime(Rec *);
Dt Time_GetDate(s32 *);
void Text_SetFirstNumber(s32);
void Text_SetSecondNumber(s32);
void Text_SetThirdNumber(s32);
void Text_SetStringParam(void *, s32);
void Text_SetNumberParam(s32, s32);
s32 Hotel_GetScore(Grp *g);
Fx32 Room_GetScoreRate(s32 kind);
s32 Room_GetBasePrice(s32 kind);
s32 Hotel_FindGuestRoom(s32 kind);
u8 *ObjectDef_GetObject(s32 id);
extern Game *gState;

/* Writes the sheet of room +0x30: name, guest, mood and departure, then base price, objects x 20, score bonus and
 * total (about x 1.05 with the Fortune aspiration). */
void CRoomInfoMenu_DrawInfo(O *menu) {
    s32 textResult;
    s32 remaining;
    s32 nowTime;
    s32 h2;
    Fx32 scoreRate;
    u16 basePrice;
    u16 furnitureSum;
    u8 i;
    u16 roomSlot;
    u16 furnitureValue;
    s32 r;

    Bg_ClearLayer(0);
    Text_SetFont(3, 0, 0);
    textResult = Text_DrawLine(1, 0xf, 0xd, Text_GetString(menu->kind + 0x43), 0);
    if (Npc_IsRoomVacant(gState->rec, menu->kind) != 0) {
        textResult = Text_DrawLine(textResult, 0xf, 0x25, Text_GetString(0x99e), 0);
    } else {
        Tm tm     = Npc_GetStayEndTime(&gState->rec[menu->idx]);
        Dt d      = Time_GetDate(&tm.v);
        nowTime   = gState->now;
        remaining = Npc_GetStayEndTime(&gState->rec[menu->idx]).Since(nowTime);
        Text_SetFirstNumber(d.m);
        Text_SetSecondNumber(d.d);
        Text_SetThirdNumber(remaining / 86400 + 1);
        if ((s32) gState->st <= 3 && menu->kind == 0x14) {
            h2 = Text_DrawLine(textResult, 0xf, 0x4d, Text_GetString(0x99d), 0);
        } else {
            h2 = Text_DrawLine(textResult, 0xf, 0x4d, Text_GetString(0x99c), 0);
        }
        Text_SetStringParam(Text_GetString(menu->idx + 0x143), 0);
        Text_SetStringParam(Text_GetString(gState->rec[menu->idx].b1a + 0x826), 1);
        h2         = Text_DrawLine(h2, 0xf, 0x25, Text_GetString(0x99a), 0);
        textResult = Text_DrawLine(h2, 0xf, 0x39, Text_GetString(0x99b), 0);
    }
    textResult = Text_DrawLine(textResult, 0xf, 0x61, Text_GetString(0x99f), 0);
    textResult = Text_DrawLine(textResult, 0xf, 0x75, Text_GetString(0x9a0), 0);
    textResult = Text_DrawLine(textResult, 0xf, 0x89, Text_GetString(0x9a1), 0);
    textResult = Text_DrawLine(textResult, 0xf, 0x9d, Text_GetString(0x9a3), 0);
    Hotel_GetScore(gState->grp);
    basePrice = Room_GetBasePrice(menu->kind);
    scoreRate = Room_GetScoreRate(menu->kind);
    Text_SetNumberParam(basePrice, 0);
    textResult   = Text_DrawLine(textResult, 0x82, 0x61, Text_GetString(0x1c), 0);
    furnitureSum = 0;
    roomSlot     = Hotel_FindGuestRoom(menu->kind);
    for (i = 0; i < gState->grp[roomSlot].n; i++) {
        furnitureSum += *(s16 *) (ObjectDef_GetObject(gState->grp[roomSlot].items[i].id) + 0xe);
    }
    furnitureValue = (Fx32(furnitureSum << 12) * Fx32(20)).Int();
    Text_SetNumberParam(furnitureValue, 0);
    textResult = Text_DrawLine(textResult, 0x82, 0x75, Text_GetString(0x1c), 0);
    Text_SetNumberParam(scoreRate.Int(), 0);
    textResult = Text_DrawLine(textResult, 0x82, 0x89, Text_GetString(0x1c), 0);
    r          = basePrice + scoreRate.Int() + furnitureValue;
    if (gState->f68 == 0) {
        r = (Fx32(r << 12) * Fx32(0x10cc)).Int();
    }
    Text_SetNumberParam(r, 0);
    Text_DrawLine(textResult, 0x82, 0x9d, Text_GetString(0x1c), 0);
}
}
