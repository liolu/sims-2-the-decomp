#include "m2c.h"
typedef struct {
    s32 v;
} Fx;

/* Returns 1 if the fixed point number *left is less than right. */
s32 Fx_IsLess(s32 *left, Fx right) {
    return *left < right.v;
}
