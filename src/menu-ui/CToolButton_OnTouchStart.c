#include "m2c.h"

typedef struct Func0209E574Obj {
    u8 unk_00[0xA];
    u16 unk_0A;
    u8 unk_0C[0x84];
    s32 unk_90;
} Func0209E574Obj;

M2C_UNK CArtGallery_SelectTool(s32, u16);

/* When the stylus touches a tool, selects it in the owning painting screen (+0x90); the tool number is at +0xA. */
void CToolButton_OnTouchStart(void *self) {
    Func0209E574Obj *button = self;

    CArtGallery_SelectTool(button->unk_90, button->unk_0A);
}
