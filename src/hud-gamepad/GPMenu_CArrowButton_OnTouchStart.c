/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0206E584Obj {
    u8 unk_00[0xA];
    u16 unk_0A;
    u8 unk_0C[0x84];
    s32 unk_90;
    s32 unk_94;
} Func0206E584Obj;

M2C_UNK CActorSprite_SetFrame(void *, M2C_UNK);
M2C_UNK GPMenu_CTabGoals_MoveSelection(s32, u16);

/* Touch on an arrow of the Goals tab: pressed image, moves the selection by one step and waits 10 frames before
 * repeating. */
void GPMenu_CArrowButton_OnTouchStart(void *self) {
    Func0206E584Obj *button = self;

    CActorSprite_SetFrame(button, 1);
    GPMenu_CTabGoals_MoveSelection(button->unk_90, button->unk_0A);
    button->unk_94 = 0xA;
}
