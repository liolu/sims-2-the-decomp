/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameState *gState;
extern u8 data_ov004_0214a7a0[];
extern u8 data_ov004_0214a7a8[];

void Bg_ClearLayer(s32);
void Text_SetFont(s32, s32, s32);
u8 *Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
u8 Text_GetLanguage(void);
void *Hotel_GetScore(u8 *);
void Text_SetNumberParam(void *, s32);
s32 Hotel_IsRoomBuilt(u8 *, s32);
s32 State_GetFlag(u8 *, s32);
s32 Npc_IsRoomVacant(u8 *, s32);

/* Writes the register texts: guest text, or title and hotel score, then the five guest rooms, colored by
 * availability. */
void CCheckInMenu_DrawText(CCheckInMenu *self, s32 *textResult) {
    u8 i;
    s32 color;
    u8 roomId;
    u8 *text;

    Bg_ClearLayer(1);
    Text_SetFont(3, 0, 0);
    if (self->viewOnly == 0) {
        text        = Text_GetString(self->guestIndex + 0x143);
        *textResult = Text_DrawLine(*textResult, 0x80, 8, text, 1);
    } else {
        text        = Text_GetString(0xA11);
        *textResult = Text_DrawLine(*textResult, 8, 8, text, 0);
        if (Text_GetLanguage() == 5) {
            text        = Text_GetString(0x7E0);
            *textResult = Text_DrawLine(*textResult, 0xBE, 8, text, 0);
        } else if (Text_GetLanguage() == 3) {
            text        = Text_GetString(0x7E0);
            *textResult = Text_DrawLine(*textResult, 0xA7, 8, text, 0);
        } else {
            text        = Text_GetString(0x7E0);
            *textResult = Text_DrawLine(*textResult, 0xAA, 8, text, 0);
        }
        Text_SetFont(3, 0, -1);
        Text_SetNumberParam(Hotel_GetScore(gState->hotel), 0);
        text        = Text_GetString(0x95C);
        *textResult = Text_DrawLine(*textResult, 0xEA, 0x16, text, 1);
        Text_SetFont(3, 0, 0);
    }
    i = 0;
    do {
        color = 3;
        if (Hotel_IsRoomBuilt(gState->hotel, roomId = data_ov004_0214a7a0[i]) != 0) {
            if (roomId != 0x14 || State_GetFlag(((u8 *) gState), 0x15) != 0) {
                if (self->viewOnly == 0) {
                    if (Npc_IsRoomVacant(gState->npcs, roomId) != 0) {
                        color = 0;
                    } else {
                        color = 3;
                    }
                } else if (Npc_IsRoomVacant(gState->npcs, roomId) != 0) {
                    color = 0;
                } else if (Hotel_IsRoomBuilt(gState->hotel, roomId) != 0) {
                    color = 3;
                }
            }
        }
        Text_SetFont(3, color, 0);
        text        = Text_GetString(roomId + 0x43);
        *textResult = Text_DrawLine(*textResult, 0x2D, data_ov004_0214a7a8[i] + 8, text, 0);
        i++;
    } while (i < 5);
    self->needsRedraw = 0;
}
