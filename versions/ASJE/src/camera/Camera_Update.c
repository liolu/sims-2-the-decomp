#include "m2c.h"

M2C_UNK Camera_UpdateState();

/* Updates the camera for the current frame; simply calls the camera state machine. */
void Camera_Update(void) {
    Camera_UpdateState();
}
