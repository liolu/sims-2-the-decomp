/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual s32 f8(s32, s32);
};

/* Returns the node of rank index of the list self, advancing from the head. */
extern "C" s32 CListManager_GetNodeAt(void *self, u32 index) {
    s32 node;
    u32 rank;

    rank = 0;
    node = (s32) ((CListManager *) self)->head;
    for (; node != 0 && rank < index;) {
        rank += 1;
        node = ((VC0 *) (self))->f8(node, 0);
    }
    return node;
}
