/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02042fecObj {
    s32 unk_00;
    s32 unk_04;
    void *unk_08;
} Func02042fecObj;

extern s32 RomBin_TreeGetRoot(void *, void *);
extern void *RomBin_TreeLowerBound(void *, void *, s32, void *);
extern s32 RomBin_TreeGetComparator(void *);
extern s32 RomBin_TreeKeyLess(s32, void *, void *);
extern void **RomBin_TreeNextForErase(void **);
extern void **RomBin_TreeGetHeader(void *);
extern void RomBin_TreeEraseRebalance(void *, void *);
extern void *RomBin_TreeGetValueAllocator(void *);
extern void RomBin_TreeDestroyValue(void *, void *);
extern void *RomBin_TreeGetNodeAllocator(void *);
extern void RomBin_TreeFreeNode(void *, void *, s32);
extern void **RomBin_TreeGetSizeRef(void *);

/* Removes the key key from the std::map tree of the rom.bin cache and returns 1 if it was present. */
s32 RomBin_TreeErase(Func02042fecObj *tree, void *key) {
    void *loc[2];
    void *r4;
    void **lp;
    void *f8;
    s32 r2;
    r2 = RomBin_TreeGetRoot(tree, key);
    r4 = RomBin_TreeLowerBound(tree, key, r2, &tree->unk_04);
    if (r4 == &tree->unk_04 || RomBin_TreeKeyLess(RomBin_TreeGetComparator(tree), key, (u8 *) r4 + 0xC) != 0) {
        r4 = &tree->unk_04;
    }
    if (r4 == &tree->unk_04) {
        return 0;
    }
    loc[0] = r4;
    loc[1] = r4;
    lp     = &loc[1];
    f8     = tree->unk_08;
    if (r4 == f8) {
        tree->unk_08 = *RomBin_TreeNextForErase(lp);
    }
    RomBin_TreeEraseRebalance(r4, *RomBin_TreeGetHeader(tree));
    RomBin_TreeDestroyValue(RomBin_TreeGetValueAllocator(tree), (u8 *) r4 + 0xC);
    RomBin_TreeFreeNode(RomBin_TreeGetNodeAllocator(tree), r4, 1);
    {
        void **p = RomBin_TreeGetSizeRef(tree);
        *p       = (void *) ((s32) *p - 1);
    }
    return 1;
}
