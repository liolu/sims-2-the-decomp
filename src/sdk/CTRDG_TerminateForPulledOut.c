/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK OS_Terminate();
M2C_UNK CTRDGi_SendtoPxi(M2C_UNK);

/* Library function: stops the program when the GBA cartridge is pulled out. */
void CTRDG_TerminateForPulledOut(void) {
    CTRDGi_SendtoPxi(2);
    OS_Terminate();
}
