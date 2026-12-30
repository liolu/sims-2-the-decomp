/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CCreateASim_Face_vtable[];
extern u8 CCreateASimMenu_vtable[];
void SpriteGroup_Dtor(void *arg0);

/* Destructor of the Create-a-Sim face page: destroys its sprite group at +8. */
u8 *CCreateASim_Face_Dtor(u8 *self) {
    *(u8 **) self = CCreateASim_Face_vtable;
    *(u8 **) self = CCreateASimMenu_vtable;
    SpriteGroup_Dtor(self + 8);
    return self;
}
