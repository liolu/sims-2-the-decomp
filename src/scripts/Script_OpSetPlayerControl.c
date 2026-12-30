/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_KillByType(s32, M2C_UNK, M2C_UNK);
s32 CControllerManager_HasController(s32, M2C_UNK, M2C_UNK);
extern CPopupManager *gGame;
extern s32 *gState;
extern GameWorld *gWorld;

/* Script command 0x12: p0 = 0 locks the player (bits 0x40 and 0x80 of State, movement stopped), 1 gives control
 * back. */
void Script_OpSetPlayerControl(s32 context, u8 *params) {
    s32 lockBit;
    s32 menuId;
    u8 lockInput;
    void *menuBottom;

    lockInput = *params ^ 1;
    if (lockInput != 0) {
        if (CControllerManager_HasController((s32) gWorld->player + 0xE0, 0x13, 0) != 0) {
            CControllerManager_KillByType((s32) gWorld->player + 0xE0, 0x13, 0);
        } else if (CControllerManager_HasController((s32) gWorld->player + 0xE0, 0x11, 0) != 0) {
            CControllerManager_KillByType((s32) gWorld->player + 0xE0, 0x11, 0);
        } else if (CControllerManager_HasController((s32) gWorld->player + 0xE0, 0x12, 0) != 0) {
            CControllerManager_KillByType((s32) gWorld->player + 0xE0, 0x12, 0);
        }
    }
    if (lockInput != 0) {
        lockBit = 1;
    } else {
        lockBit = 0;
    }
    *gState    = (*gState & ~0x40) | (lockBit << 6);
    *gState    = (*gState & ~0x80) | (lockBit << 7);
    menuBottom = gGame->menuBottom;
    if (menuBottom != NULL) {
        menuId = M2C_FIELD(menuBottom, s32 *, 4);
    } else {
        menuId = 0x32;
    }
    if (menuId != 0xC) {
        return;
    }
    if (lockInput != 0) {
        M2C_FIELD(menuBottom, s32 *, 0x6C) = 2;
        return;
    }
    M2C_FIELD(menuBottom, s32 *, 0x6C) = 0;
}
