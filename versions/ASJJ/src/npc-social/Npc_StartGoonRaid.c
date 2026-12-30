/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u16 data_02132360[];
extern u8 gNpcVoiceSounds[];
extern u8 gState[];
extern u8 gWorld[];

s32 Random_GetRange(s32, s32);
s32 State_GetFlag(void *, s32);
void NpcTask_AddAlienGoons(u8);
void NpcTask_AddRobotGoons(u8);
void NpcTask_AddJimmyGoons(u8);
void NpcTask_AddCrimeSpreeBob(u8);
void Phone_ReceiveCall(void *, s32, s32, s32, s32, s32);

/* Randomly triggers an attack in one of rooms 5, 13, 3, 2 and 19: Jimmy's gang (0x907), robots (0x908), aliens
 * (0x909) or Crime Spree Bob (0x90A), with a call from the concierge. */
void Npc_StartGoonRaid(u8 *table) {
    u16 rooms[5];
    u16 pick;
    u16 room;
    s32 textId;
    s32 voiceSound;
    u32 gang;
    u8 *state;
    u8 *date;
    u8 mood;

    rooms[0] = data_02132360[0];
    rooms[1] = data_02132360[1];
    rooms[2] = data_02132360[2];
    rooms[3] = data_02132360[3];
    rooms[4] = data_02132360[4];
    pick     = (u16) Random_GetRange(0, 4);
    if (State_GetFlag(*(u8 **) gState, 0x56) != 0) {
        return;
    }
    if (pick == 0xD) {
        if (((u8 *) *(u8 **) gState)[0x2f80] != 4) {
            return;
        }
    }
    room = rooms[pick];
    if (room == *(s32 *) (*(u8 **) gWorld + 0xF4)) {
        return;
    }
    gang   = (u32) Random_GetRange(0, 3);
    textId = 0;
    switch (gang) {
        case 0:
            NpcTask_AddJimmyGoons((u8) room);
            textId = 0x907;
            break;
        case 1:
            NpcTask_AddCrimeSpreeBob((u8) room);
            textId = 0x90A;
            break;
        case 2:
            NpcTask_AddRobotGoons((u8) room);
            textId = 0x908;
            break;
        case 3:
            NpcTask_AddAlienGoons((u8) room);
            textId = 0x909;
            break;
    }
    mood  = table[0x7D6];
    state = *(u8 **) gState;
    date  = state + 0x47f8;
    if (*(s32 *) (date + 4) == 9 && (u16) * (s32 *) (date + 8) == 0x13) {
        voiceSound = *(u16 *) (*(u8 **) (gNpcVoiceSounds + 0x140) + (mood + 4) * 2);
    } else {
        pick       = *(u16 *) (table + 0x7D4);
        voiceSound = *(u16 *) (*(u8 **) (gNpcVoiceSounds + pick * 0x14) + (mood + 4) * 2);
    }
    Phone_ReceiveCall(*(u8 **) gState + 0x3038, 0x2D, textId, voiceSound, 0, 0);
}
