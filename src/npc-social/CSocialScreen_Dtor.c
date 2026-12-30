/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK SpriteGroup_Dtor();
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CSocialScreen_vtable;

/* Destructor of the touch screen of the social game: destroys the sprite group at +0x24. */
M2C_UNK **CSocialScreen_Dtor(M2C_UNK **self) {
    *self = &CSocialScreen_vtable;
    SpriteGroup_Dtor((u8 *) self + 0x24);
    *self = &CMenu_vtable;
    return self;
}
