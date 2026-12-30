#include "m2c.h"

/* Library function (cartridge files): dummy write callback, returns 1. */
s32 FSi_WriteDummyCallback(void) {
    return 1;
}
