/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
#include "nds_regs.h"
struct U16S {
    u16 v;
};
struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" M2C_UNK CActorSprite_PlayAnimScript(void *, s32, s32);
extern "C" M2C_UNK Bg_SetControl(s32, U16S);
extern "C" u8 data_ov009_0214c05c[];

/* Prepares the display for state state (0 to 5): duration in frames at +0x10, power button animation, and clears
 * the find texts in state 3. */
extern "C" void MetalDetector_SetDisplayState(MetalDetector *display, s32 state) {
    void *textSprite;
    s32 slot;

    switch (state) {
        case 1:
            display->transitionTimer = 0x14;
            return;
        case 2:
            display->transitionTimer = 0xB;
            CActorSprite_PlayAnimScript(display->powerButton, 0x3FA, 0);
            *(s32 *) ((u8 *) display->powerButton + 4) = *(s32 *) ((u8 *) display->powerButton + 4) | 0x10;
            return;
        case 4:
            display->transitionTimer = 0xB;
            CActorSprite_PlayAnimScript(display->powerButton, 0x3F9, 0);
            Bg_SetControl(1, *(U16S *) data_ov009_0214c05c);
            return;
        case 0:
            display->transitionTimer = 1;
            return;
        case 5:
            display->transitionTimer = 0x40;
            return;
        case 3:
            *(volatile u32 *) REG_DISPCNT_SUB = *(volatile u32 *) REG_DISPCNT_SUB | 0x2000;
            *(volatile u16 *) REG_WINOUT_SUB  = *(volatile u16 *) REG_WINOUT_SUB & ~0x10;
            slot                              = 0;
            do {
                textSprite = ((void **) &display->textSprites)[slot];
                if (textSprite != NULL) {
                    if (textSprite != NULL) {
                        ((VA *) textSprite)->f1();
                    }
                    ((void **) &display->textSprites)[slot] = NULL;
                }
                slot += 1;
            } while (slot < 4);
            return;
        default:
            return;
    }
}
