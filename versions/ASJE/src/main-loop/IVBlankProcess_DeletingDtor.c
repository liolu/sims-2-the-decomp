/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
extern M2C_UNK IVBlankProcess_vtable;
extern void *gVBlankProcesses;

/* Destructor of a VBlank process: removes it from the gVBlankProcesses list then frees the object. */
M2C_UNK **IVBlankProcess_DeletingDtor(M2C_UNK **self) {
    *self = &IVBlankProcess_vtable;
    M2C_FIELD(gVBlankProcesses, M2C_UNK(**)(void **, M2C_UNK **), 0xC)(&gVBlankProcesses, self);
    Mem_Delete(self);
    return self;
}
