#include "m2c.h"

/* Returns the address of the camera's 3 angles (+0xC). */
s32 Camera_GetRotation(s32 arg0) {
    return arg0 + 0xC;
}
