#include "m2c.h"

M2C_UNK Save_ReadBytes(M2C_UNK, M2C_UNK);

/* Reads back from the save the 0x198 bytes of the phone (State+0x3038): messages, pending call and chosen
 * ringtone. */
void Phone_LoadFromSave(M2C_UNK phone) {
    Save_ReadBytes(phone, 0x198);
}
