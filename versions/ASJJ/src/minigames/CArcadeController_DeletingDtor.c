/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
M2C_UNK CController_BaseDtor(void *);
M2C_UNK ControllerParams_Dtor(void *);
M2C_UNK Mem_Delete(void *);
M2C_UNK Sound_Stop();
extern u8 data_0211dcf4;
extern u8 CArcadeController_vtable;

/* Deleting destructor: closes the demo of games 3, 5 and 6, stops the ambient sound (+0x9C) and frees the
 * controller. */
void *CArcadeController_DeletingDtor(CArcadeController *self) {
    u8 gameMode;
    s32 hasDemo;
    self->vtable = &CArcadeController_vtable;
    gameMode     = self->gameMode;
    switch (gameMode) {
        case 3:
        case 5:
        case 6:
            hasDemo = 1;
            break;
        default:
            hasDemo = 0;
            break;
    }
    if (hasDemo != 0) {
        (*(void (**)(void))(&data_0211dcf4 + gameMode * 0xC))();
    }
    if (self->ambientSound != 0) {
        Sound_Stop();
        self->ambientSound = 0;
    }
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
