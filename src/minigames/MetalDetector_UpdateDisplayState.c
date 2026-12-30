/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
#include "nds_regs.h"

typedef struct {
    s32 v;
} W;
extern u8 gPerspectiveBg[];
extern u32 data_027e20d0;
extern void Bg_SetPerspectivePitch(void *, W, s32);

/* Animates the transition of state state (ground tilt, screen fade, blinking texts) and returns 1 when the counter
 * +0x10 reaches 0. */
s32 MetalDetector_UpdateDisplayState(MetalDetector *display, s32 state) {
    struct {
        s32 a;
        s32 b;
    } fr;
    s32 tmp;
    s64 prod;
    u32 t;
    u8 *sprite;
    s32 i;
    s32 z;

    switch (state) {
        case 1:
            *(volatile u16 *) REG_WIN0H_SUB = z = 0;
            *(volatile u16 *) REG_WIN0V_SUB     = z;
            tmp                                 = display->unk_C;
            fr.b                                = tmp;
            fr.a = (s32) ((((s64) (s32) ((0x14 - display->transitionTimer) << 12)) * tmp + 0x800) >> 12);
            Bg_SetPerspectivePitch(gPerspectiveBg, *(W *) &fr, z);
            display->transitionTimer -= 1;
            break;
        case 0:
            *(volatile u16 *) REG_WIN0H_SUB = 0;
            *(volatile u16 *) REG_WIN0V_SUB = 0;
            display->transitionTimer -= 1;
            break;
        case 2:
            t                               = display->transitionTimer << 2;
            *(volatile u16 *) REG_WIN0H_SUB = 0x55AC;
            *(volatile u16 *) REG_WIN0V_SUB = (u16) (((t + 0x23) << 8) | (0x7B - t));
            display->transitionTimer -= 1;
            break;
        case 3:
            *(volatile u16 *) REG_WIN0H_SUB = 0x55AC;
            *(volatile u16 *) REG_WIN0V_SUB = 0x237B;
            break;
        case 4:
            t                               = 0x2C - (display->transitionTimer << 2);
            *(volatile u16 *) REG_WIN0H_SUB = 0x55AC;
            *(volatile u16 *) REG_WIN0V_SUB = (u16) (((t + 0x23) << 8) | (0x7B - t));
            display->transitionTimer -= 1;
            break;
        case 5:
            if (display->transitionTimer < 0x40) {
                *(volatile u32 *) REG_DISPCNT_SUB &= ~0x2000;
                *(volatile u16 *) REG_WINOUT_SUB |= 0x10;
            }
            sprite = (u8 *) display->targetSprite;
            ((u32 *) sprite)[1] &= ~1;
            data_027e20d0 = 0;
            sprite        = (u8 *) display->unk_50;
            if ((display->transitionTimer & 7) != 0) {
                ((u32 *) sprite)[1] |= 1;
            } else {
                ((u32 *) sprite)[1] &= ~1;
            }
            sprite = (u8 *) display->unk_54;
            if (sprite != 0) {
                if ((display->transitionTimer & 7) != 0) {
                    ((u32 *) sprite)[1] |= 1;
                } else {
                    ((u32 *) sprite)[1] &= ~1;
                }
            }
            display->transitionTimer -= 1;
            if (display->transitionTimer <= 1) {
                for (i = 0; i < 4; i++) {
                    sprite = ((u8 **) &display->textSprites)[i];
                    if (sprite != 0) {
                        ((u32 *) sprite)[1] &= ~1;
                    }
                }
            }
            break;
        default:
            break;
    }
    return display->transitionTimer == 0;
}
