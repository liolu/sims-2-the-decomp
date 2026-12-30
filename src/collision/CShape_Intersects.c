#include "m2c.h"

M2C_UNK CShape_TestOverlap();

/* Despite its name, tests whether this shape overlaps another by calling CShape_TestOverlap; destroys nothing. */
void CShape_Intersects(void) {
    CShape_TestOverlap();
}
