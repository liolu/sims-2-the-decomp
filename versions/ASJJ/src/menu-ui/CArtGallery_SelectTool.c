/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 data_02124550[];
extern u8 data_02124560[];
extern u8 data_02124520[];
extern u8 data_0212452c[];
extern u8 data_02124538[];

void CActorSprite_SetResource(void *a, void *b);
M2C_UNK Sound_Play(M2C_UNK a);

/* Picks one of the 10 tool buttons (buttonIndex): changes the button images, the tool +0x34 (0 to 5), size +0x40
 * and brush mask +0x44, with sound 0x16A. */
void CArtGallery_SelectTool(CArtGallery *self, s32 buttonIndex) {
    u8 *button;
    s32 attributes;
    s32 buttonId;
    s32 previous;

    button                   = *(u8 **) ((u8 *) self + self->selectedButton * 4 + 0xc70);
    buttonId                 = *(u16 *) (button + 0xa);
    attributes               = *(s32 *) (button + 0x14);
    *(s32 *) (button + 0x14) = (attributes & ~0xf000) | ((data_02124550[buttonId] & 0xf) << 12);
    CActorSprite_SetResource(button, data_02124560 + *(u16 *) (button + 0xa) * 16);

    button                   = *(u8 **) ((u8 *) self + buttonIndex * 4 + 0xc70);
    buttonId                 = *(u16 *) (button + 0xa);
    attributes               = *(s32 *) (button + 0x14);
    *(s32 *) (button + 0x14) = (attributes & ~0xf000) | (((data_02124550[buttonId] + 1) & 0xf) << 12);
    CActorSprite_SetResource(button, data_02124560 + (*(u16 *) (button + 0xa) * 2 + 1) * 8);

    previous = self->selectedButton;
    if (buttonIndex != previous) {
        Sound_Play(0x16a);
    }
    self->selectedButton = buttonIndex;
    switch (buttonIndex) {
        case 0:
        case 1:
        case 2:
            self->paintState = 0;
            break;
        case 3:
        case 4:
        case 5:
            self->paintState = 1;
            break;
        case 6:
            self->paintState = 3;
            break;
        case 7:
            self->paintState = 2;
            break;
        case 8:
            self->paintState = 4;
            break;
        case 9:
            self->paintState = 5;
            break;
    }
    switch (buttonIndex) {
        case 0:
        case 3:
            self->brushSize = 0;
            self->brushMask = data_02124520;
            break;
        case 1:
        case 4:
            self->brushSize = 1;
            self->brushMask = data_0212452c;
            break;
        case 2:
        case 5:
            self->brushSize = 2;
            self->brushMask = data_02124538;
            break;
    }
}
