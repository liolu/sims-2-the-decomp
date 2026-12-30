#include "m2c.h"

M2C_UNK Bg_UpdatePerspective(M2C_UNK *);
extern M2C_UNK gPerspectiveBg;

/* Recomputes the perspective of the ground shown by the detector (calls Bg_UpdatePerspective on gPerspectiveBg). */
void MetalDetector_UpdateGround(void) {
    Bg_UpdatePerspective(&gPerspectiveBg);
}
