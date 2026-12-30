/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gGame;
extern GameWorld *gWorld;
extern GameState *gState;
extern void *CScratchPlayMenu_CheckResult(u8 *);
extern void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
extern void Game_ShowPopup(s32, s32, s32, s32, s32, s32);
extern s32 State_SetInputLock(s32, s32, s32);
extern void Actor_PlayAnim(void *, s32, s32, s32, s32);

/* Scratch ticket loop: tests the result, shows the rules popup (0x13F) the first time, adds the prize at +0x10 to
 * the money when the popup closes, then returns to menu 0xC. */
void CScratchPlayMenu_Update(CScratchPlayMenu *self) {
    s32 *moneyPtr;
    u8 *c4;
    u8 closing;
    s32 shownPopup;
    s32 prize;

    *(void **) (((u8 *) self) + 0xD0) = CScratchPlayMenu_CheckResult(((u8 *) self));
    c4                                = self->exitButton;
    closing                           = c4[0x8C];
    c4[0x8C]                          = 0;
    if (closing != 0) {
        Game_OpenMenu((s32) gGame, 0xC, 1, 0, 0, 0);
    }
    if (self->rulesShown == 0) {
        Game_ShowPopup((s32) gGame, 0x13F, -1, 0, 0, 1);
        self->rulesShown = 1;
    }
    State_SetInputLock((s32) gWorld->player, 1, 0);
    Actor_PlayAnim(gWorld->player, 0, 1, 1, 0);
    closing                           = ((CPopupManager *) gGame)->unk_19;
    ((CPopupManager *) gGame)->unk_19 = 0;
    if (closing == 0) {
        return;
    }
    shownPopup = ((CPopupManager *) gGame)->popupId;
    if (shownPopup != 1) {
        goto l9a8;
    }
    prize    = self->prize;
    moneyPtr = (s32 *) &gState->money;
    *moneyPtr += prize;
    if (*moneyPtr > 0xF423F) {
        *moneyPtr = 0xF423F;
    } else if (*moneyPtr < 0) {
        *moneyPtr = 0;
    }
    if (prize > 0) {
        ((u8 *) moneyPtr)[0xC] = 1;
        moneyPtr[1] += prize;
        if (moneyPtr[1] > 0xF423F || moneyPtr[1] < 0) {
            moneyPtr[1] = 0xF423F;
        }
    } else {
        moneyPtr[2] -= prize;
        if (moneyPtr[2] > 0xF423F || moneyPtr[2] < 0) {
            moneyPtr[2] = 0xF423F;
        }
    }
    Game_OpenMenu((s32) gGame, 0xC, 1, 0, 0, 0);
    return;
l9a8:
    if (shownPopup != 2) {
        return;
    }
    Game_OpenMenu((s32) gGame, 0xC, 1, 0, 0, 0);
}
