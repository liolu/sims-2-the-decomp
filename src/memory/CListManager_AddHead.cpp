/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct VA {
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
};

/* Adds the value value at the head of the list self, growing the node reserve if needed. */
extern "C" void CListManager_AddHead(VA *self, void *value) {
    u8 *p;
    u8 *node;
    u8 *head;
    s32 wasEmpty;

    p = (u8 *) self;
    if (((CListManager *) p)->count >= (u16) ((CListManager *) p)->capacity) {
        self->f11();
    }
    node                         = (u8 *) ((CListManager *) p)->unk_20;
    ((CListManager *) p)->unk_20 = (u8 *) ((ListNode *) node)->next;
    if ((u8 *) ((CListManager *) p)->unk_20 == 0) {
        ((CListManager *) p)->unk_24 = 0;
    }
    *(void **) node = value;
    head            = (u8 *) ((CListManager *) p)->head;
    wasEmpty        = (head == 0);
    if (wasEmpty) {
        *(u8 **) (p + 8)          = node;
        *(u8 **) (p + 4)          = *(u8 **) (p + 8);
        ((ListNode *) node)->next = 0;
        ((ListNode *) node)->prev = 0;
    }
    if (!wasEmpty) {
        ((ListNode *) node)->prev = 0;
        *(u8 **) (node + 4)       = head;
        *(u8 **) (head + 8)       = node;
        *(u8 **) (p + 4)          = node;
    }
    ((CListManager *) p)->count = (u16) (((CListManager *) p)->count + 1);
}
