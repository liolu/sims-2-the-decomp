#include "m2c.h"

/* Library function (cartridge files): dummy read callback, returns 1. */
s32 FSi_ReadDummyCallback(void) {
    return 1;
}
