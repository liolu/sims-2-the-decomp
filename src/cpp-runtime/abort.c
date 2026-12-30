/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "globals.h"
#include "m2c.h"

void exit(M2C_UNK);
void raise(M2C_UNK);

/* MSL C library function: aborts the program. */
void abort(void) {
    raise(1);
    data_0214960c = 1;
    exit(1);
}
