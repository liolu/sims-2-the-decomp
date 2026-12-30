/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02043230Node {
    s32 unk_00;
    u8 unk_04[8];
    u16 unk_0C;
} Func02043230Node;

typedef struct Func02043230Tree {
    s32 unk_00;
    Func02043230Node unk_04;
} Func02043230Tree;

void *RomBin_TreeLowerBound(void *, u16 *, s32, void *);

/* Looks up a file id in the rom.bin cache tree and returns its node, or the end. */
void RomBin_TreeFind(Func02043230Node **result, Func02043230Tree *tree, u16 *key) {
    Func02043230Node *temp_r0;

    temp_r0 = RomBin_TreeLowerBound(tree, key, tree->unk_04.unk_00, &tree->unk_04);
    if ((temp_r0 == &tree->unk_04) || ((u32) *key < (u32) temp_r0->unk_0C)) {
        *result = &tree->unk_04;
        return;
    }
    *result = temp_r0;
}
