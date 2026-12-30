/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Save_WriteBytes(s32, M2C_UNK);

/* Writes to the save the totals of money earned (+4) and spent (+8) of State+0x2F60. */
void Money_WriteSave(s32 moneyData) {
    Save_WriteBytes(moneyData + 4, 4);
    Save_WriteBytes(moneyData + 8, 4);
}
