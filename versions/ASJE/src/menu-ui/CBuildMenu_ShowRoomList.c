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
    u8 pad[0x3c];
    s32 first;
    s32 count;
    s32 f44;
    s32 f48;
    s32 items[1];
} Obj;

extern u8 data_ov001_0214afc0;
extern u8 data_ov001_0214afb8;
extern u32 data_ov001_0214b060;
extern GameState *gState;

void Bg_SetControl(s32, W16);
void Text_SetLayer(W16);
void Text_SetFont(s32, s32, s32);
u8 *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
void Bg_ClearMapRect(s32, s32, s32, s32, s32);
void Text_SetFirstNumber(s32);
void Text_SetFirstString(u8 *);
Item *Hotel_GetRoomInfo(s32);
void CBuildMenu_CreateButtons(Obj *, s32);

/* Shows the list page with the visible rooms, name, type and price; those too expensive are written in another ink
 * color. */
void CBuildMenu_ShowRoomList(Obj *self) {
    s32 i;
    s32 visible;
    s32 perPage;
    s32 x;
    s32 y;
    s32 money;
    s32 roomIndex;
    Item *roomInfo;
    self->f48 = 0;
    Bg_SetControl(2, *(W16 *) &data_ov001_0214afc0);
    CBuildMenu_CreateButtons(self, 0);
    Text_SetLayer(*(W16 *) &data_ov001_0214afb8);
    Bg_ClearMapRect(0, 2, 7, 0x1c, 0xc);
    i       = 0;
    perPage = *(s32 *) &data_ov001_0214b060;
    visible = self->count;
    if ((u32) visible >= data_ov001_0214b060) {
        visible = perPage;
    }
    for (; i < visible; ++i) {
        x     = i * 0x78 + 0x80;
        y     = i * 0x23 + 0x39;
        money = gState->money;
        if (Hotel_GetRoomInfo(self->items[self->first + i])->price <= money) {
            Text_SetFont(3, 0, -1);
        } else {
            Text_SetFont(3, 3, -1);
        }
        roomIndex = self->first + i;
        roomInfo  = Hotel_GetRoomInfo(self->items[roomIndex]);
        Text_SetFirstString(Text_GetString(self->items[roomIndex] + 0x43));
        Text_DrawLine(x, 0x42, y, Text_GetString(0x95c), 0);
        Text_SetFirstString(Text_GetString(roomInfo->b3 + 0x43));
        Text_DrawLine(x + 0x30, 0x42, y + 0xd, Text_GetString(0x95d), 0);
        Text_SetFirstNumber(roomInfo->price);
        Text_DrawLine(x + 0x60, 0xd4, y, Text_GetString(0x1c), 2);
    }
}
