/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
void *CActorCharacter_Ctor(void *, s32);
void *Mem_New(s32, s32, s32);
extern s32 data_027e0004;

/* Creates the actor (0x220 bytes) of the NPC with id npcId; it is hidden and paused if the game is. */
void *World_CreateNpc(void *unused, s32 npcId) {
    CActor *actor;
    s32 *flagsPtr;

    actor = Mem_New(0x220, 3, 4);
    if (actor != NULL) {
        actor = CActorCharacter_Ctor(actor, npcId);
    }
    flagsPtr  = (s32 *) &actor->flags;
    *flagsPtr = *flagsPtr | 4;
    if ((data_027e0004 & 8) != 8) {
        return actor;
    }
    *flagsPtr = *flagsPtr & ~1;
    *flagsPtr = *flagsPtr | 0x02000000;
    return actor;
}
