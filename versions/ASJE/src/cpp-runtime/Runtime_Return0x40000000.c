#include "m2c.h"

/* Always returns 0x40000000; probably a memory limit of the startup code, exact role unknown. */
s32 Runtime_Return0x40000000(void) {
    return 0x40000000;
}
