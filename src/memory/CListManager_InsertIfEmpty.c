/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0204536CNode {
    u8 unk_00[4];
    s32 unk_04;
    s32 unk_08;
} Func0204536CNode;

typedef struct Func0204536CList {
    u8 unk_00[4];
    void *unk_04;
    void *unk_08;
} Func0204536CList;

/* Puts the node arg1 as the only element if the list self is empty, and returns 1 in that case. */
s32 CListManager_InsertIfEmpty(void *self, void *arg1) {
    Func0204536CList *list = self;
    Func0204536CNode *node = arg1;
    s32 isEmpty;

    if (list->unk_04 == NULL) {
        isEmpty = 1;
    } else {
        isEmpty = 0;
    }
    if (isEmpty != 0) {
        list->unk_08 = arg1;
        list->unk_04 = list->unk_08;
        node->unk_04 = 0;
        node->unk_08 = 0;
    }
    return isEmpty;
}
