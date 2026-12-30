/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK Save_ReadBytes(void *, M2C_UNK);

/* Reads from the save the 57 NPC records, the rented rooms and the requests; a visitor (state 10) goes back to
 * state 0. */
void Npc_ReadSave(void *npcTable) {
    s32 questIndex;
    s32 roomIndex;
    s32 npcIndex;
    void *quest;
    void *rentedRoom;
    void *record;

    record   = npcTable;
    npcIndex = 0;
    do {
        Save_ReadBytes((u8 *) &((NpcRecord *) record)->mood, 1);
        Save_ReadBytes(record + 0x1B, 1);
        Save_ReadBytes(record + 0x1C, 1);
        Save_ReadBytes(record + 0x1D, 1);
        Save_ReadBytes((u8 *) &((NpcRecord *) record)->npcFlags, 1);
        Save_ReadBytes(record + 0x20, 4);
        Save_ReadBytes(record + 4, 1);
        Save_ReadBytes(record + 8, 1);
        Save_ReadBytes(record + 0xC, 1);
        Save_ReadBytes((u8 *) &((NpcRecord *) record)->npcState, 1);
        npcIndex += 1;
        if (((NpcRecord *) record)->npcState == 0xA) {
            ((NpcRecord *) record)->npcState = 0;
        }
        record += 0x2C;
    } while (npcIndex < 0x39);
    M2C_FIELD(npcTable, s8 *, 0xD04) = 0;
    Save_ReadBytes(npcTable + 0x9DC, 4);
    Save_ReadBytes(npcTable + 0x9E0, 4);
    roomIndex  = 0;
    rentedRoom = npcTable + 0x9E4;
    do {
        Save_ReadBytes(rentedRoom, 8);
        roomIndex += 1;
        rentedRoom += 8;
    } while (roomIndex < 5);
    questIndex = 0;
    quest      = npcTable + 0xA0C;
    do {
        Save_ReadBytes(quest, 0x4C);
        questIndex += 1;
        quest += 0x4C;
    } while (questIndex < 0xA);
}
