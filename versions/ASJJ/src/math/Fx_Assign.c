#include "m2c.h"
typedef struct {
    s32 v;
} Fx;

/* Copies the fixed point number src into dest (assignment operator). */
void Fx_Assign(s32 *dest, Fx src) {
    *dest = src.v;
}
