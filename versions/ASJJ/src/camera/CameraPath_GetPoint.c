#include "m2c.h"

/* Returns the address of point pointIndex (12 bytes each) of camera path path. */
s32 CameraPath_GetPoint(s32 *path, s32 pointIndex) {
    return (pointIndex * 0xC) + *path;
}
