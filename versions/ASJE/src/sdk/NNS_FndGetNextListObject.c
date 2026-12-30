#include "m2c.h"

/* Walks a NNSFndList linked list: returns the object following object, or the first object of the list list if
 * object is 0 (link offset at +0xA). */
s32 NNS_FndGetNextListObject(void *list, s32 object) {
    if (object == 0) {
        return M2C_FIELD(list, s32 *, 0);
    }
    return M2C_FIELD((object + M2C_FIELD(list, u16 *, 0xA)), s32 *, 4);
}
