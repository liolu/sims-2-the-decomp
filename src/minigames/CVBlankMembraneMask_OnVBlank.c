/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gHBlankEffect;

/* Every frame, points gHBlankEffect to the one of the two 192-line tables selected by +0x608, to be read line by
 * line. */
void CVBlankMembraneMask_OnVBlank(CVBlankMembraneMask *self) {
    *(u8 **) &gHBlankEffect = (u8 *) self + 8 + self->lineTableIndex * 0x300;
}
