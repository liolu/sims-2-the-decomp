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
    virtual void f10();
    virtual M2C_UNK f11();
};

extern "C" s32 CListManager_InsertIfEmpty(void *, void *);
extern "C" M2C_UNK CListManager_InsertLast(void *, void *, void *);

/* Inserts the value value relative to the node node: mode = 0 appends after, 1 adds in parallel. */
extern "C" void CListManagerParallel_InsertParallel(void *self, s32 value, void *node, s32 mode) {
    void *newNode;
    void *anchor;

    anchor = node;
    if ((u32) ((CListManagerParallel *) self)->count >= (u32) (u16) ((CListManagerParallel *) self)->capacity) {
        ((VC0 *) (self))->f11();
    }
    newNode                        = (void *) ((CListManagerParallel *) self)->freeHead;
    M2C_FIELD(self, void **, 0x20) = (void *) M2C_FIELD(newNode, void **, 4);
    if ((void *) ((CListManagerParallel *) self)->freeHead == NULL) {
        ((CListManagerParallel *) self)->freeTail = 0;
    }
    ((ParallelNode *) newNode)->value = value;
    switch (mode) {                                 /* irregular */
        case 0:
            CListManager_InsertLast(self, newNode, anchor);
            break;
        case 1:
            if (anchor == NULL) {
                anchor = (void *) ((CListManagerParallel *) self)->tail;
            }
            if (CListManager_InsertIfEmpty(self, newNode) == 0) {
                if (M2C_FIELD(anchor, s32 *, 0xC) != 0) {
                    do {
                        anchor = M2C_FIELD(anchor, void **, 0xC);
                    } while (M2C_FIELD(anchor, s32 *, 0xC) != 0);
                }
                M2C_FIELD(anchor, void **, 0xC)   = newNode;
                M2C_FIELD(newNode, void **, 0x10) = anchor;
                M2C_FIELD(newNode, void **, 4)    = NULL;
                ((ParallelNode *) newNode)->prev  = 0;
            }
            break;
    }
    ((CListManagerParallel *) self)->count = (u16) (((CListManagerParallel *) self)->count + 1);
}
