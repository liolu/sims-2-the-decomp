/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Copies into outPos the position (3 fixed point numbers) of point point of graph graph. Does nothing if the
 * number exceeds the point count (+0x80). */
void Waypoint_GetPosition(u8 *graph, u32 point, s32 *outPos) {
    volatile s32 tmp[3];
    s32 *node;
    s32 v;

    if (point >= *(graph + 0x80)) {
        return;
    }
    node      = ((s32 **) graph)[point];
    v         = node[0];
    tmp[0]    = v;
    outPos[0] = v;
    v         = node[1];
    tmp[1]    = v;
    outPos[1] = v;
    v         = node[2];
    tmp[2]    = v;
    outPos[2] = v;
}
