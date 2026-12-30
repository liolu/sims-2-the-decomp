/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Returns the type (low 5 bits) of the current exception action of the iterator iterator, or 0 if there is none. */
u8 CurrentAction(void *iterator) {
    u32 var_r0;
    u8 *temp_r0;

    temp_r0 = M2C_FIELD(iterator, u8 **, 8);
    if (temp_r0 != NULL) {
        var_r0 = *temp_r0 & 0x1F;
    } else {
        var_r0 = 0;
    }
    return var_r0;
}
