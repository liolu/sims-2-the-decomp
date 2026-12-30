/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02053cf0Entry {
    u8 unk_00[0xC];
    s32 unk_0C;
} Func02053cf0Entry;

typedef struct Func02053cf0Table {
    Func02053cf0Entry *unk_00[0x20];
    u8 unk_80;
} Func02053cf0Table;

/* Writes into outRadius the value +0xC of point point of graph graph, probably its arrival radius (0x1000 by
 * default). Writes -1.0 if the number is invalid. */
void Waypoint_GetRadius(s32 *outRadius, void *graph, u32 point) {
    Func02053cf0Table *table = graph;

    if (point < table->unk_80) {
        *outRadius = table->unk_00[point]->unk_0C;
        return;
    }
    *outRadius = -0x1000;
}
