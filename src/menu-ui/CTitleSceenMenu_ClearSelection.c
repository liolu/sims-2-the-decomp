#include "m2c.h"

typedef struct FuncOv01602149B8CObj {
    u8 unk_00[0x26];
    s8 unk_26;
} FuncOv01602149B8CObj;

/* State 4 of the title screen: resets the current choice +0x26 to -1; no transition to this state appears in the
 * other functions of the module. */
void CTitleSceenMenu_ClearSelection(void *self) {
    FuncOv01602149B8CObj *menu = self;

    menu->unk_26 = -1;
}
