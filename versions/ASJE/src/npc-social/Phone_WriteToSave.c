#include "m2c.h"

M2C_UNK Save_WriteBytes(M2C_UNK, M2C_UNK);

/* Writes into the save the 0x198 bytes of the phone (State+0x3030): messages, pending call and chosen ringtone. */
void Phone_WriteToSave(M2C_UNK phone) {
    Save_WriteBytes(phone, 0x198);
}
