/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Returns the first (mode = 0) or last (1) node of the chain of node; 2 and 3 do the same on the parallel side. */
void *CListManagerParallel_GetEndNode(s32 dummy, void *node, u32 mode) {
    void *last = NULL;
    void *next;

    switch (mode) {
        case 0:
        case 1:
            if (node != NULL) {
                last = node;
                next = (mode == 0) ? M2C_FIELD(last, void **, 8) : M2C_FIELD(last, void **, 4);
                while (next != NULL) {
                    last = next;
                    next = (mode == 0) ? M2C_FIELD(last, void **, 8) : M2C_FIELD(last, void **, 4);
                }
            }
            break;
        case 2:
        case 3:
            if (node != NULL) {
                last = node;
                next = (mode == 2) ? M2C_FIELD(last, void **, 0x10) : M2C_FIELD(last, void **, 0xC);
                while (next != NULL) {
                    last = next;
                    next = (mode == 2) ? M2C_FIELD(last, void **, 0x10) : M2C_FIELD(last, void **, 0xC);
                }
            }
            break;
    }
    return last;
}
