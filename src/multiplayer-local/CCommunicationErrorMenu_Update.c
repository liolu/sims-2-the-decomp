/* compiler: 1.2/sp2p3  */
#include "m2c.h"

u32 Bg_ResetAllLayers();
M2C_UNK Game_OpenMenu(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
extern void *gGame;
extern u8 *gStylus;

/* Waits for a stylus touch, then opens the title screen (menu 0x18) and menu 0 on the other screen, and resets the
 * backgrounds. */
u32 CCommunicationErrorMenu_Update(void) {
    u32 touching;

    touching = (u32) (*gStylus << 0x1B) >> 0x1F;
    if (touching == 0) {
        return touching;
    }
    if (M2C_FIELD(gGame, s32 *, 0xE10) != 0x32) {
        return (u32) gGame;
    }
    Game_OpenMenu(gGame, 0x18, 0, 0, 0, 0);
    Game_OpenMenu(gGame, 0, 1, 0, 0, 0);
    return Bg_ResetAllLayers();
}
