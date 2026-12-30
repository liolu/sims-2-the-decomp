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
    virtual M2C_UNK f10(s32);
};

/* Searches the value value in the list, parallel chains included, and removes its node. */
extern "C" void CListManagerParallel_Remove(void *self, s32 value) {
    s32 found;
    found = ((VC0 *) (self))->f16(value);
    if (found == 0) {
        return;
    }
    ((VC1 *) (self))->f10(found);
    ((CListManagerParallel *) self)->count = (u16) (((CListManagerParallel *) self)->count - 1);
}
