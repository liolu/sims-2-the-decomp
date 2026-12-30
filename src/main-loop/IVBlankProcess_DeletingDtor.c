/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func02053384Vtbl {
    u8 unk_00[0xC];
    void (*unk_0C)(void **, M2C_UNK **);
} Func02053384Vtbl;

M2C_UNK Mem_Delete(M2C_UNK **);

/* Destructor of a VBlank process: removes it from the gVBlankProcesses list then frees the object. */
M2C_UNK **IVBlankProcess_DeletingDtor(M2C_UNK **self) {
    *self = &IVBlankProcess_vtable;
    ((Func02053384Vtbl *) gVBlankProcesses)->unk_0C(&gVBlankProcesses, self);
    Mem_Delete(self);
    return self;
}
