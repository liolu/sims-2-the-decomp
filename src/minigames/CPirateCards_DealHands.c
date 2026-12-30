/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK CPirateCards_DrawCard(void *, void *, void *, s32, s32);

/* Deals 8 cards to each hand; the opponent's hand stays face down and the cards are hidden for the animation. */
void CPirateCards_DealHands(void *self) {
    s32 faceUp;
    s32 faceUpOpp;
    u8 temp_r0;
    u8 var_r3;
    u8 var_r3_2;
    void *temp_r2;
    void *temp_r2_2;

    faceUp = 1;
    if ((((CPirateCards *) self)->netRole == 2) ||
        ((((CPirateCards *) self)->opponentMode == 1) && (((CPirateCards *) self)->winner == 0))) {
        faceUp = 0;
    }
    CPirateCards_DrawCard(self, self + 0x24, self + 0xC0, faceUp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0xC0, faceUp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0xC0, faceUp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0xC0, faceUp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0xC0, faceUp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0xC0, faceUp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0xC0, faceUp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0xC0, faceUp, 1);
    if ((faceUp == 0) || (temp_r0 = ((CPirateCards *) self)->netRole, (temp_r0 == 0)) ||
        ((temp_r0 == 1) && (((CPirateCards *) self)->winner == 1)) || (((CPirateCards *) self)->winner == 2)) {
        var_r3 = 0;
        do {
            temp_r2 = M2C_FIELD(((var_r3 * 0x14) + (s32) self), void **, 0xC4);
            if (temp_r2 != NULL) {
                M2C_FIELD(temp_r2, s32 *, 4) = (s32) (M2C_FIELD(temp_r2, s32 *, 4) & ~1);
            }
            var_r3 += 1;
        } while ((u32) var_r3 < 0xAU);
    }
    faceUpOpp = 0;
    if ((((CPirateCards *) self)->netRole == 2) ||
        ((((CPirateCards *) self)->opponentMode == 1) && (((CPirateCards *) self)->winner == 0))) {
        faceUpOpp = 1;
    }
    CPirateCards_DrawCard(self, self + 0x24, self + 0x188, faceUpOpp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0x188, faceUpOpp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0x188, faceUpOpp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0x188, faceUpOpp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0x188, faceUpOpp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0x188, faceUpOpp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0x188, faceUpOpp, 1);
    CPirateCards_DrawCard(self, self + 0x24, self + 0x188, faceUpOpp, 1);
    if ((faceUpOpp != 0) && (((CPirateCards *) self)->winner != 0)) {
        return;
    }
    var_r3_2 = 0;
    do {
        temp_r2_2 = M2C_FIELD(((var_r3_2 * 0x14) + (s32) self), void **, 0x18C);
        if (temp_r2_2 != NULL) {
            M2C_FIELD(temp_r2_2, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_2, s32 *, 4) & ~1);
        }
        var_r3_2 += 1;
    } while ((u32) var_r3_2 < 0xAU);
}
