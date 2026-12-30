/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern s32 data_02142f74;

/* Returns the total size of the areas recorded beforehand and not yet allocated by Bink. */
s32 Bink_PushMallocGetTotal(void) {
    return data_02142f74;
}
