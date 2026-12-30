/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void *gGame;

void Sound_Play(s32);
void Game_OpenMenu(void *, s32, s32, s32, s32, s32);
void Game_ShowPopup(void *, s32, s32, s32, s32, s32);
s32 PM_GetBackLight(s32 *, s32 *);
void PM_SetBackLight(s32, s32);

/* Handles the Options tab: save (menu 0x1A), quit (confirmation 0x41 then title screen 0x18) and turning the
 * backlight on or off. */
void GPMenu_CTabOptions_Update(GPMenu_CTabOptions *self) {
    s32 lightTop;
    s32 lightBottom;
    u8 *button;
    CPopupManager *popup;
    s32 wasClicked;
    s32 newLightTop;
    u8 popupDone;

    button       = self->saveButton;
    popup        = gGame;
    wasClicked   = button[0x8C];
    button[0x8C] = 0;
    if (wasClicked != 0) {
        Sound_Play(0x159);
        Game_OpenMenu(gGame, 0x1A, 1, 0, 0, 0);
    }
    button       = self->quitButton;
    wasClicked   = button[0x8C];
    button[0x8C] = 0;
    if (wasClicked != 0) {
        Sound_Play(0x159);
        Game_ShowPopup(popup, 0x41, -1, 2, 0, 1);
    }
    button       = self->backlightButton;
    wasClicked   = button[0x8C];
    button[0x8C] = 0;
    if (wasClicked != 0) {
        Sound_Play(0x159);
        if (PM_GetBackLight(&lightTop, &lightBottom) != 2) {
            newLightTop = (lightTop == 0) ? 1 : 0;
            lightTop    = newLightTop;
            lightBottom = (lightBottom == 0) ? 1 : 0;
            PM_SetBackLight(0, newLightTop);
            PM_SetBackLight(1, lightBottom);
        }
    }
    popupDone            = ((u8 *) popup)[0x19];
    ((u8 *) popup)[0x19] = 0;
    if (popupDone == 0) {
        return;
    }
    if (popup->popupResult != 1) {
        return;
    }
    Game_OpenMenu(gGame, 0x18, 0, 0, 0, 0);
    Game_OpenMenu(gGame, 0, 1, 0, 0, 0);
}
