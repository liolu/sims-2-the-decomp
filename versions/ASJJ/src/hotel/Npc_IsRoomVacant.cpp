/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" u8 *gState;

/* Returns 1 if roomId roomId is free; the penthouse (0x14) is always occupied during missions 1 to 3. */
extern "C" s32 Npc_IsRoomVacant(u8 *npcs, s32 roomId) {
    s32 vacant = 1;
    u32 slot;
    u8 *entry;
    if (roomId == 0x14) {
        u8 mission = (gState + 0x2000)[0xf80];
        if (mission == 1) {
            return 0;
        }
        if (mission == 2) {
            return 0;
        }
        if (mission == 3) {
            return 0;
        }
    }
    slot = 0;
    do {
        entry = npcs + (slot * 8);
        if (entry[0x9E8] != 0x3F) {
            if (roomId == *(s32 *) (entry + 0x9E4)) {
                vacant = 0;
                break;
            }
        }
        slot = (slot + 1) & 0xFF;
    } while (slot < 5);
    return vacant;
}
