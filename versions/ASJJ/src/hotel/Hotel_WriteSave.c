/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK Save_WriteBytes(s32, M2C_UNK);

/* Writes the hotel (State+0x4200) to the save, in the same order as the read: rooms, room bits, constructions,
 * furnace and statue. */
void Hotel_WriteSave(s32 arg0) {
    s32 slot;
    s32 room;
    room = arg0;
    slot = 0;
    do {
        Save_WriteBytes(room, 0x58);
        slot += 1;
        room += 0x58;
    } while (slot < 6);
    Save_WriteBytes(arg0 + 0x210, 5);
    Save_WriteBytes(arg0 + 0x218, 5);
    Save_WriteBytes(arg0 + 0x220, 0x84);
    Save_WriteBytes(arg0 + 0x2A4, 0x21);
    Save_WriteBytes(arg0 + 0x2C5, 1);
    Save_WriteBytes(arg0 + 0x2C6, 1);
    Save_WriteBytes(arg0 + 0x2C7, 1);
    Save_WriteBytes(arg0 + 0x2C8, 1);
    Save_WriteBytes(arg0 + 0x2CC, 4);
    Save_WriteBytes(arg0 + 0x336, 2);
    Save_WriteBytes(arg0 + 0x2D8, 1);
    Save_WriteBytes(arg0 + 0x2D9, 1);
    Save_WriteBytes(arg0 + 0x2DC, 4);
    Save_WriteBytes(arg0 + 0x2D0, 4);
    Save_WriteBytes(arg0 + 0x2D4, 4);
}
