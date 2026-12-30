/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_KillByType(s32, M2C_UNK, M2C_UNK);
M2C_UNK ActorList_DestroyAll(s32);
M2C_UNK Bg_ResetAllLayers();
M2C_UNK Screen_DisableBlend();
extern GameWorld *gWorld;
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* Closes the crime-fighting screen: clears the layers, destroys the sprites and removes the hero's type 0x32
 * controller. */
void CCrimeMGMenu_Stop(void) {
    s32 player;

    Bg_ResetAllLayers();
    ActorList_DestroyAll((gScreen * 0x34) + (s32) &gActorLists);
    Screen_DisableBlend();
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    player = (s32) gWorld->player;
    if (player != 0) {
        CControllerManager_KillByType(player + 0xE0, 0x32, 1);
    }
    if (gScreen == 0) {
        gScreen = 1;
        return;
    }
    gScreen = 0;
}
