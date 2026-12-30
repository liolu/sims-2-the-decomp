/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual ~VA();
    virtual void f1();
};

extern "C" u8 CCreateASim_vtable[];
extern "C" u8 CMenu_vtable[];

/* Destructor of the CCreateASim menu: destroys the active page +0x58 and restores the CMenu vtable. */
extern "C" u8 *CCreateASim_Dtor(u8 *self) {
    VA *activePage;

    *(u8 **) self = CCreateASim_vtable;
    activePage    = *(VA **) (self + 0x58);
    if (activePage != 0) {
        delete activePage;
        *(VA **) (self + 0x58) = 0;
    }
    *(u8 **) self = CMenu_vtable;
    return self;
}
