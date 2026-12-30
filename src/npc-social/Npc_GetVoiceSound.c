/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
extern u8 gNpcVoiceSounds;
extern GameState *gState;

/* Returns the id of voice sound number sound of the NPC (table gNpcVoiceSounds); on September 19, every NPC takes
 * the voice of Pepper Pete (16). */
u16 Npc_GetVoiceSound(NpcRecord *npc, s32 sound) {
    u8 *today;
    today = gState->date;
    if (*(s32 *) (today + 4) == 9 && (u16) * (s32 *) (today + 8) == 0x13) {
        return (*(u16 **) (&gNpcVoiceSounds + 0x140))[sound];
    }
    return (*(u16 **) (&gNpcVoiceSounds + npc->npcId * 0x14))[sound];
}
