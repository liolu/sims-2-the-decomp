#include "m2c.h"
typedef struct {
    s32 v;
} Fx;

/* Stores in result the sum of the Fx32 number pointed to by left and right. */
void Fx_Add(s32 *result, s32 *left, Fx right) {
    *result = *left + right.v;
}
