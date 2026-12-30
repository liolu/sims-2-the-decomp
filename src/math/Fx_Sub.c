#include "m2c.h"
typedef struct {
    s32 v;
} Fx;

/* Writes to result the difference of the fixed point numbers *left and right. */
void Fx_Sub(s32 *result, s32 *left, Fx right) {
    *result = *left - right.v;
}
