/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func020533c4Vtbl {
    u8 unk_00[0xC];
    void (*unk_0C)(void **, M2C_UNK **);
} Func020533c4Vtbl;

/* Destructor of a VBlank process: removes the object from the gVBlankProcesses list. */
M2C_UNK **IVBlankProcess_Dtor(M2C_UNK **self) {
    *self = &IVBlankProcess_vtable;
    ((Func020533c4Vtbl *) gVBlankProcesses)->unk_0C(&gVBlankProcesses, self);
    return self;
}
