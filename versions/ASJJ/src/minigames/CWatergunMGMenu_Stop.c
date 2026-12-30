/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK ActorList_DestroyAll(s32);
M2C_UNK CControllerManager_SendMessage(s32, M2C_UNK, s8 *, M2C_UNK);
M2C_UNK Bg_ResetAllLayers();
M2C_UNK Input_ClearKeys(s32);
M2C_UNK Screen_DisableBlend();
extern s32 gPad;
extern GameWorld *gWorld;
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* Puts the water gun away: clears the keys, notifies the player with message 0x11, clears the backgrounds,
 * destroys the icons and turns off blending. */
void CWatergunMGMenu_Stop(void) {
    s8 data;
    s32 player;

    Input_ClearKeys(gPad);
    data = 0;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    player = (s32) gWorld->player;
    if (player != 0) {
        CControllerManager_SendMessage(player + 0x128, 0x11, &data, 2);
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Bg_ResetAllLayers();
    ActorList_DestroyAll((gScreen * 0x34) + (s32) &gActorLists);
    Screen_DisableBlend();
}
