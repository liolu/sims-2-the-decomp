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
extern "C" void CListManager_NodeCtor(void);

/* Allocates in the heap of the list (+0x30) one more block of nodes when the reserve is empty. */
extern "C" void CListManager_Grow(void *self) {
    u16 blockIndex;
    u8 nodesPerBlock;
    nodesPerBlock = *((u8 *) &((CListManager *) self)->blockSize);
    blockIndex    = (u16) ((s32) * (u16 *) &((CListManager *) self)->count / (s32) nodesPerBlock);
    *(s32 *) ((u8 *) self + blockIndex * 4 + 0xC) =
        __cxa_vec_newinit(Mem_NewArray(nodesPerBlock * 0xC, (u16) ((CListManager *) self)->heapId, 4), nodesPerBlock, 0xC, 0,
                          (void *) CListManager_NodeCtor, 0);
    *((u8 *) &((CListManager *) self)->blockCount) = (u8) (*((u8 *) &((CListManager *) self)->blockCount) + 1);
    ((VC *) self)->f12((u8) blockIndex);
}
