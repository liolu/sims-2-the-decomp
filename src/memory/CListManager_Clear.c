/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void Mem_DeleteArray(s32);

/* Empties the list self and frees all its node blocks. */
void CListManager_Clear(CListManager *self) {
    u8 blockTotal;
    u8 i;

    blockTotal = (s32) * (u16 *) &self->capacity / (s32) (u8) self->blockSize;
    i          = 0;
    if (blockTotal != 0) {
        do {
            if (((s32 *) ((u8 *) self + 0xc))[i] != 0) {
                Mem_DeleteArray(((s32 *) ((u8 *) self + 0xc))[i]);
                ((s32 *) ((u8 *) self + 0xc))[i] = 0;
            }
            i += 1;
        } while ((u32) i < (u32) blockTotal);
    }
    self->tail                   = 0;
    *(s32 *) (((u8 *) self) + 4) = *(s32 *) (((u8 *) self) + 8);
    self->capacity               = 0;
    self->count                  = 0;
    self->unk_2E                 = 0;
    self->blockCount             = 0;
    self->heapId                 = 2;
}
