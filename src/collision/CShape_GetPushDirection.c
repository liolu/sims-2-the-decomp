#include "m2c.h"

M2C_UNK CShape_CalcPushDirection();

/* Despite its name, returns the contact direction (unit Vec3) between two shapes by calling
 * CShape_CalcPushDirection. */
void CShape_GetPushDirection(void) {
    CShape_CalcPushDirection();
}
