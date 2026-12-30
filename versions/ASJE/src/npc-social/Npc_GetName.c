/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK Text_GetString(s32);

/* Returns the name of NPC npc: text 0x143 + id of the record (+0x18). */
void Npc_GetName(NpcRecord *npc) {
    Text_GetString(npc->npcId + 0x143);
}
