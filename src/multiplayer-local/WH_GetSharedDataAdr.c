#include "m2c.h"

M2C_UNK WM_GetSharedDataAddress(M2C_UNK *, M2C_UNK *, M2C_UNK);
extern M2C_UNK data_021403a0;
extern M2C_UNK data_021405a0;

/* Returns the address of the shared data received from player number player, or 0 if there is none. */
void WH_GetSharedDataAdr(M2C_UNK player) {
    WM_GetSharedDataAddress(&data_021405a0, &data_021403a0, player);
}
