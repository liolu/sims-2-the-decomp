/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

s32 GPMenu_IsToolOwned(s32);
M2C_UNK GPMenu_CTabPockets_ReleaseTool(s32);
extern s32 gState;

/* End of a tool drag: if the tool is owned, handles its drop on the use button. */
void GPMenu_CToolButton_OnTouchEnd(GPMenu_CToolButton *self) {
    if (GPMenu_IsToolOwned(M2C_FIELD((gState + (self->id * 4)), s32 *, 0x4670)) == 0) {
        return;
    }
    GPMenu_CTabPockets_ReleaseTool(self->scale.x);
}
