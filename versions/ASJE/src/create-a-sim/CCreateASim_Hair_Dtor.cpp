/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" u8 CCreateASim_Hair_vtable[];
extern "C" u8 CCreateASimMenu_vtable[];
extern "C" void SpriteGroup_Dtor(void *arg0);

/* Destructor of the hair page: destroys the eight hairstyle icons at +0x10 and the sprite group. */
extern "C" u8 *CCreateASim_Hair_Dtor(u8 *self) {
    VA *icon;
    s32 i;

    *(u8 **) self = CCreateASim_Hair_vtable;
    for (i = 0; i < 8; i++) {
        icon = ((VA **) (self + 0x10))[i];
        if (icon != 0) {
            icon->f1();
        }
        ((VA **) (self + 0x10))[i] = 0;
    }
    *(u8 **) self = CCreateASimMenu_vtable;
    SpriteGroup_Dtor(self + 8);
    return self;
}
