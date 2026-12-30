/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
typedef struct {
    s32 key;
    u8 type;
    u8 pad[3];
} E;
typedef struct {
    u8 pad[0x9E4];
    E e[5];
} O;
extern GameState *gState;

/* Returns the NPC occupying room roomId, 0x3F if nobody; for the penthouse (0x14), missions 1 to 3 give NPCs 6, 4
 * and 14. */
u8 Npc_GetRoomOccupant(O *npcs, s32 roomId) {
    u8 occupant = 0x3F;
    u8 i;
    if (roomId == 0x14) {
        u8 curMission = gState->mission;
        if (curMission == 1) {
            return 6;
        }
        if (curMission == 2) {
            return 4;
        }
        if (curMission == 3) {
            return 14;
        }
    }
    for (i = 0; i < 5; i++) {
        if (npcs->e[i].type != 0x3F && roomId == npcs->e[i].key) {
            occupant = npcs->e[i].type;
            break;
        }
    }
    return occupant;
}
