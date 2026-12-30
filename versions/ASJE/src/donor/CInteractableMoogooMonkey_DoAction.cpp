/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
/* func_02094c88 from sims-2-the/src/auto/func_02094c88.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef s32 M2C_UNK;
extern "C" {
extern M2C_UNK Actor_FaceActor(void *, void *, s32);
extern M2C_UNK Game_OpenMenu(void *, s32, s32, s32, s32, s32);
extern GameWorld *gWorld;
extern void *gGame;

/* Turns the player toward the table, then opens menu 0x17 CMooGooIntro, the introduction of the Moogoo Monkey card
 * game. */
s32 CInteractableMoogooMonkey_DoAction(CInteractableMoogooMonkey *self) {
    Actor_FaceActor((void *) gWorld->player, (void *) self->actor, 0);
    Game_OpenMenu(gGame, 0x17, 1, 0, 0, 0);
    return 6;
}
}
