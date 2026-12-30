/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02134008[];

u32 gFurnaceDefinition[5] = {0x16981697, 0x00001699, 0x169A07A8, 0x0000169A, 0x00000000};
u32 data_02134028[8]      = {0x49433032, 0x7265746E, 0x61746361, 0x46656C62,
                             0x616E7275, 0x00006563, 0x00000000, (u32) &data_02134008};
