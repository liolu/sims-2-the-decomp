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
    virtual void f8();
    virtual void f9();
    virtual M2C_UNK f10(s32);
};

/* Removes the node node from the list self through the virtual function UnlinkNode. */
extern "C" void CListManager_RemoveNode(void *self, s32 node) {
    ((VC0 *) (self))->f10(node);
    ((CListManager *) self)->count = (u16) (((CListManager *) self)->count - 1);
}
