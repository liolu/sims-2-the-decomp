/* compiler: 1.2/sp2p3 */
#include "game.h"

/* Draws one or two buttons of 3x3 tiles into the message map of self; pressedIndex = button shown pressed (0, 1),
 * 3 = none. Mode +0x10 gives the buttons present. */
void CPopupManager_DrawButtons(CPopupManager *self, s32 arg1, s32 pressedIndex) {
    // DECL-BEGIN
    s32 buttonMask;
    s32 i;
    s32 tileOffset;
    s32 tileIndex;
    s32 tileRow;
    u16 *tileDest;
    s32 k;
    s32 column;
    s32 row;
    s32 isDown;
    // DECL-END
    s32 zero = 0;
    s32 one  = 1;
    s32 *pm  = (s32 *) &self->popupButtons;
    if (*pm == 2) {
        buttonMask = 3;
    } else {
        buttonMask = 1 << *pm;
    }
    tileOffset = i = 0;
    for (; i <= 1; i++) {
        if ((i + 1) & buttonMask) {
            if (self->popupButtons == 2) {
                if (i == 0) {
                    column = (self->unk_550 >> 5) - 1;
                } else {
                    column = (self->unk_550 >> 5) * 3 - 2;
                }
            } else {
                column = (self->unk_550 >> 4) - 1;
            }
            isDown    = (i == pressedIndex) ? one : zero;
            tileRow   = self->unk_554;
            tileIndex = isDown * 9 + tileOffset + 0x13;
            for (; tileRow < self->unk_554 + 3; tileRow++) {
                row      = tileRow << 5;
                tileDest = (u16 *) ((u8 *) self + 0x558 + row * 2 + column * 2);
                for (k = 0; k < 3; k++) {
                    *tileDest++ = (self->unk_D9C + tileIndex) | (self->unk_DA0 << 12);
                    tileIndex++;
                }
            }
        }
        tileOffset += 0x12;
    }
}
