/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ActorList_DestroyAll(s32);
M2C_UNK Bg_ResetAllLayers();
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* Closes the spam menu: clears the backgrounds and destroys every sprite of the current screen. */
void CSpamMenu_Stop(void) {
    Bg_ResetAllLayers();
    ActorList_DestroyAll((gScreen * 0x34) + (s32) &gActorLists);
}
