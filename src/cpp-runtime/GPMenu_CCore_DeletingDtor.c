/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK Mem_Delete(void *);
M2C_UNK IVBlankProcess_BaseDtor(void *);
extern M2C_UNK CMenu_vtable;
extern M2C_UNK GPMenu_CCore_vtable;
extern M2C_UNK data_0213205c;

/* Destroys the main touch screen menu, removes its VBlank process (+0x24) and frees the memory. */
void *GPMenu_CCore_DeletingDtor(GPMenu_CCore *self) {
    self->vtable = &GPMenu_CCore_vtable;
    self->unk_24 = &data_0213205c;
    IVBlankProcess_BaseDtor((u8 *) &self->unk_24);
    self->vtable = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
