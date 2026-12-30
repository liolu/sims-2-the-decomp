/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK IVBlankProcess_BaseDtor(void *);
extern M2C_UNK CMenu_vtable;
extern M2C_UNK GPMenu_CCore_vtable;
extern M2C_UNK data_0213205c;

/* Destroys the main touch screen menu and removes its VBlank process (+0x24), without freeing the object. */
void *GPMenu_CCore_Dtor(GPMenu_CCore *self) {
    self->vtable = &GPMenu_CCore_vtable;
    self->unk_24 = &data_0213205c;
    IVBlankProcess_BaseDtor((u8 *) &self->unk_24);
    self->vtable = &CMenu_vtable;
    return self;
}
