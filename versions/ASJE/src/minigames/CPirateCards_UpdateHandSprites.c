/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CPirateCards_SwitchHandSprites(void *a, void *b, void *c);

/* On a change of player, removes the hidden hand and recreates the hand to show, on the same console or in network
 * play. */
void CPirateCards_UpdateHandSprites(CPirateCards *self) {
    u8 role;

    switch (*((u8 *) &self->opponentMode)) {
        case 1:
            if (*((u8 *) &self->curPlayer) == 0) {
                CPirateCards_SwitchHandSprites(self, (u8 *) self + 0x188, (u8 *) self + 0xC0);
            } else {
                CPirateCards_SwitchHandSprites(self, (u8 *) self + 0xC0, (u8 *) self + 0x188);
            }
            break;
        case 2:
            role = *((u8 *) &self->netRole);
            if (role == 1) {
                CPirateCards_SwitchHandSprites(self, (u8 *) self + 0xC0, (u8 *) self + 0xC0);
            } else if (role == 2) {
                CPirateCards_SwitchHandSprites(self, (u8 *) self + 0x188, (u8 *) self + 0x188);
            }
            break;
    }
}
