/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CTradingGame_vtable;
extern M2C_UNK data_02136b9c;

/* Destroys the wireless trading screen: restores the vtables, then frees the object memory. */
void *CTradingGame_DeletingDtor(CTradingGame *self) {
    self->vtable                                  = &CTradingGame_vtable;
    M2C_FIELD(((CMenu *) self), M2C_UNK **, 0x24) = &data_02136b9c;
    self->vtable                                  = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
