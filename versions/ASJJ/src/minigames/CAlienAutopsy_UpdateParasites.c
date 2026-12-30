/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

u32 Random_GetUpTo(u16);
M2C_UNK CAlienAutopsy_SetButtonState(void *, M2C_UNK, M2C_UNK);
M2C_UNK CAlienAutopsy_UpdateParasite(void *, s32);
M2C_UNK CAlienAutopsy_SpawnParasite(void *);

/* Spawns parasites at random, more and more often (+0xC9F0 goes down from 5000 to 50), updates the 8 and turns off
 * the alert if none is eating. */
void CAlienAutopsy_UpdateParasites(CAlienAutopsy *self) {
    s32 i;
    s32 anyEating;
    u8 *slotPtr;
    u32 spawnDelay;

    anyEating = 0;
    if ((u8) self->state <= 2) {
        spawnDelay = self->spawnDelay;
        if (spawnDelay > 0x32) {
            self->spawnDelay = spawnDelay - 1;
        }
        if (Random_GetUpTo((u16) * (u32 *) &self->spawnDelay) < 0xA) {
            CAlienAutopsy_SpawnParasite(self);
        }
    }
    slotPtr = ((u8 *) self);
    i       = 0;
    do {
        if (*(s32 *) (slotPtr + 0x58) != 0) {
            CAlienAutopsy_UpdateParasite(self, i);
            if (*(u8 *) (slotPtr + 0x6C) == 1) {
                anyEating = 1;
            }
        }
        i += 1;
        slotPtr += 0x18;
    } while (i < 8);
    if (anyEating != 0) {
        return;
    }
    if (self->alertState != 2) {
        return;
    }
    CAlienAutopsy_SetButtonState(self, 7, 0);
}
