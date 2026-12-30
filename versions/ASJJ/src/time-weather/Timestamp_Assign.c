#include "m2c.h"

/* Copies a date in seconds (s32) from src to dst; compiler-generated assignment operator. */
void Timestamp_Assign(s32 *dst, s32 *src) {
    *dst = *src;
}
