#include "m2c.h"

M2C_UNK CListManager_ResetCounters();

/* Resets the list counters by calling CListManager_ResetCounters. */
void CListManagerParallel_ClearCounters(void) {
    CListManager_ResetCounters();
}
