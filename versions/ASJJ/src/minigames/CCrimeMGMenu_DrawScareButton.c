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
extern u8 data_021247a0;
extern u8 data_0212479c;

/* Shows the next frame of the top button, which scares the goon, alternating two buffers of layer 2, then chains
 * to the off state at the end of the animation. */
void CCrimeMGMenu_DrawScareButton(void *self) {
    CCrimeMGMenu *menu;
    u8 *quadBytes;
    U16Pair destPos;
    U8x4 srcQuad;

    ((u8 *) menu) = (u8 *) self;
    if (menu->scareAnimating == 0) {
        return;
    }
    quadBytes    = (u8 *) &srcQuad;
    quadBytes[0] = 0;
    quadBytes[1] = 0;
    quadBytes[2] = 0;
    quadBytes[3] = 0;
    destPos.a    = 8;
    destPos.b    = 0;
    Bg_LoadFileWithControl(*(U16One *) (&data_021247a0 + menu->scareBuffer * 2), ((u16 *) menu->scareFrames)[menu->scareFrame],
                           1, 0, 0, 0, 0x100, destPos, srcQuad, 1);
    Bg_SetControlHidden(2, *(U16One *) (&data_021247a0 + menu->scareBuffer * 2));
    menu->scareFrame = (u8) (menu->scareFrame + 1);
    if (((u16 *) menu->scareFrames)[menu->scareFrame] == 0) {
        menu->scareFrame = 0;
        switch (menu->scareState) {
            case 0:
                menu->scareAnimating = 0;
                break;
            case 1:
            case 2:
                menu->scareAnimating = 0;
                if (menu->canScare == 0) {
                    CCrimeMGMenu_SetButtonAnim(menu, 0, 0);
                }
                break;
            case 3:
            case 4:
                menu->scareState  = 0;
                menu->scareFrames = &data_0212479c;
                break;
        }
    }
    if (menu->scareBuffer == 0) {
        menu->scareBuffer = 1;
    } else {
        menu->scareBuffer = 0;
    }
}
