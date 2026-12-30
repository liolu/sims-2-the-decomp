/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 BinkYuv_Init5551Alpha[];
extern u8 BinkYuv_Init555[];
extern u8 BinkYuv_Init332[];

u32 gBinkYuvConverters[4] = {(u32) &BinkYuv_Init5551Alpha, (u32) &BinkYuv_Init555, (u32) &BinkYuv_Init332, 0x00000000};
