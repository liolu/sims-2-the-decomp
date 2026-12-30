/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern M2C_UNK gState;
extern u8 data_0211f9cc;
M2C_UNK CMoodMeter_Draw(u8 *);

/* Slides the gauge toward its value by 2 points per frame and redraws it if needed; palette depending on
 * State+0x216C. */
void CNPCMoodMeter_Update(CNPCMoodMeter *self) {
    volatile s32 t[14];
    s32 shown;
    s32 goal;
    u8 *state;

    state             = *(u8 **) &gState;
    self->paletteSlot = ((s8 *) &data_0211f9cc)[*(s32 *) (state + 0x2000 + 0x16C)];
    goal              = self->targetValue;
    t[11]             = goal;
    t[2]              = goal;
    shown             = self->shownValue;
    if (shown < goal) {
        t[0]             = 0x2000;
        t[3]             = 0x2000;
        self->shownValue = self->shownValue + 0x2000;
        goal             = self->targetValue;
        t[10]            = goal;
        t[4]             = goal;
        if (self->shownValue > goal) {
            t[5]             = goal;
            self->shownValue = goal;
        }
        self->dirtyFlags |= 1;
    } else {
        t[6] = goal;
        if (shown > goal) {
            t[1]             = 0x2000;
            t[7]             = 0x2000;
            self->shownValue = self->shownValue - 0x2000;
            goal             = self->targetValue;
            t[12]            = goal;
            t[8]             = goal;
            if (self->shownValue < goal) {
                t[9]             = goal;
                self->shownValue = goal;
            }
            self->dirtyFlags |= 1;
        }
    }
    if (self->dirtyFlags & 1) {
        CMoodMeter_Draw(((u8 *) self));
        self->dirtyFlags &= ~1;
    }
}
