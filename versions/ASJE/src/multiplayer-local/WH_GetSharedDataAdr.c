#include "m2c.h"

M2C_UNK WM_GetSharedDataAddress(M2C_UNK *, M2C_UNK *, M2C_UNK);
extern M2C_UNK data_02140260;
extern M2C_UNK data_02140460;

/* Returns the address of the shared data received from player number player, or 0 if there is none. */
void WH_GetSharedDataAdr(M2C_UNK player) {
    WM_GetSharedDataAddress(&data_02140460, &data_02140260, player);
}
