#include "globals.h"
#include "m2c.h"

/* Builds the id of the effect in slot slot (0 to 15): slot in the low 8 bits, sample number above. */
s32 SoundVoice_GetHandle(s32 slot) {
    return slot | (*((u16 *) ((s8 *) &data_021428fc + (slot * 0x44))) << 8);
}
