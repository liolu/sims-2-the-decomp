#include "m2c.h"

extern M2C_UNK gObjectDefs;

/* Returns the address of raw entry index of the gObjectDefs table (0x12 bytes per entry), without the NPC (+2) or
 * object (+0x3B) offset. */
s32 ObjectDef_GetEntry(s32 index) {
    return (0x12 * index) + (s32) &gObjectDefs;
}
