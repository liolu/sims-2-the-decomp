/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK IVBlankProcess_vtable;
extern void *gVBlankProcesses;

/* Base destructor of VBlank processes: removes the object from the gVBlankProcesses list. */
M2C_UNK **IVBlankProcess_BaseDtor(M2C_UNK **self) {
    *self = &IVBlankProcess_vtable;
    M2C_FIELD(gVBlankProcesses, M2C_UNK(**)(void **, M2C_UNK **), 0xC)(&gVBlankProcesses, self);
    return self;
}
