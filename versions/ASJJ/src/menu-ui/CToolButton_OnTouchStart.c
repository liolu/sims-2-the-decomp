#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CArtGallery_SelectTool(s32, u16);

/* When the stylus touches a tool, selects it in the owning painting screen (+0x90); the tool number is at +0xA. */
void CToolButton_OnTouchStart(CToolButton *self) {
    CArtGallery_SelectTool(self->scale.x, self->id);
}
