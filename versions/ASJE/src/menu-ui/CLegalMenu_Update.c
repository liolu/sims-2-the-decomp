/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 Game_OpenMenu();
extern void *gPad;
extern s32 gGame;

/* Waits for the end of delay +0x18 or a key press, then opens menus 0x18 and 0x2E on both screens. */
s32 CLegalMenu_Update(CLegalMenu *self) {
    s32 keys;

    self->delayFrames = (s32) (self->delayFrames - 1);
    if (self->delayFrames != 0) {
        keys = M2C_FIELD(gPad, u16 *, 2) & 0x2FFF;
        if (keys == 0) {
            return keys;
        }
    }
    Game_OpenMenu(gGame, 0x18, 0, 0, 0, 0);
    return Game_OpenMenu(gGame, 0x2E, 1, 0, 0, 0);
}
