/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} S2;

void Bg_ClearLayer(s32);
s32 Game_OpenMenu(s32, s32, s32, s32, s32, s32);
void Text_SetLayer(S2);
s32 Npc_IsRoomVacant(s32, u16);
void Sound_Play(s32);
void CRoomInfoMenu_ShowHelp(u8 *, s32);
extern u8 *gPad;
extern s32 gGame;
extern StylusState *gStylus;
extern GameState *gState;
extern S2 data_ov012_0214a968;

/* Runs the room sheet: A button or the bottom-right button returns to menu 0x29, touching a line shows its help
 * (texts 0xA22 to 0xA2B). */
void CRoomInfoMenu_Update(CRoomInfoMenu *self) {
    u16 touchX;
    u16 touchY;
    u8 *sprite;

    if (*(u16 *) (gPad + 6) & 1) {
        sprite                = self->closePressedSprite;
        *(s32 *) (sprite + 4) = *(s32 *) (sprite + 4) | 1;
        sprite                = self->closeSprite;
        *(s32 *) (sprite + 4) = *(s32 *) (sprite + 4) & ~1;
        Sound_Play(0x160);
        Game_OpenMenu(gGame, 0x29, 1, 1, 0, 0);
        return;
    }
    if ((((u32) (gStylus->touching << 0x1B)) >> 0x1F) != 0 && self->helpBlocksInput == 0) {
        touchX = gStylus->x;
        touchY = gStylus->y;
        if (touchX > 0xDA && touchX < 0xFA && touchY > 0x9A && touchY < 0xBA) {
            sprite                = self->closePressedSprite;
            *(s32 *) (sprite + 4) = *(s32 *) (sprite + 4) | 1;
            sprite                = self->closeSprite;
            *(s32 *) (sprite + 4) = *(s32 *) (sprite + 4) & ~1;
            Sound_Play(0x160);
            Game_OpenMenu(gGame, 0x29, 1, 1, 0, 0);
            return;
        }
        if (touchX >= 0xF && touchX <= 0x4B && touchY >= 0xD && touchY <= 0x19) {
            CRoomInfoMenu_ShowHelp(((u8 *) self), 0xA22);
        } else if (touchX >= 0xF && touchX <= 0x4B && touchY >= 0x25 && touchY <= 0x31) {
            if (Npc_IsRoomVacant(((s32) gState) + 0x21DC, *(u16 *) (((u8 *) self) + 0x30)) != 0) {
                CRoomInfoMenu_ShowHelp(((u8 *) self), 0xA24);
            } else {
                CRoomInfoMenu_ShowHelp(((u8 *) self), 0xA23);
            }
        } else if (touchX >= 0xF && touchX <= 0x4B && touchY >= 0x39 && touchY <= 0x45) {
            if (Npc_IsRoomVacant(((s32) gState) + 0x21DC, *(u16 *) (((u8 *) self) + 0x30)) == 0) {
                CRoomInfoMenu_ShowHelp(((u8 *) self), 0xA29);
            }
        } else if (touchX >= 0xF && touchX <= 0x4B && touchY >= 0x4D && touchY <= 0x59) {
            if (Npc_IsRoomVacant(((s32) gState) + 0x21DC, *(u16 *) (((u8 *) self) + 0x30)) == 0) {
                CRoomInfoMenu_ShowHelp(((u8 *) self), 0xA2B);
            }
        } else if (touchX >= 0xF && touchX <= 0x87 && touchY >= 0x61 && touchY <= 0x6D) {
            CRoomInfoMenu_ShowHelp(((u8 *) self), 0xA25);
        } else if (touchX >= 0xF && touchX <= 0x87 && touchY >= 0x75 && touchY <= 0x81) {
            CRoomInfoMenu_ShowHelp(((u8 *) self), 0xA26);
        } else if (touchX >= 0xF && touchX <= 0x87 && touchY >= 0x89 && touchY <= 0x95) {
            CRoomInfoMenu_ShowHelp(((u8 *) self), 0xA27);
        } else if (touchX >= 0xF && touchX <= 0x87 && touchY >= 0x9D && touchY <= 0xA9) {
            CRoomInfoMenu_ShowHelp(((u8 *) self), 0xA28);
        }
    }
    if ((((u32) (gStylus->touching << 0x1B)) >> 0x1F) != 0 && (s8) self->helpShown != 0 && self->helpDismissable != 0 &&
        self->helpJustOpened == 0) {
        self->helpShown = 0;
        Bg_ClearLayer(2);
        self->helpDismissable = 0;
        self->helpBlocksInput = 0;
        Text_SetLayer(data_ov012_0214a968);
    }
    if (self->helpJustOpened != 0) {
        self->helpJustOpened = 0;
    }
}
