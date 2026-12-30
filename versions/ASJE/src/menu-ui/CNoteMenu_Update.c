/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK Sound_Play(s32);
M2C_UNK Game_OpenMenu(s32, s32, s32, s32, s32, s32);
extern u8 gPad;
extern u8 gGame;

/* Waits for the touch button or the A key, plays sound 0x160, then returns to main menu 0xC. */
void CNoteMenu_Update(CNoteMenu *self) {
    u8 *button = self->button;
    u8 f       = button[0x8C];

    button[0x8C] = 0;
    if (f == 0) {
        if ((*(u16 *) (*(u8 **) &gPad + 6) & 1) == 0) {
            return;
        }
    }
    Sound_Play(0x160);
    Game_OpenMenu(*(s32 *) &gGame, 0xC, 1, 0, 0, 0);
}
