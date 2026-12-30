/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual ~VA();
    virtual void f1();
};

extern "C" u8 CCreateASim_vtable[];
extern "C" u8 CMenu_vtable[];
extern "C" void Mem_Delete(void *arg0);

/* Deleting destructor of the CCreateASim menu: destroys the active page +0x58 then frees the menu memory. */
extern "C" u8 *CCreateASim_DeletingDtor(u8 *self) {
    VA *activePage;

    *(u8 **) self = CCreateASim_vtable;
    activePage    = *(VA **) (self + 0x58);
    if (activePage != 0) {
        delete activePage;
        *(VA **) (self + 0x58) = 0;
    }
    *(u8 **) self = CMenu_vtable;
    Mem_Delete(self);
    return self;
}
