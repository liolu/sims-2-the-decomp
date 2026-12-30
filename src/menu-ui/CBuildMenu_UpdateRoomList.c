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
    u8 pressed;
} Btn;

typedef struct {
    u8 pad[0x24];
    Btn *up;
    Btn *down;
    Btn *btn[3];
    s32 f38;
    s32 first;
    s32 count;
    s32 f44;
    s32 f48;
    s32 items[1];
} Obj;

extern u8 data_ov001_0214b0f8;
extern u32 data_ov001_0214b1a0;
extern GameState *gState;

void Text_SetLayer(W16);
void Text_SetFont(s32, s32, s32);
u8 *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
void Bg_ClearMapRect(s32, s32, s32, s32, s32);
void Text_SetFirstNumber(s32);
void Text_SetFirstString(u8 *);
Item *Hotel_GetRoomInfo(s32);
void Sound_Play(s32);
void CBuildMenu_ShowConfirm(Obj *, s32);

/* List page: handles the scroll arrows (+0x3C) and the choice of a room; opens the confirmation if the money is
 * enough, else plays sound 0x171. */
void CBuildMenu_UpdateRoomList(Obj *self) {
    s32 i;
    s32 money;
    u8 clicked;
    Btn *button;
    s32 i2;
    s32 n2;
    s32 max2;
    s32 x2;
    s32 y2;
    s32 idx2;
    Item *it2;
    s32 i1;
    s32 n1;
    s32 max1;
    s32 x1;
    s32 y1;
    s32 idx1;
    Item *it1;

    button          = self->up;
    clicked         = button->pressed;
    button->pressed = 0;
    if (clicked) {
        if (self->first == 0) {
            return;
        }
        self->first--;
        Text_SetLayer(*(W16 *) &data_ov001_0214b0f8);
        Bg_ClearMapRect(0, 2, 7, 0x1c, 0xc);
        i1   = 0;
        max1 = *(s32 *) &data_ov001_0214b1a0;
        n1   = self->count;
        if ((u32) n1 >= data_ov001_0214b1a0) {
            n1 = max1;
        }
        for (; i1 < n1; ++i1) {
            x1    = i1 * 0x78 + 0x80;
            y1    = i1 * 0x23 + 0x39;
            money = gState->money;
            if (Hotel_GetRoomInfo(self->items[self->first + i1])->price <= money) {
                Text_SetFont(3, 0, -1);
            } else {
                Text_SetFont(3, 3, -1);
            }
            idx1 = self->first + i1;
            it1  = Hotel_GetRoomInfo(self->items[idx1]);
            Text_SetFirstString(Text_GetString(self->items[idx1] + 0x43));
            Text_DrawLine(x1, 0x42, y1, Text_GetString(0x95c), 0);
            Text_SetFirstString(Text_GetString(it1->b3 + 0x43));
            Text_DrawLine(x1 + 0x30, 0x42, y1 + 0xd, Text_GetString(0x95d), 0);
            Text_SetFirstNumber(it1->price);
            Text_DrawLine(x1 + 0x60, 0xd4, y1, Text_GetString(0x1c), 2);
        }
        Sound_Play(0x161);
        return;
    }
    button          = self->down;
    clicked         = button->pressed;
    button->pressed = 0;
    if (clicked) {
        if ((u32) (self->first + 3) >= (u32) self->count) {
            return;
        }
        self->first++;
        Text_SetLayer(*(W16 *) &data_ov001_0214b0f8);
        Bg_ClearMapRect(0, 2, 7, 0x1c, 0xc);
        i2   = 0;
        max2 = *(s32 *) &data_ov001_0214b1a0;
        n2   = self->count;
        if ((u32) n2 >= data_ov001_0214b1a0) {
            n2 = max2;
        }
        for (; i2 < n2; ++i2) {
            x2    = i2 * 0x78 + 0x80;
            y2    = i2 * 0x23 + 0x39;
            money = gState->money;
            if (Hotel_GetRoomInfo(self->items[self->first + i2])->price <= money) {
                Text_SetFont(3, 0, -1);
            } else {
                Text_SetFont(3, 3, -1);
            }
            idx2 = self->first + i2;
            it2  = Hotel_GetRoomInfo(self->items[idx2]);
            Text_SetFirstString(Text_GetString(self->items[idx2] + 0x43));
            Text_DrawLine(x2, 0x42, y2, Text_GetString(0x95c), 0);
            Text_SetFirstString(Text_GetString(it2->b3 + 0x43));
            Text_DrawLine(x2 + 0x30, 0x42, y2 + 0xd, Text_GetString(0x95d), 0);
            Text_SetFirstNumber(it2->price);
            Text_DrawLine(x2 + 0x60, 0xd4, y2, Text_GetString(0x1c), 2);
        }
        Sound_Play(0x161);
        return;
    }
    for (i = 0; i < 3; i++) {
        if ((u32) (self->first + i) < (u32) self->count) {
            button          = self->btn[i];
            clicked         = button->pressed;
            button->pressed = 0;
            if (clicked) {
                money = gState->money;
                if (Hotel_GetRoomInfo(self->items[self->first + i])->price <= money) {
                    Sound_Play(0x159);
                    CBuildMenu_ShowConfirm(self, self->first + i);
                    return;
                }
                Sound_Play(0x171);
            }
        }
    }
}
