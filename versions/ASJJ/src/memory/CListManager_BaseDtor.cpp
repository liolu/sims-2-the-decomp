/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
extern M2C_UNK CListManager_vtable;
}
struct VD {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
};

/* Base destructor called by the classes derived from CListManager: empties the list. */
extern "C" M2C_UNK **CListManager_BaseDtor(M2C_UNK **self) {
    *self = (M2C_UNK *) &CListManager_vtable;
    ((VD *) self)->f7();
    return self;
}
