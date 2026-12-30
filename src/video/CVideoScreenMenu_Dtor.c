/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CVideoScreenMenu_vtable;

/* Destructor of the video screen: restores the vtables, without freeing the object's memory. */
void CVideoScreenMenu_Dtor(M2C_UNK **self) {
    *self = &CVideoScreenMenu_vtable;
    *self = &CMenu_vtable;
}
