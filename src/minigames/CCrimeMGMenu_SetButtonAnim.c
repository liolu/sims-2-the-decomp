/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 data_02124c6c[];
extern u8 data_02124c70[];
extern u8 data_02124c78[];
extern u8 data_02124c94[];
extern u8 data_02124cb0[];
extern u8 data_02124cd4[];
extern u8 data_02124cf8[];
extern u8 data_02124d38[];
extern u8 data_02124d78[];
extern u8 data_02124db8[];

/* Starts a button animation: button = 0 scare (top) or 1 subdue (bottom); animState = 0 off, 1 lighting up, 2 lit,
 * 3 success, 4 failure. */
void CCrimeMGMenu_SetButtonAnim(CCrimeMGMenu *self, s32 button, u32 animState) {
    if (button == 0) {
        self->scareFrame     = 0;
        self->scareState     = animState;
        self->scareAnimating = 1;
        switch (animState) {
            case 0:
                self->scareFrames = data_02124c70;
                break;
            case 1:
                self->scareFrames = data_02124c94;
                break;
            case 2:
                self->scareFrames = data_02124cd4;
                break;
            case 3:
                self->scareFrames = data_02124cf8;
                break;
            case 4:
                self->scareFrames = data_02124d38;
                break;
        }
    } else {
        self->arrestFrame     = 0;
        self->arrestState     = animState;
        self->arrestAnimating = 1;
        switch (animState) {
            case 0:
                self->arrestFrames = data_02124c6c;
                break;
            case 1:
                self->arrestFrames = data_02124c78;
                break;
            case 2:
                self->arrestFrames = data_02124cb0;
                break;
            case 3:
                self->arrestFrames = data_02124d78;
                break;
            case 4:
                self->arrestFrames = data_02124db8;
                break;
        }
    }
}
