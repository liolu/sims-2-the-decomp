/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 data_02124798[];
extern u8 data_0212479c[];
extern u8 data_021247a4[];
extern u8 data_021247c0[];
extern u8 data_021247dc[];
extern u8 data_02124800[];
extern u8 data_02124824[];
extern u8 data_02124864[];
extern u8 data_021248a4[];
extern u8 data_021248e4[];

/* Starts a button animation: button = 0 scare (top) or 1 subdue (bottom); animState = 0 off, 1 lighting up, 2 lit,
 * 3 success, 4 failure. */
void CCrimeMGMenu_SetButtonAnim(CCrimeMGMenu *self, s32 button, u32 animState) {
    if (button == 0) {
        self->scareFrame     = 0;
        self->scareState     = animState;
        self->scareAnimating = 1;
        switch (animState) {
            case 0:
                self->scareFrames = data_0212479c;
                break;
            case 1:
                self->scareFrames = data_021247c0;
                break;
            case 2:
                self->scareFrames = data_02124800;
                break;
            case 3:
                self->scareFrames = data_02124824;
                break;
            case 4:
                self->scareFrames = data_02124864;
                break;
        }
    } else {
        self->arrestFrame     = 0;
        self->arrestState     = animState;
        self->arrestAnimating = 1;
        switch (animState) {
            case 0:
                self->arrestFrames = data_02124798;
                break;
            case 1:
                self->arrestFrames = data_021247a4;
                break;
            case 2:
                self->arrestFrames = data_021247dc;
                break;
            case 3:
                self->arrestFrames = data_021248a4;
                break;
            case 4:
                self->arrestFrames = data_021248e4;
                break;
        }
    }
}
