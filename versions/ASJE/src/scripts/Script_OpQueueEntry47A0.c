/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
extern s32 gState;

/* Script command 0x40: adds to State+0x47A0 (two slots) an id among 0x8A, 0x8B, 0x8D, 0x139 according to p0; exact
 * role unknown. */
void Script_OpQueueEntry47A0(void *context, u8 *params) {
    u16 itemId;
    u8 code;
    s32 i;
    s32 j;
    GameState *stateBytes;
    code   = *params;
    itemId = 0;
    switch (code) {
        case 0x4F:
            itemId = 0x8A;
            break;
        case 0x50:
            itemId = 0x8B;
            break;
        case 0x52:
            itemId = 0x8D;
            break;
        case 0xFE:
            itemId = 0x139;
            break;
    }
    if (itemId == 0) {
        return;
    }
    ((u8 *) stateBytes) = (u8 *) gState;
    i                   = 0;
    do {
        if (itemId == ((u16 *) stateBytes->specialItems)[i]) {
            return;
        }
        i++;
    } while (i < 2);
    for (j = 0; j < 2; j++) {
        if (((u16 *) stateBytes->specialItems)[j] == 0) {
            ((u16 *) stateBytes->specialItems)[j] = itemId;
            return;
        }
    }
}
