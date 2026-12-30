#include "m2c.h"

extern M2C_UNK gObjectDefs;

/* Returns the definition of object object: gObjectDefs + (object + 0x3B) x 0x12 bytes; +8 = name text, +0xE =
 * price. */
s32 ObjectDef_GetObject(s32 object) {
    return ((object + 0x3B) * 0x12) + (s32) &gObjectDefs;
}
