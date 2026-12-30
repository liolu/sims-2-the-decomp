/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CPaletteButton_vtable;

/* Deleting destructor of a color button of the painting screen: runs the base destructor, then frees its memory. */
M2C_UNK **CPaletteButton_DeletingDtor(M2C_UNK **self) {
    *self = &CPaletteButton_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(self);
    return self;
}
