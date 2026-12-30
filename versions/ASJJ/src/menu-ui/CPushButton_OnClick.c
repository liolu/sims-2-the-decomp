/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* When the click is confirmed, releases the simple button by calling SetPressed with 0. */
void CPushButton_OnClick(void **self) {
    M2C_FIELD(*self, M2C_UNK(**)(void **, M2C_UNK), 0x24)(self, 0);
}
