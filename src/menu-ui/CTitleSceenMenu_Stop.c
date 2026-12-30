/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ActorList_DestroyAll(s32);
M2C_UNK Bg_ResetAllLayers();
M2C_UNK Screen_DisableBlend();
M2C_UNK Text_SetFont(M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* Closes the title screen: resets the backgrounds and blending of both screens, then destroys the actors of the
 * button screen. */
void CTitleSceenMenu_Stop(void) {
    Bg_ResetAllLayers();
    Screen_DisableBlend();
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Bg_ResetAllLayers();
    Screen_DisableBlend();
    ActorList_DestroyAll((gScreen * 0x34) + (s32) &gActorLists);
    Text_SetFont(3, 0, 0);
    if (gScreen == 0) {
        gScreen = 1;
        return;
    }
    gScreen = 0;
}
