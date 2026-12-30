/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
void Mem_Delete(void *);

/* Frees all waypoints of graph graph (32 pointers at most) and resets their count (+0x80). Used when changing
 * room. */
void Waypoint_Clear(WaypointGraph *graph) {
    s32 i;

    for (i = 0; i < graph->pointCount; i++) {
        s32 *node = ((s32 **) graph)[i];
        if (node != 0) {
            Mem_Delete(node);
        }
    }
    graph->pointCount = 0;
}
