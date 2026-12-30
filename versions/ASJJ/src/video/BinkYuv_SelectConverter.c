/* compiler: 1.2/sp3 */
#include "m2c.h"

extern u8 gBinkYuvConverters;
extern u8 gBinkYuv;

/* Looks in the gBinkYuvConverters table for the color converter that accepts the requested format (flags = flags,
 * hasAlpha = alpha present); if none does, the copy has no effect. */
void BinkYuv_SelectConverter(void *flags, void *hasAlpha) {
    u32 i;
    s32 (*fn)(void *, void *);
    volatile s32 pad;
    i = 0;
    do {
        fn = ((s32(**)(void *, void *)) &gBinkYuvConverters)[i];
        if (fn != NULL && fn(flags, hasAlpha) != 0) {
            return;
        }
        i++;
    } while (i < 4);
    *(s32 *) ((u8 *) &gBinkYuv + 0x6C) = 0;
}
