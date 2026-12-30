#include "m2c.h"

/* Copies a 16-bit background control value from source to dest; small compiler-generated assignment operator. */
void BgControl_Assign(u16 *dest, u16 *source) {
    *dest = *source;
}
