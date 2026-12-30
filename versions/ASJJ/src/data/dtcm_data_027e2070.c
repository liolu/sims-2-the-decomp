/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 OSi_IrqTimer3[];
extern u8 OSi_IrqTimer2[];
extern u8 OSi_IrqTimer1[];
extern u8 OSi_IrqTimer0[];
extern u8 OSi_IrqDma3[];
extern u8 OSi_IrqDma2[];
extern u8 OSi_IrqDma1[];
extern u8 OSi_IrqDma0[];
extern u8 OS_IrqDummy[];

#pragma explicit_zero_data on
u32 gOsIrqThreadQueue[1] = {0};
u32 data_027e2074[22]    = {(u32) &OS_IrqDummy,   (u32) &OS_IrqDummy,   (u32) &OS_IrqDummy,   (u32) &OSi_IrqTimer0,
                            (u32) &OSi_IrqTimer1, (u32) &OSi_IrqTimer2, (u32) &OSi_IrqTimer3, (u32) &OS_IrqDummy,
                            (u32) &OSi_IrqDma0,   (u32) &OSi_IrqDma1,   (u32) &OSi_IrqDma2,   (u32) &OSi_IrqDma3,
                            (u32) &OS_IrqDummy,   (u32) &OS_IrqDummy,   (u32) &OS_IrqDummy,   (u32) &OS_IrqDummy,
                            (u32) &OS_IrqDummy,   (u32) &OS_IrqDummy,   (u32) &OS_IrqDummy,   (u32) &OS_IrqDummy,
                            (u32) &OS_IrqDummy,   (u32) &OS_IrqDummy};
