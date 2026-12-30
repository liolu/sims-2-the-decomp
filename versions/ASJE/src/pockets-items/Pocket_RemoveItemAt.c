/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Removes the object at pocket slot slot, shifts the following ones and lowers the object count (State+0x215C). */
void Pocket_RemoveItemAt(u8 *player, s32 slot) {
    volatile s32 scratch[1];
    s32 n;
    s32 nextSlot;

    if (slot < *(s32 *) (player + 0x2144) - 1) {
        do {
            nextSlot                            = slot + 1;
            *(u16 *) (player + slot * 2 + 0x10) = *(u16 *) (player + nextSlot * 2 + 0x10);
            slot                                = nextSlot;
        } while (slot < *(s32 *) (player + 0x2144) - 1);
    }
    *(s32 *) (player + 0x2000 + 0x144) -= 1;
    *(u8 *) (player + 0x2000 + 0x141) = 1;
}
