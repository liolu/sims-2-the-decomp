#include "m2c.h"

M2C_UNK Mem_Set(s32, M2C_UNK, M2C_UNK);

/* Clears the held, previous, pressed and released keys of the button state keys. */
void Input_ClearKeys(s32 keys) {
    Mem_Set(keys + 2, 0, 8);
}
