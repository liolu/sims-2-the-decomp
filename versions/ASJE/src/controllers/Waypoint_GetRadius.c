/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Writes into outRadius the value +0xC of point point of graph graph, probably its arrival radius (0x1000 by
 * default). Writes -1.0 if the number is invalid. */
void Waypoint_GetRadius(s32 *outRadius, void *graph, u32 point) {
    if (point < (u32) M2C_FIELD(graph, u8 *, 0x80)) {
        *outRadius = *(s32 *) ((u8 *) *(void **) ((u8 *) graph + point * 4) + 0xC);
        return;
    }
    *outRadius = -0x1000;
}
