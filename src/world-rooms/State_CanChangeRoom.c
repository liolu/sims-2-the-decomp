/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 *gGame;
extern s32 data_027e0004;
s32 Game_HasPendingPopup(u8 *);

/* Returns 1 if the player may change room: no message, no pending menu, not in placement mode (menu 0x14),
 * controls free (bit 0x80 of State+0). */
s32 State_CanChangeRoom(s32 *state) {
    u8 *popups;
    u8 *q;
    s32 menuType;
    if (Game_HasPendingPopup(gGame) != 0 || (popups = gGame, *(s32 *) (popups + 8) != 0) ||
        *(s32 *) (popups + 0xE10) != 0x32 ||
        ((q = *(u8 **) (popups + 0xDAC), menuType = (q != 0) ? *(s32 *) (q + 4) : 0x32) == 0x14) || (*state & 0x80) != 0 ||
        (data_027e0004 & 0x40) == 0x40) {
        return 0;
    }
    return 1;
}
