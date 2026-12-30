/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CActorSprite_SetFrame(void *, s32);
extern u32 data_027e20d0;

/* Hides the detected buried object (+0x28) and stops the retrieve button animation, unless a find is being shown
 * (+0x12 = 1). */
void MetalDetector_HideTarget(MetalDetector *display) {
    void *sprite;
    void *button;

    sprite = display->targetSprite;
    if (sprite != 0) {
        *(u32 *) ((u8 *) sprite + 4) &= ~1u;
    }
    data_027e20d0 = 0;
    if (display->showingFind == 1) {
        return;
    }
    button                          = display->retrieveButton;
    *(u16 *) ((u8 *) button + 0x24) = 0xFFFF;
    button                          = display->retrieveButton;
    *(u32 *) ((u8 *) button + 4) &= ~0x10u;
    CActorSprite_SetFrame(display->retrieveButton, 0);
}
