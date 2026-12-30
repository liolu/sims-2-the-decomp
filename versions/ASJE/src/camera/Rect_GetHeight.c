#include "m2c.h"

/* Returns the height of a 4-integer rectangle: fourth field minus second field. */
s32 Rect_GetHeight(void *rect) {
    return M2C_FIELD(rect, s32 *, 0xC) - M2C_FIELD(rect, s32 *, 4);
}
