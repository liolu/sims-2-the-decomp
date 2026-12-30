/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12(u8 b);
};

extern "C" s32 Mem_NewArray(s32, u16, s32);
extern "C" s32 __cxa_vec_newinit(s32, u8, s32, s32, void *, s32);
extern "C" void CListManagerParallel_NodeCtor(void);

/* Allocates one more block of nodes with parallel links when the reserve is empty. */
extern "C" void CListManagerParallel_Grow(void *self) {
    u16 blockIndex;
    u8 nodesPerBlock;
    nodesPerBlock = *((u8 *) &((CListManagerParallel *) self)->blockSize);
    blockIndex    = (u16) ((s32) * (u16 *) &((CListManagerParallel *) self)->count / (s32) nodesPerBlock);
    *(s32 *) ((u8 *) self + blockIndex * 4 + 0x34) = __cxa_vec_newinit(Mem_NewArray(nodesPerBlock * 0x14, 2, 4), nodesPerBlock,
                                                                       0x14, 0, (void *) CListManagerParallel_NodeCtor, 0);
    *((u8 *) &((CListManagerParallel *) self)->blockCount) = (u8) (*((u8 *) &((CListManagerParallel *) self)->blockCount) + 1);
    ((VC *) self)->f12((u8) blockIndex);
}
