/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CCreateASimMenu_vtable;
void SpriteGroup_Dtor(u8 *);

/* Destructor of the base class of the Create-a-Sim pages: destroys the sprite group at +8. */
u8 *CCreateASimMenu_Dtor(u8 *self) {
    *(M2C_UNK *volatile *) self = &CCreateASimMenu_vtable;
    SpriteGroup_Dtor(self + 8);
    return self;
}
