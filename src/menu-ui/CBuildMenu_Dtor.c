/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CBuildMenu_vtable;

/* Simple destructor of the CBuildMenu room construction menu: restores the CMenu virtual table without freeing the
 * memory. */
void CBuildMenu_Dtor(M2C_UNK **self) {
    *self = &CBuildMenu_vtable;
    *self = &CMenu_vtable;
}
