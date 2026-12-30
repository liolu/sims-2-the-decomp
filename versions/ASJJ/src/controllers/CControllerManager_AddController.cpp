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
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual s32 f16(s32);
};
struct VC1 {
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
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual M2C_UNK f17(void *, s32, s32);
};
struct VC2 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual M2C_UNK f6();
};

extern "C" void *CControllerManager_CreateController(...);
extern "C" M2C_UNK CController_SaveCurrentAnim(...);

/* Creates a controller of the requested type and inserts it next to the current one, without suspending that one. */
extern "C" void *CControllerManager_AddController(void *self, s32 ctrlType, s32 initData, s32 afterType) {
    s32 insertAt;
    void *created;

    created = CControllerManager_CreateController();
    if (afterType != 0) {
        insertAt = ((VC0 *) (self))->f16(afterType);
        if (insertAt == 0) {
            insertAt = ((CControllerManager *) self)->currentNode;
        }
    } else {
        insertAt = ((CControllerManager *) self)->currentNode;
    }
    ((VC1 *) (self))->f17(created, insertAt, 1);
    CController_SaveCurrentAnim(created);
    ((VC2 *) (created))->f6();
    M2C_FIELD(created, s8 *, 0x15) = 1;
    return created;
}
