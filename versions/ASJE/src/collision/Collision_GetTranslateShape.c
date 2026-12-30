#include "m2c.h"

/* Returns shape shapeIndex of group group according to the group type: 0 sphere, 3 cylinder, 4 rotated cube, 5
 * cube. */
void *Collision_GetTranslateShape(u8 *group, s32 shapeIndex) {
    switch (group[5]) {
        case 0:
            return (u8 *) *(void **) group + shapeIndex * 0x24;
        case 4:
            return (u8 *) *(void **) group + shapeIndex * 0x30;
        case 5:
            return (u8 *) *(void **) group + shapeIndex * 0x24;
        case 3:
            return (u8 *) *(void **) group + shapeIndex * 0x24;
        default:
            return NULL;
    }
}
