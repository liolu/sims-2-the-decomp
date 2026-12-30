/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IVBlankProcess_BaseDtor();
extern M2C_UNK CSimpleScroller_vtable;

/* Destructor of the background scroller: removes it from the list of VBlank processes. */
M2C_UNK **CSimpleScroller_Dtor(M2C_UNK **self) {
    *self = &CSimpleScroller_vtable;
    IVBlankProcess_BaseDtor();
    return self;
}
