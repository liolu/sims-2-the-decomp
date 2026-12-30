/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Slot02074bc0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Slot02074bc0;

typedef struct Unk02074bc0 {
    u8 unk0[0x10];
    Slot02074bc0 slots[5];
    u8 unk4C[4];
    s32 selected;
} Unk02074bc0;

/* Satisfies urge index (0 to 4): resets its counter and state, and cancels it if it was the current urge (+0x50). */
void Sanity_ClearUrge(Unk02074bc0 *sanity, s32 index) {
    sanity->slots[index].unk4 = 0;
    sanity->slots[index].unk0 = 0;
    sanity->slots[index].unk8 = 0;
    if (index == sanity->selected) {
        sanity->selected = -1;
    }
}
