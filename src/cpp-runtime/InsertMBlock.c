#include "m2c.h"

typedef struct Func020ece7cNode Func020ece7cNode;
struct Func020ece7cNode {
    u8 unk_00[0x8];
    Func020ece7cNode *unk_08;
    Func020ece7cNode *unk_0C;
};

typedef struct Func020ece7cList {
    Func020ece7cNode *unk_00;
    Func020ece7cNode *unk_04;
} Func020ece7cList;

/* Library function: inserts the memory block block into the list list after prevBlock. */
Func020ece7cNode *InsertMBlock(Func020ece7cList *list, Func020ece7cNode *block, Func020ece7cNode *prevBlock) {
    Func020ece7cNode *var_r3;

    block->unk_08 = prevBlock;
    if (prevBlock != NULL) {
        var_r3            = prevBlock->unk_0C;
        prevBlock->unk_0C = block;
    } else {
        var_r3       = list->unk_00;
        list->unk_00 = block;
    }
    block->unk_0C = var_r3;
    if (var_r3 != NULL) {
        var_r3->unk_08 = block;
    } else {
        list->unk_04 = block;
    }
    return block;
}
