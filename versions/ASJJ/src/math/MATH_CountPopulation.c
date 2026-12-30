#include "m2c.h"

/* Library math function: returns the number of bits set in value. */
u8 MATH_CountPopulation(u32 value) {
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r1;

    temp_r0_2 = value - (0x55555555 & (value >> 1));
    temp_r1   = (temp_r0_2 & 0x33333333) + (0x33333333 & (temp_r0_2 >> 2));
    temp_r0_3 = (temp_r1 + (temp_r1 >> 4)) & 0x0F0F0F0F;
    temp_r0   = temp_r0_3 + (temp_r0_3 >> 8);
    return (u8) (temp_r0 + (temp_r0 >> 0x10));
}
