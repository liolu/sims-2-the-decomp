/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Game_OpenMenu(s32, s32, M2C_UNK, s32, s32, s32);
M2C_UNK Video_Close(M2C_UNK *);
s32 Video_IsFinished(M2C_UNK *);
M2C_UNK Video_Update(M2C_UNK *, M2C_UNK);
extern s32 gGame;
extern M2C_UNK gVideoScreenMenuObject;
extern GameState *gState;

/* Advances the video; when it ends, opens menu +0x24 on the main screen and menu +0x28 on the other one, with room
 * State+0x50 if it is video 0. */
void CVideoScreenMenu_Update(CVideoScreenMenu *self) {
    Video_Update(&gVideoScreenMenuObject, 0);
    if (Video_IsFinished(&gVideoScreenMenuObject) == 0) {
        return;
    }
    Video_Close(&gVideoScreenMenuObject);
    if (self->videoIndex == 0) {
        Game_OpenMenu(gGame, self->nextMenu, 0, 0, (s32) gState->savedRoom, 0xF);
    } else {
        Game_OpenMenu(gGame, self->nextMenu, 0, 0, 0, 0);
    }
    Game_OpenMenu(gGame, self->nextSubMenu, 1, 0, 0, 0);
}
