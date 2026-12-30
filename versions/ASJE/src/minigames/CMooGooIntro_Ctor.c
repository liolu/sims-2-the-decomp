/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 CMooGooIntro_vtable;
void CMenu_Ctor(void *, s32, s32, s32, s32);

/* Constructor of the Moogoo Monkey rules screen (menu 23): arg1 to arg3 are passed to CMenu, button +0x24 set to
 * zero. */
void *CMooGooIntro_Ctor(CMooGooIntro *self, s32 arg1, s32 arg2, s32 arg3) {
    CMenu_Ctor(self, 23, arg1, arg2, arg3);
    self->vtable      = &CMooGooIntro_vtable;
    self->startButton = 0;
    return self;
}
