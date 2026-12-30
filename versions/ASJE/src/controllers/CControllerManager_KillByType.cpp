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
    virtual s32 f8(void *a, s32 b);
};
extern "C" M2C_UNK CControllerManager_KillChildren(void *);

/* Marks for death the controller of type type if node exists. A non-zero killChildren also kills all its children. */
extern "C" void CControllerManager_KillByType(u8 *arg0, u16 type, s32 killChildren) {
    void **node;
    s32 r;
    void *self = arg0;
    node       = *(void ***) (arg0 + 4);
    if (node == 0) {
        return;
    }
    do {
        u8 *controller = *(u8 **) node;
        if (type == *(u16 *) (controller + 0x10)) {
            controller[0x12] = controller[0x12] | 1;
            if (killChildren != 0) {
                CControllerManager_KillChildren(self);
            }
        }
        r    = ((VB *) self)->f8(node, 0);
        node = (void **) r;
    } while (r != 0);
}
