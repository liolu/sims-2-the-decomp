#include "m2c.h"

/* Constructor of a room camera path: sets the point pointer and the count to zero. */
void CameraPath_Ctor(void *self) {
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, s8 *, 4)  = 0;
}
