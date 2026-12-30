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
    virtual M2C_UNK f10(void *);
};

/* Searches the list self for the value value and removes its node. */
extern "C" void CListManager_Remove(void *self, s32 value) {
    void *node;
    void *found;

    node  = (void *) ((CListManager *) self)->head;
    found = 0;
    if (node != NULL) {
    loop_1:
        if (((ListNode *) node)->value == value) {
            found = node;
        } else {
            node = (void *) ((ListNode *) node)->next;
            if (node != NULL) {
                goto loop_1;
            }
        }
    }
    if (found == NULL) {
        return;
    }
    ((VC0 *) (self))->f10(found);
    ((CListManager *) self)->count = (u16) (((CListManager *) self)->count - 1);
}
