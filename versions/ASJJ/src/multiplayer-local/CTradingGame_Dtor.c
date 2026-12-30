#include "classes.h"
#include "game.h"
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CTradingGame_vtable;
extern M2C_UNK data_02136688;

/* Destroys the wireless trading screen: restores the vtables without freeing the object memory. */
void CTradingGame_Dtor(CTradingGame *self) {
    self->vtable          = &CTradingGame_vtable;
    self->secondaryVtable = &data_02136688;
    self->vtable          = &CMenu_vtable;
}
