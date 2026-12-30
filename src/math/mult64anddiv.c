/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

/* Multiplies a by b on 64 bits then divides by divisor, without overflow; Bink uses it for times and sizes. */
u32 mult64anddiv(u32 a, u32 b, u32 divisor) {
    return (u64) a * b / divisor;
}
