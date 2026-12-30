/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
void Save_WriteBytes(void *, s32);

/* Writes to the save the mood, friendship, location and state of the 57 NPCs, then the 5 rented rooms and the 10
 * requests of 0x4C bytes. */
void Npc_WriteSave(u8 *npcTable) {
    s32 npcIndex;
    u8 *record;
    s32 roomIndex;
    s32 questIndex;
    s32 temp_r5;
    s32 temp_r6_2;
    s32 temp_r4;
    u8 *rentedRoom;
    u8 *quest;

    record   = npcTable;
    npcIndex = 0;
    do {
        Save_WriteBytes((u8 *) &((NpcRecord *) record)->mood, 1);
        Save_WriteBytes(record + 0x1B, 1);
        Save_WriteBytes(record + 0x1C, 1);
        Save_WriteBytes(record + 0x1D, 1);
        Save_WriteBytes((u8 *) &((NpcRecord *) record)->npcFlags, 1);
        Save_WriteBytes(record + 0x20, 4);
        Save_WriteBytes(record + 0x4, 1);
        Save_WriteBytes(record + 0x8, 1);
        Save_WriteBytes(record + 0xC, 1);
        Save_WriteBytes((u8 *) &((NpcRecord *) record)->npcState, 1);
        record += 0x2C;
        npcIndex++;
    } while (npcIndex < 0x39);
    Save_WriteBytes(npcTable + 0x9DC, 4);
    Save_WriteBytes(npcTable + 0x9E0, 4);
    roomIndex  = 0;
    rentedRoom = npcTable + 0x9E4;
    do {
        Save_WriteBytes(rentedRoom, 8);
        roomIndex++;
        rentedRoom += 8;
    } while (roomIndex < 5);
    questIndex = 0;
    quest      = npcTable + 0xA0C;
    do {
        Save_WriteBytes(quest, 0x4C);
        questIndex++;
        quest += 0x4C;
    } while (questIndex < 10);
}
