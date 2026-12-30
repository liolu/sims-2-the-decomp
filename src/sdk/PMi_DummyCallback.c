#include "m2c.h"

/* Library function: internal callback that stores the result. */
void PMi_DummyCallback(s32 result, s32 *arg1) {
    *arg1 = result;
}
