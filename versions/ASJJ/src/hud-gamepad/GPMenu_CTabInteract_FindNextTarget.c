/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Finds the nearest active target in the list, alternating after and before node node. Returns 0 if there is none
 * left. */
s32 GPMenu_CTabInteract_FindNextTarget(s32 tab, u32 *node) {
    u32 *forward  = (u32 *) node[1];
    u32 *backward = (u32 *) node[2];
    s32 r4        = 1;
    u32 *candidate;

    for (;;) {
        if (forward == 0 && backward == 0) {
            return 0;
        }
        candidate = 0;
        if (forward != 0 && r4 != 0) {
            candidate = (u32 *) forward[0];
            forward   = (u32 *) forward[1];
        } else if (backward != 0 && r4 == 0) {
            candidate = (u32 *) backward[0];
            backward  = (u32 *) backward[2];
        }
        if (candidate != 0 && candidate[1] == 1) {
            return (s32) candidate;
        }
        r4 = (r4 == 0) ? 1 : 0;
    }
}
