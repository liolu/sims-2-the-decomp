#include "m2c.h"

/* Constructor of the hotel dirt: sets the 33 room times and the global time to the empty value 0x80000000. */
void Dust_Ctor(void *dust) {
    s32 *var_r3;

    var_r3 = dust + 0x2C;
    do {
        *var_r3 = 0x80000000;
        var_r3  = (s32 *) ((s8 *) var_r3 + 4);
    } while (var_r3 != (dust + 0xB0));
    M2C_FIELD(dust, s32 *, 0xB0) = 0x80000000;
}
