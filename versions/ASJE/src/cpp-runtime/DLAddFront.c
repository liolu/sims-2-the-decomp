#include "m2c.h"

/* Library function: adds node at the front of the doubly linked list list. */
void *DLAddFront(void **list, void *node) {
    M2C_FIELD(node, void ***, 4) = list;
    M2C_FIELD(node, s32 *, 0)    = 0;
    if (list != NULL) {
        *list = node;
    }
    return node;
}
