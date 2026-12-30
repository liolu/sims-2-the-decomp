/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VB {
    virtual void v0();
    virtual void *v1();
    virtual void v2();
    virtual void v3(VB *o);
    virtual void v4();
    virtual void *v5();
    u8 pad[0xe];
    u8 fl;
};

extern "C" {
VB **CControllerManager_NextNode(...);
s32 CController_GetFlags(...);
VB *ListNode_GetData(...);
void *CControllerManager_PurgeFrom(VB *arg0, s32 arg1, VB **arg2);
}

static inline void Fin(VB *a0, VB *o) {
    a0->v3(o);
    o->v5();
    if (o != 0) {
        o->v1();
    }
}

/* Recursively walks a branch, removing and destroying each controller marked for death (+0x12 bit 0) after calling
 * OnDeactivate. */
void *CControllerManager_PurgeFrom(VB *self, s32 head, VB **node) {
    VB **a;
    VB **b;
    VB **c;
    VB *d;
    VB *r;
    s32 t;
    void *p;
    if (node == 0) {
        return self;
    }
    a = CControllerManager_NextNode(self, head, node, 0);
    if (a != 0) {
        b = CControllerManager_NextNode(self, head, a, 0);
        if (b != 0) {
            c = CControllerManager_NextNode(self, head, b, 0);
            if (c != 0) {
                CControllerManager_PurgeFrom(self, head, CControllerManager_NextNode(self, head, c, 0));
                d = ListNode_GetData(c);
                if (CController_GetFlags() & 1) {
                    Fin(self, d);
                }
            }
            r = *b;
            if (r->fl & 1) {
                Fin(self, r);
            }
        }
        r = *a;
        if (r->fl & 1) {
            Fin(self, r);
        }
    }
    r = *node;
    t = r->fl & 1;
    if (t == 0) {
        return (void *) t;
    }
    self->v3(r);
    p = r->v5();
    if (r == 0) {
        return p;
    }
    return r->v1();
}
