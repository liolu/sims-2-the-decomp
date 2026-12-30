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
    virtual s32 *f8(s32 *, s32);
};

/* Searches the value value in the whole list, parallel chains included, and returns its node or zero. */
extern "C" s32 *CListManagerParallel_FindParallel(void *self, s32 value) {
    s32 *node;
    s32 *found;

    node  = (s32 *) ((CListManagerParallel *) self)->head;
    found = 0;
    if (node != NULL) {
    loop_1:
        if (*node == value) {
            found = node;
        } else {
            node = ((VC0 *) (self))->f8(node, 0);
            if (node != NULL) {
                goto loop_1;
            }
        }
    }
    return found;
}
