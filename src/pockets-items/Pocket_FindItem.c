/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Searches object object in the pockets (u16 at State+0x28); returns its slot 0 to 5, or 6 if absent. */
s32 Pocket_FindItem(u8 *player, u32 object) {
    s32 i;
    s32 count;
    u32 wanted;

    count = *(s32 *) (player + 0x2144);
    i     = 0;
    if (count > 0) {
        wanted = (u16) object;
        do {
            if (wanted == ((u16 *) player)[8 + i]) {
                return i;
            }
            i++;
        } while (i < count);
    }
    return 6;
}
