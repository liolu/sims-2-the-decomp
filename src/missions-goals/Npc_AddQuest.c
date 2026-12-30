/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 w[9];
} Blk9;

/* Copies quest quest (0x4C bytes) into the first of the ten free slots at npcList+0xA0C, activates it, numbers it
 * (+0x40) and marks the list modified (+0xD08). */
void Npc_AddQuest(NpcList *npcList, u8 *quest) {
    u8 i;
    s32 off;
    u8 *slotPtr;
    u8 *activeBase;
    u8 *serialBase;
    u8 *flagBase;
    u8 *hiPtr;
    s32 serial;

    for (i = 0; i < 10; i++) {
        off     = (s32) i * 0x4C;
        slotPtr = (u8 *) npcList + off;
        if (slotPtr[0xA41] == 0) {
            *(s32 *) (slotPtr + 0xA0C)  = *(s32 *) (quest + 0);
            *(s32 *) (slotPtr + 0xA10)  = *(s32 *) (quest + 4);
            *(Blk9 *) (slotPtr + 0xA14) = *(Blk9 *) (quest + 8);
            hiPtr                       = slotPtr + 0xA00;
            *(s32 *) (slotPtr + 0xA38)  = *(s32 *) (quest + 0x2C);
            *(u16 *) (hiPtr + 0x3C)     = *(u16 *) (quest + 0x30);
            *(u16 *) (hiPtr + 0x3E)     = *(u16 *) (quest + 0x32);
            activeBase                  = (u8 *) npcList + 0xA41;
            serialBase                  = (u8 *) npcList + 0xA4C;
            flagBase                    = (u8 *) npcList + 0xA50;
            slotPtr[0xA40]              = quest[0x34];
            activeBase[off]             = quest[0x35];
            slotPtr[0xA42]              = quest[0x36];
            *(s32 *) (slotPtr + 0xA44)  = *(s32 *) (quest + 0x38);
            *(u16 *) (hiPtr + 0x48)     = *(u16 *) (quest + 0x3C);
            *(s32 *) (serialBase + off) = *(s32 *) (quest + 0x40);
            flagBase[off]               = quest[0x44];
            *(s32 *) (slotPtr + 0xA54)  = *(s32 *) (quest + 0x48);
            activeBase[off]             = 1;
            serial                      = npcList->questSerial;
            npcList->questSerial        = serial + 1;
            *(s32 *) (serialBase + off) = serial;
            flagBase[off]               = 1;
            npcList->questsDirty        = 1;
            return;
        }
    }
}
