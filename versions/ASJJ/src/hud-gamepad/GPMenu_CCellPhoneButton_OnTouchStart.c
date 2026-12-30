/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

u16 CControllerManager_GetTopType(void *);
void Sound_Play(s32);
void Phone_AnswerCall(void *);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);

extern void *gState;
extern void *gWorld;
extern s32 gGame;

/* Touch on the cell phone: if the player is free, opens the waiting call or the phone menu (menu 8) on the touch
 * screen. */
void GPMenu_CCellPhoneButton_OnTouchStart(u8 *self) {
    s32 player;
    void *state;

    if (*(s32 *) gState & 0x80) {
        return;
    }
    if ((((GPMenu_CCellPhoneButton *) self)->flags & 1) != 1) {
        return;
    }
    if (*(s32 *) ((u8 *) ((GPMenu_CCellPhoneButton *) self)->scale.x + 0x6C) != 0) {
        return;
    }
    player = (s32) ((GameWorld *) gWorld)->player;
    if (player == 0) {
        return;
    }
    if (CControllerManager_GetTopType((u8 *) player + 0xE0) != 7) {
        return;
    }
    if (*((u8 *) &((GameState *) gState)->unk_303D) == 0) {
        return;
    }
    Sound_Play(0x16A);
    state = gState;
    if (*((u8 *) state + 0x31c6) != 0) {
        Phone_AnswerCall((u8 *) &((GameState *) state)->unk_3038);
        return;
    }
    Game_OpenMenu(gGame, 8, 1, 0, 0, 0);
}
