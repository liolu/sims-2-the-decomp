/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CCreateASim_Name_vtable[];
extern u8 CCreateASimMenu_vtable[];
extern u8 *gState;
s32 strlen(void *arg0);
void Keyboard_Dtor(void *arg0);
void SpriteGroup_Dtor(void *arg0);

/* Destructor of the name page: copies the 8 typed bytes to State+0x53 if the name is not empty, then destroys
 * keyboard and sprites. */
u8 *CCreateASim_Name_Dtor(u8 *self) {
    s8 *typedName;
    s32 i;

    typedName     = (s8 *) (self + 0x70);
    *(u8 **) self = CCreateASim_Name_vtable;
    if (strlen(typedName) != 0) {
        for (i = 0; i < 0x10; i++) {
            (*(u8 **) &gState)[i + 0x53] = typedName[i];
        }
    }
    Keyboard_Dtor(self + 0x14);
    *(u8 **) self = CCreateASimMenu_vtable;
    SpriteGroup_Dtor(self + 8);
    return self;
}
