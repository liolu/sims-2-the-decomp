/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK CPirateCards_UpdateStatusText(s32);
M2C_UNK CActorSprite_SetPriority(void *, M2C_UNK);

/* On each state change, releases the 10 cards of both hands, puts them back in place and updates the instruction. */
void CPirateCards_ResetHands(s32 game) {
    volatile s32 w[4];
    u8 slotIndex;
    u8 *slot;
    s32 v;

    slotIndex = 0;
    do {
        slot                  = (u8 *) game + (slotIndex * 0x14);
        *(s8 *) (slot + 0xD0) = 0;
        if (*(void **) (slot + 0xC4) != NULL) {
            CActorSprite_SetPriority(*(void **) (slot + 0xC4), 1);
            v                                                 = *(s32 *) (slot + 0xC8);
            w[0]                                              = v;
            *(s32 *) ((u8 *) *(void **) (slot + 0xC4) + 0x50) = v;
            v                                                 = *(s32 *) (slot + 0xCC);
            w[1]                                              = v;
            *(s32 *) ((u8 *) *(void **) (slot + 0xC4) + 0x54) = v;
        }
        *(s8 *) (slot + 0x198) = 0;
        if (*(void **) (slot + 0x18C) != NULL) {
            CActorSprite_SetPriority(*(void **) (slot + 0x18C), 1);
            v                                                  = *(s32 *) (slot + 0x190);
            w[2]                                               = v;
            *(s32 *) ((u8 *) *(void **) (slot + 0x18C) + 0x50) = v;
            v                                                  = *(s32 *) (slot + 0x194);
            w[3]                                               = v;
            *(s32 *) ((u8 *) *(void **) (slot + 0x18C) + 0x54) = v;
        }
        slotIndex += 1;
    } while ((u32) slotIndex < 0xAU);
    *(s32 *) ((u8 *) game + 0x2DC) = -1;
    CPirateCards_UpdateStatusText(game);
}
