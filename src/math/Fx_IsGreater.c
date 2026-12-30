#include "m2c.h"
typedef struct {
    s32 v;
} Fx;

/* Returns 1 if the fixed point number *left is greater than right. */
s32 Fx_IsGreater(s32 *left, Fx right) {
    return *left > right.v;
}
