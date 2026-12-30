#include "m2c.h"
#include "nds_regs.h"

M2C_UNK GX_SendFifo128B();

/* Sends the geometry command that sets the specular shininess table table. */
void G3_Shininess(s32 table) {
    *(s32 *) REG_GXFIFO = 0x34;
    GX_SendFifo128B(table);
}
