/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IVBlankProcess_BaseDtor();
extern M2C_UNK IHBlankEffect_vtable;

/* Destructor of the base of the per-scanline effects: removes its VBlank process and frees the memory. */
M2C_UNK **IHBlankEffect_DeletingDtor(M2C_UNK **self) {
    *self = &IHBlankEffect_vtable;
    IVBlankProcess_BaseDtor();
    Mem_Delete(self);
    return self;
}
