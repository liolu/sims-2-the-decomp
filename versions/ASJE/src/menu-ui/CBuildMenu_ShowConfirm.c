/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} U16S;

void Bg_SetControl(s32 a, U16S b);
void Bg_ClearMapRect(s32 a, s32 b, s32 c, s32 d, s32 e);
void Text_SetLayer(U16S a);
void Text_SetFont(s32 a, s32 b, s32 c);
s32 Text_GetString(s32 a);
void Text_DrawWrapped(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void *Hotel_GetRoomInfo(s32 a);
void Text_SetFirstString(void);
void Text_DrawLine(s32 a, s32 b, s32 c, s32 d, s32 e);
void Text_SetFirstNumber(u16 a);
void CBuildMenu_CreateButtons(u8 *a, s32 b);
extern u16 data_ov001_0214afb8;
extern u16 data_ov001_0214afbc;

/* Shows the purchase question (text 0x95E) for the room at list index roomIndex, with its name, type and price. */
void CBuildMenu_ShowConfirm(CBuildMenu *self, s32 roomIndex) {
    s32 selected;
    u8 *roomInfo;

    self->page         = 1;
    self->selectedRoom = roomIndex;
    Bg_SetControl(2, *(U16S *) &data_ov001_0214afbc);
    CBuildMenu_CreateButtons(((u8 *) self), 1);
    Bg_ClearMapRect(0, 2, 7, 0x1c, 0xc);
    Text_SetLayer(*(U16S *) &data_ov001_0214afb8);
    Text_SetFont(3, 0, -1);
    Text_DrawWrapped(0x80, 0x80, 0x39, 0xee, Text_GetString(0x95e), 1);
    selected = self->selectedRoom;
    roomInfo = Hotel_GetRoomInfo(((s32 *) ((u8 *) self + 0x4c))[selected]);
    Text_GetString(((s32 *) ((u8 *) self + 0x4c))[selected] + 0x43);
    Text_SetFirstString();
    Text_DrawLine(0xc0, 0x36, 0x51, Text_GetString(0x95c), 0);
    Text_GetString(roomInfo[3] + 0x43);
    Text_SetFirstString();
    Text_DrawLine(0xf0, 0x36, 0x5e, Text_GetString(0x95d), 0);
    Text_SetFirstNumber(*(u16 *) roomInfo);
    Text_DrawLine(0x120, 0xc8, 0x51, Text_GetString(0x1c), 2);
}
