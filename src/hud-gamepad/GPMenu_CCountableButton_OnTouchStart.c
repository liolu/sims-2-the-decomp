/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0206E420Obj {
    u8 unk_00[0xA];
    u16 unk_0A;
    u8 unk_0C[0x84];
    s32 unk_90;
} Func0206E420Obj;

M2C_UNK GPMenu_CTabPockets_SelectCountable(s32, u16);
M2C_UNK Sound_Play(s32);

/* Touch on a counted item: plays sound 0x16A and shows its name and description. */
void GPMenu_CCountableButton_OnTouchStart(void *self) {
    Func0206E420Obj *button = self;

    Sound_Play(0x16A);
    GPMenu_CTabPockets_SelectCountable(button->unk_90, button->unk_0A);
}
