/* compiler: 1.2/sp2p3 */
#include "classes.h"

typedef s32 M2C_UNK;
M2C_UNK CPirateCards_PlayCards();
s32 CPirateCards_FindPlayableCards();

/* Looks for a playable card in the opponent's hand, selects all those of the same pirate and plays them; otherwise
 * goes to state 2 (discard). */
void CPirateCards_ChooseAiPlay(void *self) {
    s32 temp_lr;
    unsigned int new_var;
    u16 *temp_ip;
    u16 temp_r3;
    u8 var_r5;
    *((s32 *) (((s8 *) self) + 0x2DC)) = -1;
    if (CPirateCards_FindPlayableCards(self, self + 0x188, 1) != 0) {
        if ((*((s32 *) (((s8 *) self) + 0x2DC))) == (-1)) {
            return;
        }
        new_var = 0x14;
        var_r5  = 0;
        do {
            temp_lr = (var_r5 * new_var) + ((s32) self);
            temp_ip = *((u16 **) (((s8 *) temp_lr) + 0x188));
            if (temp_ip != ((void *) 0)) {
                temp_r3 = *(*((u16 **) (((s8 *) (((*((s32 *) (((s8 *) self) + 0x2DC))) * new_var) + ((s32) self))) + 0x188)));
                if ((((u32) temp_r3) <= 7U) && (temp_r3 == (*temp_ip))) {
                    *((s8 *) (((s8 *) temp_lr) + 0x198)) = 1;
                }
            }
            var_r5 += 1;
        } while (((u32) var_r5) < 0xAU);
        CPirateCards_PlayCards(self, self + 0x188, (u8) (*((s32 *) (((s8 *) self) + 0x2DC))));
        return;
    }
    *((s8 *) &((CPirateCards *) self)->phase) = 2;
}
