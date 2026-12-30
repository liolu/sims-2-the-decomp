/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_DeleteArray();

/* Frees the 0x800 byte buffer (+8) holding the room's script and entrance tables. */
void *RoomScripts_Dtor(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 8) != 0) {
        Mem_DeleteArray();
        M2C_FIELD(arg0, s32 *, 8)   = 0;
        M2C_FIELD(arg0, s32 *, 0xC) = 0;
    }
    return arg0;
}
