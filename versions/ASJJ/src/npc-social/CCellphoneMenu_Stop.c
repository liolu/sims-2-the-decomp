/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK State_SetInputLock(s32, M2C_UNK, M2C_UNK);
M2C_UNK ActorList_DestroyAll(s32);
M2C_UNK Actor_PlayAnim(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);
M2C_UNK Bg_ResetAllLayers();
M2C_UNK Screen_DisableBlend();
M2C_UNK Sound_Play(M2C_UNK);
extern GameState *gState;
extern GameWorld *gWorld;
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* Puts the phone away: destroys its sprites, clears State+0x303C (phone open), plays sound 0xE6 and animation
 * 0xC7, then gives control back to the player. */
void CCellphoneMenu_Stop(void) {
    ActorList_DestroyAll((gScreen * 0x34) + (s32) &gActorLists);
    Screen_DisableBlend();
    gState->unk_303C = 0;
    Sound_Play(0xE6);
    Bg_ResetAllLayers();
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Actor_PlayAnim((s32) gWorld->player, 0xC7, 0, 1, 0);
    State_SetInputLock((s32) gWorld->player, 0, 0);
    if (gScreen == 0) {
        gScreen = 1;
        return;
    }
    gScreen = 0;
}
