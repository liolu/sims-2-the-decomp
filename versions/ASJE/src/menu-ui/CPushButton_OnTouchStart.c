/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* At the start of a touch, puts the simple button in the pressed state by calling SetPressed with 1. */
void CPushButton_OnTouchStart(void **self) {
    M2C_FIELD(*self, M2C_UNK(**)(void **, M2C_UNK), 0x24)(self, 1);
}
