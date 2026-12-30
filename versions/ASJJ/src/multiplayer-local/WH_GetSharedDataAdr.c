#include "m2c.h"

M2C_UNK WM_GetSharedDataAddress(M2C_UNK *, M2C_UNK *, M2C_UNK);
extern M2C_UNK data_0213fec0;
extern M2C_UNK data_021400c0;

/* Returns the address of the shared data received from player number player, or 0 if there is none. */
void WH_GetSharedDataAdr(M2C_UNK player) {
    WM_GetSharedDataAddress(&data_021400c0, &data_0213fec0, player);
}
