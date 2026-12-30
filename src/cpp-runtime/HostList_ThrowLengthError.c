/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK abort();
M2C_UNK printf(M2C_UNK *, M2C_UNK *);

/* Prints the "vector length error" message and stops the program; called if the list gets too big. */
void HostList_ThrowLengthError(void) {
    printf(&data_021317a0, &data_02135f00);
    abort();
}
