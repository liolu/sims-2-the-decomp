/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} W16;

typedef struct {
    u16 price;
    u8 b2;
    u8 b3;
} Item;

typedef struct {
    u8 pad[0x8c];
    u8 f8c;
} Sub;

typedef struct {
    u8 pad[0x24];
    Sub *s24;
    Sub *s28;
    u8 pad2[0x3c - 0x2c];
    s32 first;
    s32 count;
    s32 sel;
    s32 f48;
    s32 items[1];
} Obj;

typedef struct {
    s32 money;
    s32 earned;
    s32 spent;
    u8 flag;
} Money;

extern u16 data_ov001_0214b0f8;
extern u32 data_ov001_0214b1a0;
extern u8 *gState;
extern u8 *gGame;

void Sound_Play(s32);
void Hotel_SetRoomBuilt(u8 *, s32, s32);
void State_SetFlag(u8 *, s32, s32);
void CBuildMenu_BuildRoomList(Obj *);
void Text_SetLayer(W16);
void Text_SetFont(s32, s32, s32);
u8 *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
void Bg_ClearMapRect(s32, s32, s32, s32, s32);
void Text_SetFirstNumber(s32);
void Text_SetFirstString(u8 *);
Item *Hotel_GetRoomInfo(s32);
void CBuildMenu_ShowRoomList(Obj *);

/* Confirmation page: on yes, takes the price from the money and starts the construction, finished 0x7080 game
 * seconds later minus a mechanical skill bonus; room 4 is instant. */
void CBuildMenu_UpdateConfirm(Obj *menu) {
    Money *wallet;
    u8 pressed;
    s32 cost;
    u8 *g;
    s32 roomId;
    s32 i;
    s32 n;
    s32 max;
    s32 x;
    s32 y;
    s32 money;
    s32 idx;
    Item *it;

    pressed        = menu->s24->f8c;
    menu->s24->f8c = 0;
    if (pressed != 0) {
        CBuildMenu_ShowRoomList(menu);
        return;
    }
    pressed        = menu->s28->f8c;
    menu->s28->f8c = 0;
    if (pressed == 0) {
        return;
    }
    Sound_Play(0x15c);
    cost = -Hotel_GetRoomInfo(menu->items[menu->sel])->price;
    g    = gState;
    *(s32 *) (g + 0x2f60) += cost;
    wallet = (Money *) (g + 0x2f60);
    if (*(s32 *) (g + 0x2f60) > 999999) {
        wallet->money = 999999;
    } else if (*(s32 *) (g + 0x2f60) < 0) {
        wallet->money = 0;
    }
    if (cost > 0) {
        wallet->flag = 1;
        wallet->earned += cost;
        if (wallet->earned > 999999 || wallet->earned < 0) {
            wallet->earned = 999999;
        }
    } else {
        wallet->spent -= cost;
        if (wallet->spent > 999999 || wallet->spent < 0) {
            wallet->spent = 999999;
        }
    }
    roomId = menu->items[menu->sel];
    if (roomId == 4) {
        Hotel_SetRoomBuilt(((GameState *) gState)->hotel, roomId, 1);
        State_SetFlag(gState, 10, 1);
    } else {
        if (roomId == 7) {
            State_SetFlag(gState, 0x1f, 1);
        } else if (roomId == 0x1a) {
            *(u32 *) gState |= 0x200;
            *(u32 *) gState |= 0x400;
            *(u32 *) gState |= 0x800;
        } else if (roomId == 0x10) {
            *(u32 *) gState |= 0x1000;
            *(u32 *) gState |= 0x2000;
            *(u32 *) gState |= 0x4000;
        }
        g                                                        = gState;
        *((s32 *) (g + 0x4000) + menu->items[menu->sel] + 0x106) = *(s32 *) (g + 0x4000 + 0x80c) + 0x7080 - g[0x5f] * 0x2d0;
        g                                                        = gGame;
        *(s32 *) (g + 0xe38)                                     = 0xa44;
        *(s32 *) (g + 0xe3c)                                     = -1;
        *(u8 *) (g + 0xe40)                                      = 0;
    }
    CBuildMenu_BuildRoomList(menu);
    while (menu->first != 0 && (u32) (menu->first + 3) > (u32) menu->count) {
        menu->first--;
    }
    Text_SetLayer(*(W16 *) &data_ov001_0214b0f8);
    Bg_ClearMapRect(0, 2, 7, 0x1c, 0xc);
    i   = 0;
    n   = menu->count;
    max = *(s32 *) &data_ov001_0214b1a0;
    if ((u32) n >= data_ov001_0214b1a0) {
        n = max;
    }
    for (; i < n; ++i) {
        x     = i * 0x78 + 0x80;
        y     = i * 0x23 + 0x39;
        money = ((GameState *) gState)->money;
        if (Hotel_GetRoomInfo(menu->items[menu->first + i])->price <= money) {
            Text_SetFont(3, 0, -1);
        } else {
            Text_SetFont(3, 3, -1);
        }
        idx = menu->first + i;
        it  = Hotel_GetRoomInfo(menu->items[idx]);
        Text_SetFirstString(Text_GetString(menu->items[idx] + 0x43));
        Text_DrawLine(x, 0x42, y, Text_GetString(0x95c), 0);
        Text_SetFirstString(Text_GetString(it->b3 + 0x43));
        Text_DrawLine(x + 0x30, 0x42, y + 0xd, Text_GetString(0x95d), 0);
        Text_SetFirstNumber(it->price);
        Text_DrawLine(x + 0x60, 0xd4, y, Text_GetString(0x1c), 2);
    }
    Bg_ClearMapRect(0, 4, 4, 0x18, 2);
    Text_SetFirstNumber(((GameState *) gState)->money);
    Text_DrawLine(0x40, 0x80, 0x24, Text_GetString(0x95b), 1);
    CBuildMenu_ShowRoomList(menu);
}
