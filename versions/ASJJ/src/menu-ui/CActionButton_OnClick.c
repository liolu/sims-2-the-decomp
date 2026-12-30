/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Game_ShowPopup(s32, s32, s32, s32, s32, s32);
extern s32 gGame;

/* Click on a button of the spam menu: button 1 quits, button 2 asks confirmation (texts 0x983 and 0x982) before
 * sending. */
void CActionButton_OnClick(CActionButton *self) {
    u16 buttonId;
    u8 *temp_r1;
    s32 two;

    buttonId = self->id;
    temp_r1  = (u8 *) self->scale.x;
    if (*(s32 *) (temp_r1 + 0x70) != 0) {
        return;
    }
    if (buttonId == 1) {
        *(s32 *) (temp_r1 + 0x70) = 1;
        return;
    }
    two                       = 2;
    *(s32 *) (temp_r1 + 0x70) = two;
    Game_ShowPopup(gGame, 0x983, 0x982, two, 0, 1);
}
