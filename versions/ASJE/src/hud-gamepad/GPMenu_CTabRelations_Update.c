/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern u8 gState;
extern u8 gGame;
void GPMenu_CTabRelations_UpdatePortraits(void *);
void Game_ShowPopup(s32, s32, s32, s32, s32, s32);

/* Updates the Relations tab: the secret button opens the "Secret Info!" popup (text 0x19E + character) and marks
 * the secret as read. */
void GPMenu_CTabRelations_Update(GPMenu_CTabRelations *self) {
    u8 *button;
    s32 wasClicked;
    volatile s32 *npcRecord;
    s32 *arrow;

    button       = (u8 *) self->secretButton;
    wasClicked   = button[0x8C];
    button[0x8C] = 0;
    if (wasClicked != 0) {
        npcRecord = (volatile s32 *) (*(u32 *) &gState + 0x21dc + self->selectedNpcId * 0x2C);
        if ((npcRecord[5] & 2) != 0) {
            npcRecord[5] |= 4;
            Game_ShowPopup(*(s32 *) &gGame, self->selectedNpcId + 0x19e, 0x19d, 0, 0, 1);
        }
    }
    GPMenu_CTabRelations_UpdatePortraits(self);
    arrow = (s32 *) self->leftArrow;
    if (self->selectedIndex > 0) {
        arrow[1] |= 1;
    } else {
        arrow[1] &= ~1;
    }
    arrow = (s32 *) self->rightArrow;
    if (self->selectedIndex < self->npcCount - 1) {
        arrow[1] |= 1;
    } else {
        arrow[1] &= ~1;
    }
}
