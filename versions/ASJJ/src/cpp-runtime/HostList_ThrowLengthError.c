/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK abort();
M2C_UNK printf(M2C_UNK *, M2C_UNK *);
extern M2C_UNK data_021312a0;
extern M2C_UNK data_021359ec;

/* Prints the "vector length error" message and stops the program; called if the list gets too big. */
void HostList_ThrowLengthError(void) {
    printf(&data_021312a0, &data_021359ec);
    abort();
}
