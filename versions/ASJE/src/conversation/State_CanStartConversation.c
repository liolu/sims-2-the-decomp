/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
extern u8 *gGame;
extern GameWorld *gWorld;
extern u32 data_027e0004;
s32 Game_HasPendingPopup(void *);
s32 CControllerManager_GetTopType(s32);
s32 Fade_IsAnyActive(void);

/* Returns 1 if a conversation can open: controls menu (12) shown, no message, fade or menu pending, and the player
 * under normal control (controller 7). */
s32 State_CanStartConversation(GameState *state) {
    CPopupManager *popups;
    u8 *q;
    s32 hero;

    if (Game_HasPendingPopup(gGame) == 0) {
        ((u8 *) popups) = gGame;
        if (popups->popupState == 0) {
            q = (u8 *) popups->menuBottom;
            if ((q != 0 ? *(s32 *) (q + 4) : 0x32) == 0xC) {
                if (*(s32 *) popups->requestTop == 0x32) {
                    if (*(s32 *) popups->requestBottom == 0x32) {
                        hero = (s32) gWorld->player;
                        if (hero != 0) {
                            if (CControllerManager_GetTopType(hero + 0xE0) == 7) {
                                if (state->unk_21D8 == 0 || state->unk_21B4 == -1) {
                                    if (Fade_IsAnyActive() == 0) {
                                        if ((data_027e0004 & 0x60) == 0) {
                                            return 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
