/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s32 State_GetFlag(void *, s32);
s32 Hotel_IsRoomBuilt(void *, s32);
s32 Hotel_IsRoomUnlocked(void *, s32);
u16 *Hotel_GetRoomInfo(s32);
extern GameState *gState;

/* Fills the list +0x4C (count +0x40) of rooms that can be bought; with flag 9 set, only room 4 (casino) while it
 * is missing; the others require flag 0x13. */
void CBuildMenu_BuildRoomList(void *self) {
    u8 *menu = (u8 *) self;
    s32 i;
    s32 *countPtr;
    s32 slot;
    s32 oldCount;

    ((CBuildMenu *) menu)->roomCount = 0;
    if (State_GetFlag(gState, 9) != 0 && Hotel_IsRoomBuilt(gState->hotel, 4) == 0) {
        slot                              = ((CBuildMenu *) menu)->roomCount;
        ((CBuildMenu *) menu)->roomCount  = slot + 1;
        *(s32 *) (menu + 0x4C + slot * 4) = 4;
        return;
    }
    if (State_GetFlag(gState, 0x13) == 0) {
        return;
    }
    i = 0;
    do {
        if (Hotel_GetRoomInfo(i)[0] != 0 && Hotel_IsRoomUnlocked(gState->hotel, i) != 0 &&
            Hotel_IsRoomBuilt(gState->hotel, i) == 0 &&
            *((s32 *) ((u8 *) gState + 0x4008) + i + 0x106) < *(s32 *) ((u8 *) gState + 0x4008 + 0x80C)) {
            countPtr                          = (s32 *) &((CBuildMenu *) menu)->roomCount;
            oldCount                          = *countPtr;
            slot                              = ((CBuildMenu *) menu)->roomCount;
            *countPtr                         = oldCount + 1;
            *(s32 *) (menu + 0x4C + slot * 4) = i;
        }
        i++;
    } while (i < 0x21);
}
