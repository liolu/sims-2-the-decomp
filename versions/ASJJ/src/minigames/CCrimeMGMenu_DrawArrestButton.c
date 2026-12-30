/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8x4;

M2C_UNK Bg_LoadFileWithControl(U16One, u16, s32, s32, s32, s32, s32, U16Pair, U8x4, s32);
M2C_UNK Bg_SetControlHidden(s32, U16One);
M2C_UNK CCrimeMGMenu_SetButtonAnim(void *, s32, s32);
extern u8 data_02124794;
extern u8 data_02124798;

/* Shows the next frame of the bottom button, which subdues the goon, alternating two buffers of layer 1, then
 * chains to the off state at the end of the animation. */
void CCrimeMGMenu_DrawArrestButton(void *self) {
    CCrimeMGMenu *menu;
    u8 *quadBytes;
    U16Pair destPos;
    U8x4 srcQuad;

    ((u8 *) menu) = (u8 *) self;
    if (menu->arrestAnimating == 0) {
        return;
    }
    quadBytes    = (u8 *) &srcQuad;
    quadBytes[0] = 0;
    quadBytes[1] = 0;
    quadBytes[2] = 0;
    quadBytes[3] = 0;
    destPos.a    = 8;
    destPos.b    = 0xe;
    Bg_LoadFileWithControl(*(U16One *) (&data_02124794 + menu->arrestBuffer * 2),
                           ((u16 *) menu->arrestFrames)[menu->arrestFrame], 1, 0, 0, 0, 0x100, destPos, srcQuad, 1);
    Bg_SetControlHidden(1, *(U16One *) (&data_02124794 + menu->arrestBuffer * 2));
    menu->arrestFrame = (u8) (menu->arrestFrame + 1);
    if (((u16 *) menu->arrestFrames)[menu->arrestFrame] == 0) {
        menu->arrestFrame = 0;
        switch (menu->arrestState) {
            case 0:
                menu->arrestAnimating = 0;
                break;
            case 1:
            case 2:
                menu->arrestAnimating = 0;
                if (menu->canCapture == 0) {
                    CCrimeMGMenu_SetButtonAnim(menu, 1, 0);
                }
                break;
            case 3:
            case 4:
                menu->arrestState  = 0;
                menu->arrestFrames = &data_02124798;
                break;
        }
    }
    if (menu->arrestBuffer == 0) {
        menu->arrestBuffer = 1;
    } else {
        menu->arrestBuffer = 0;
    }
}
