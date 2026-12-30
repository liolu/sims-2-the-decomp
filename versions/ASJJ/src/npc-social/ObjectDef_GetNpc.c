#include "m2c.h"

extern M2C_UNK gObjectDefs;

/* Returns the definition of NPC npcId: gObjectDefs + (npc + 2) x 0x12 bytes; +8 = name text, +0xA = portrait
 * image. */
s32 ObjectDef_GetNpc(s32 npcId) {
    return ((npcId + 2) * 0x12) + (s32) &gObjectDefs;
}
