/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern s32 gState;
void Timestamp_Assign(void *a, void *b);
void PhoneMessage_Assign(void *a, void *b);

typedef struct {
    s32 w[9];
} B36;
typedef struct {
    s32 a;
    s32 b;
    B36 c;
    s32 x2c;
    u16 h30;
    u16 h32;
    u8 b34;
    u8 b35;
    u8 b36;
    s32 x38;
    u16 h3c;
    s32 x40;
    u8 b44;
    s32 x48;
} E;

/* Disables all active quests of NPC npcId among the 10 at State+0x2BE8 (0x4C bytes, NPC at +0x30, active at
 * +0x35). */
void NpcTask_CancelForNpc(s32 npcId) {
    u8 i;
    E copy;
    u8 *quest;
    u8 *slotPtr;
    s32 off;

    i = 0;
    do {
        off   = i * 0x4c;
        quest = (u8 *) gState + 0x2be8 + off;
        Timestamp_Assign(&copy.a, quest);
        Timestamp_Assign(&copy.b, quest + 4);
        PhoneMessage_Assign(&copy.c, quest + 8);
        copy.x2c = *(s32 *) (quest + 0x2c);
        copy.h30 = *(u16 *) (quest + 0x30);
        copy.h32 = *(u16 *) (quest + 0x32);
        copy.b34 = quest[0x34];
        copy.b35 = quest[0x35];
        copy.b36 = quest[0x36];
        copy.x38 = *(s32 *) (quest + 0x38);
        copy.h3c = *(u16 *) (quest + 0x3c);
        copy.x40 = *(s32 *) (quest + 0x40);
        copy.b44 = quest[0x44];
        copy.x48 = *(s32 *) (quest + 0x48);
        if (copy.b35 != 0 && copy.h30 == npcId) {
            slotPtr                    = (u8 *) gState + 0x21dc + off;
            copy.b35                   = 0;
            *(s32 *) (slotPtr + 0xa0c) = copy.a;
            *(s32 *) (slotPtr + 0xa10) = copy.b;
            *(B36 *) (slotPtr + 0xa14) = copy.c;
            *(s32 *) (slotPtr + 0xa38) = copy.x2c;
            *(u16 *) (slotPtr + 0xa3c) = copy.h30;
            *(u16 *) (slotPtr + 0xa3e) = copy.h32;
            slotPtr[0xa40]             = copy.b34;
            slotPtr[0xa41]             = copy.b35;
            slotPtr[0xa42]             = copy.b36;
            *(s32 *) (slotPtr + 0xa44) = copy.x38;
            *(u16 *) (slotPtr + 0xa48) = copy.h3c;
            *(s32 *) (slotPtr + 0xa4c) = copy.x40;
            slotPtr[0xa50]             = copy.b44;
            *(s32 *) (slotPtr + 0xa54) = copy.x48;
        }
        i = i + 1;
    } while (i < 10);
}
