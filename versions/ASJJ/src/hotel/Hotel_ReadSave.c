/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK Save_ReadBytes(s32, M2C_UNK);

/* Reads the hotel (State+0x4200) back from the save: 6 furnished rooms, rooms available and built, construction
 * ends, furnace and statue. */
void Hotel_ReadSave(s32 arg0) {
    s32 slot;
    s32 room;
    room = arg0;
    slot = 0;
    do {
        Save_ReadBytes(room, 0x58);
        slot += 1;
        room += 0x58;
    } while (slot < 6);
    Save_ReadBytes(arg0 + 0x210, 5);
    Save_ReadBytes(arg0 + 0x218, 5);
    Save_ReadBytes(arg0 + 0x220, 0x84);
    Save_ReadBytes(arg0 + 0x2A4, 0x21);
    Save_ReadBytes(arg0 + 0x2C5, 1);
    Save_ReadBytes(arg0 + 0x2C6, 1);
    Save_ReadBytes(arg0 + 0x2C7, 1);
    Save_ReadBytes(arg0 + 0x2C8, 1);
    Save_ReadBytes(arg0 + 0x2CC, 4);
    Save_ReadBytes(arg0 + 0x336, 2);
    Save_ReadBytes(arg0 + 0x2D8, 1);
    Save_ReadBytes(arg0 + 0x2D9, 1);
    Save_ReadBytes(arg0 + 0x2DC, 4);
    Save_ReadBytes(arg0 + 0x2D0, 4);
    Save_ReadBytes(arg0 + 0x2D4, 4);
}
