#include "m2c.h"

/* Returns the number of points (+4) of camera path path. */
u8 CameraPath_GetPointCount(void *path) {
    return M2C_FIELD(path, u8 *, 4);
}
