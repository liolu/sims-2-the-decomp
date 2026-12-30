/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VB {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual s32 f8(s32 a, s32 b);
};

/* Counts all the elements of the list, including the nodes hooked in parallel. */
extern "C" u16 CListManagerParallel_CountNodes(void *self, s32 first) {
    s32 node  = first;
    u16 count = 0;
    if (node != 0) {
        do {
            count += 1;
            node = ((VB *) self)->f8(node, 0);
        } while (node != 0);
    }
    return count;
}
