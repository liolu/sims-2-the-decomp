#include "m2c.h"

M2C_UNK ActorList_DestroyAll(s32);
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* Closes the wireless lobby by destroying all actors (icons) of the current screen; the session stays open. */
void CWirelessLobby_Stop(void) {
    ActorList_DestroyAll((gScreen * 0x34) + (s32) &gActorLists);
}
