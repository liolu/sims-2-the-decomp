/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern M2C_UNK State_SetInputLock(s32, s32, s32);
extern M2C_UNK ActorList_DestroyAll(s32);
extern M2C_UNK Bg_ResetAllLayers();
extern M2C_UNK Mem_Free(s32);
extern GameWorld *gWorld;
extern s32 gScreen;
extern u8 gActorLists;

/* Closes the scratch card game: gives control back to the player, frees the buffer at +0xD4, clears the
 * backgrounds and destroys the screen's actors. */
void CScratchPlayMenu_Stop(CScratchPlayMenu *self) {
    u16 slot;
    u8 *slotPtr;

    State_SetInputLock((s32) gWorld->player, 0, 0);
    Mem_Free((s32) self->scratchBuffer);
    self->scratchBuffer = 0;
    Bg_ResetAllLayers();
    slot = 0;
    do {
        slotPtr = (u8 *) self + (slot * 4);
        if (*(s32 *) (slotPtr + 0x84) != 0) {
            *(s32 *) (slotPtr + 0x84) = 0;
        }
        slot += 1;
    } while (slot < 8);
    ActorList_DestroyAll(gScreen * 0x34 + (s32) &gActorLists);
}
