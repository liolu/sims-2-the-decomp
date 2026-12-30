/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CMoodMeter_Draw(void *);

/* Slides the shown value +0x10 toward the target +0xC by 2 points per frame and redraws the meter if it changed. */
void CMoodMeter_Update(CMoodMeter *self) {
    volatile s32 scratch[14];
    s32 target;

    target      = self->targetPixels;
    scratch[11] = target;
    scratch[2]  = target;
    if (self->shownPixels < target) {
        scratch[0]        = 0x2000;
        scratch[3]        = 0x2000;
        self->shownPixels = self->shownPixels + 0x2000;
        target            = self->targetPixels;
        scratch[10]       = target;
        scratch[4]        = target;
        if (self->shownPixels > target) {
            scratch[5]        = target;
            self->shownPixels = target;
        }
        self->flags = self->flags | 1;
    } else {
        scratch[6] = target;
        if (self->shownPixels > target) {
            scratch[1]        = 0x2000;
            scratch[7]        = 0x2000;
            self->shownPixels = self->shownPixels - 0x2000;
            target            = self->targetPixels;
            scratch[12]       = target;
            scratch[8]        = target;
            if (self->shownPixels < target) {
                scratch[9]        = target;
                self->shownPixels = target;
            }
            self->flags = self->flags | 1;
        }
    }
    if ((self->flags & 1) == 0) {
        return;
    }
    CMoodMeter_Draw(self);
    self->flags = self->flags & ~1;
}
