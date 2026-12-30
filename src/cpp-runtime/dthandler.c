#include "m2c.h"

M2C_UNK abort();

/* Default handling of an uncaught C++ exception: calls abort, which stops the program. */
void dthandler(void) {
    abort();
}
