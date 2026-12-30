/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02045EE8Node {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ struct Func02045EE8Node *next;
    /* 0x08 */ u8 unk_08[0xC];
} Func02045EE8Node; /* size 0x14 */

typedef struct Func02045EE8Obj {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ Func02045EE8Node *head;
    /* 0x24 */ Func02045EE8Node *tail;
    /* 0x28 */ u16 unk_28;
    /* 0x2A */ u8 unk_2A[8];
    /* 0x32 */ u8 nodeCount;
    /* 0x33 */ u8 unk_33;
    /* 0x34 */ Func02045EE8Node *nodes[1]; /* indexed by the second argument, real length unknown */
} Func02045EE8Obj;

/* Chains the 0x14 byte nodes of the new block blockIndex and adds them to the free reserve. */
s32 CListManagerParallel_InitNodeBlock(void *self, s32 blockIndex) {
    Func02045EE8Obj *list = self;
    Func02045EE8Node *prev;
    Func02045EE8Node *node;
    u16 i;

    node         = list->nodes[blockIndex];
    list->head   = node;
    node->unk_00 = 0;
    for (i = 1; i < list->nodeCount; i++) {
        prev         = node;
        node         = &list->nodes[blockIndex][i];
        node->unk_00 = 0;
        prev->next   = node;
    }
    list->tail = node;
    list->unk_28 += list->nodeCount;
    return 1;
}
