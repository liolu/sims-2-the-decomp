#include "m2c.h"

M2C_UNK MI_CpuCopy8(s32, M2C_UNK, M2C_UNK);

/* Library function: reads the MAC address of the console. */
void OS_GetMacAddress(M2C_UNK macAddress) {
    MI_CpuCopy8(0x027FFCF4, macAddress, 6);
}
