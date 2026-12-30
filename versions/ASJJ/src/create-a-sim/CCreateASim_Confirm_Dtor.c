/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CCreateASim_Confirm_vtable[];
extern u8 CCreateASimMenu_vtable[];
void SpriteGroup_Dtor(void *arg0);

/* Destructor of the Create-a-Sim confirmation page: destroys its sprite group at +8. */
u8 *CCreateASim_Confirm_Dtor(u8 *self) {
    *(u8 **) self = CCreateASim_Confirm_vtable;
    *(u8 **) self = CCreateASimMenu_vtable;
    SpriteGroup_Dtor(self + 8);
    return self;
}
