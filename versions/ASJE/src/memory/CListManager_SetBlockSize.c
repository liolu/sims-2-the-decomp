#include "classes.h"
#include "m2c.h"

/* Sets the number of nodes reserved per block (+0x32) of the list self. */
void CListManager_SetBlockSize(CListManager *self, s8 blockSize) {
    self->blockSize = blockSize;
}
