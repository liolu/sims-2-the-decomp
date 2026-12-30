/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Appends the value value to the list through the virtual function InsertParallel. */
void CListManagerParallel_Add(void **list, M2C_UNK value) {
    M2C_FIELD(*list, M2C_UNK(**)(void **, M2C_UNK, M2C_UNK), 0x38)(list, value, 0);
}
