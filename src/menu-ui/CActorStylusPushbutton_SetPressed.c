/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020179BCObj {
    u8 unk_00[0x14];
    s32 unk_14;
    u8 unk_18[0x78];
    s32 unk_90;
    s32 unk_94;
    s32 unk_98;
} Func020179BCObj;

M2C_UNK CActorSprite_SetFrame(void *, u8);
M2C_UNK CActorSprite_SetResource(void *, s32);

/* Changes the pressed state of the button to pressed and shows the matching resource among the two at +0x90. */
void CActorStylusPushbutton_SetPressed(void *self, s32 pressed) {
    Func020179BCObj *button = self;

    button->unk_14 = (button->unk_14 & ~0xF000) | (((button->unk_94 + pressed) & 0xF) << 0xC);
    CActorSprite_SetResource(button, button->unk_90 + (pressed * 8));
    CActorSprite_SetFrame(button, (u8) button->unk_98);
}
