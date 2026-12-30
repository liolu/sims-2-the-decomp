/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

/* End of the blueprint drag: the temporary scroll (+0x50 of the menu) becomes the real scroll (+0x48). */
void CBlueprintStylus_OnTouchEnd(CBlueprintStylus *self) {
    volatile s32 scratch[2];
    u8 *o;
    s32 scroll;

    o = (u8 *) self->scale.x;
    if (*(s32 *) (o + 0x5C) != 1) {
        return;
    }
    if (*(o + 0x59) != 0) {
        return;
    }
    *(o + 0x58)         = 0;
    scroll              = *(s32 *) (o + 0x50);
    scratch[0]          = scroll;
    *(s32 *) (o + 0x48) = scroll;
    scroll              = *(s32 *) (o + 0x54);
    scratch[1]          = scroll;
    *(s32 *) (o + 0x4C) = scroll;
}
