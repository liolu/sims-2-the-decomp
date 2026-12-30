/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 data_02124b30[];
extern u8 data_02124b34[];
extern u8 data_02124b3c[];
extern u8 data_02124b58[];
extern u8 data_02124b74[];
extern u8 data_02124b98[];
extern u8 data_02124bbc[];
extern u8 data_02124bfc[];
extern u8 data_02124c3c[];
extern u8 data_02124c7c[];

/* Starts a button animation: button = 0 scare (top) or 1 subdue (bottom); animState = 0 off, 1 lighting up, 2 lit,
 * 3 success, 4 failure. */
void CCrimeMGMenu_SetButtonAnim(CCrimeMGMenu *self, s32 button, u32 animState) {
    if (button == 0) {
        self->scareFrame     = 0;
        self->scareState     = animState;
        self->scareAnimating = 1;
        switch (animState) {
            case 0:
                self->scareFrames = data_02124b34;
                break;
            case 1:
                self->scareFrames = data_02124b58;
                break;
            case 2:
                self->scareFrames = data_02124b98;
                break;
            case 3:
                self->scareFrames = data_02124bbc;
                break;
            case 4:
                self->scareFrames = data_02124bfc;
                break;
        }
    } else {
        self->arrestFrame     = 0;
        self->arrestState     = animState;
        self->arrestAnimating = 1;
        switch (animState) {
            case 0:
                self->arrestFrames = data_02124b30;
                break;
            case 1:
                self->arrestFrames = data_02124b3c;
                break;
            case 2:
                self->arrestFrames = data_02124b74;
                break;
            case 3:
                self->arrestFrames = data_02124c3c;
                break;
            case 4:
                self->arrestFrames = data_02124c7c;
                break;
        }
    }
}
