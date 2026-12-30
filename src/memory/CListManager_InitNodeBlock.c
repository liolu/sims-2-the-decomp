/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02045438Node {
    s32 unk_00;
    struct Func02045438Node *unk_04;
    s32 unk_08;
} Func02045438Node;

typedef struct Func02045438Obj {
    u8 unk_00[0xC];
    Func02045438Node *unk_0C[5];
    Func02045438Node *unk_20;
    Func02045438Node *unk_24;
    u16 unk_28;
    u8 unk_2A[8];
    u8 unk_32;
} Func02045438Obj;

/* Chains together the nodes of the new block blockIndex and adds them to the free node reserve (+0x20). */
s32 CListManager_InitNodeBlock(void *self, s32 blockIndex) {
    Func02045438Obj *list = self;
    Func02045438Node *prev;
    u16 nodeIndex;
    Func02045438Node *node;
    node         = list->unk_0C[blockIndex];
    nodeIndex    = 1;
    list->unk_20 = node;
    if ((s32) list->unk_32 > 1) {
        do {
            prev         = node;
            node         = list->unk_0C[blockIndex] + nodeIndex;
            prev->unk_04 = node;
            nodeIndex    = (u16) (nodeIndex + 1);
        } while ((s32) nodeIndex < (s32) list->unk_32);
    }
    list->unk_24 = node;
    list->unk_28 = (u16) (list->unk_28 + list->unk_32);
    return 1;
}
