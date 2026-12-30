#include "m2c.h"

M2C_UNK ActorList_UpdateAndDraw(s32, M2C_UNK);
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* Updates and draws the actor list of the current screen (gActorLists, 0x34 bytes per screen). */
void ActorList_UpdateCurrentScreen(void) {
    ActorList_UpdateAndDraw((gScreen * 0x34) + (s32) &gActorLists, 1);
}
