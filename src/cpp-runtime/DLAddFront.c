#include "m2c.h"

typedef struct Func020FB5CCNode {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void **unk_04;
} Func020FB5CCNode;

/* Library function: adds arg1 at the front of the doubly linked list list. */
void *DLAddFront(void **list, void *arg1) {
    Func020FB5CCNode *node = arg1;

    node->unk_04 = list;
    node->unk_00 = NULL;
    if (list != NULL) {
        *list = node;
    }
    return node;
}
