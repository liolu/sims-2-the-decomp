/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 data_ov000_0214e82c[];

void CActorSprite_PlayAnimScript(u8 *arg0, u16 arg1, s32 arg2);
void CActorSprite_SetFrame(u8 *arg0, s32 arg1);

/* Changes the state of button or light buttonId (sprites 5 to 9 of group +0x24): 0 off, 1 on, 2 blinking; stored
 * at +0xC9F3+buttonId. */
void CAlienAutopsy_SetButtonState(CAlienAutopsy *self, s32 buttonId, s32 buttonState) {
    u8 *sprite;
    volatile s32 pad[1];

    sprite = ((u8 **) *(u8 **) ((u8 *) self->spriteGroup))[buttonId];
    switch (buttonState) {
        case 0:
            CActorSprite_PlayAnimScript(sprite, 0xFFFF, 0);
            *(u32 *) (sprite + 4) = *(u32 *) (sprite + 4) & ~0x10;
            CActorSprite_SetFrame(sprite, 0);
            break;
        case 1:
            CActorSprite_PlayAnimScript(sprite, 0xFFFF, 0);
            *(u32 *) (sprite + 4) = *(u32 *) (sprite + 4) & ~0x10;
            CActorSprite_SetFrame(sprite, 1);
            break;
        case 2:
            CActorSprite_PlayAnimScript(sprite, *(u16 *) &data_ov000_0214e82c, 0);
            *(u32 *) (sprite + 4) = *(u32 *) (sprite + 4) | 0x10;
            break;
    }
    ((u8 *) ((u8 *) self + buttonId + 0xC000))[0x9F3] = (u8) buttonState;
}
