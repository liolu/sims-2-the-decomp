/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK Game_OpenMenu(s32, M2C_UNK, M2C_UNK, s32, s32, s32);
M2C_UNK Sound_Play(M2C_UNK);
void CBuildMenu_UpdateConfirm(void *);
void CBuildMenu_UpdateRoomList(void *);
extern s32 gGame;

/* Handles the exit button of the construction menu then the active page according to +0x48: 0 room list, 1
 * purchase confirmation. */
void CBuildMenu_Update(CBuildMenu *self) {
    s32 temp_r1;
    u8 clicked;
    void *button;

    button                        = self->exitButton;
    clicked                       = M2C_FIELD(button, u8 *, 0x8C);
    M2C_FIELD(button, u8 *, 0x8C) = 0U;
    if (clicked != 0) {
        Sound_Play(0x160);
        Game_OpenMenu(gGame, 0xC, 1, 0, 0, 0);
        return;
    }
    temp_r1 = self->page;
    switch (temp_r1) {
        case 0:
            CBuildMenu_UpdateRoomList(self);
            return;
        case 1:
            CBuildMenu_UpdateConfirm(self);
            return;
    }
}
