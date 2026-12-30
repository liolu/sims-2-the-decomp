/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

/* Applies a fine slide to the value according to parameter param (0xFx down, 0xxF up), between 0 and maxValue;
 * returns 0x10 if the slide continues on every tick. */
s32 Music_ApplyFineSlide(u8 *value, s32 param, u32 maxValue) {
    s32 highNibble;
    s32 result;
    s32 step;
    s32 lowNibble;

    result    = 0;
    step      = 0;
    lowNibble = param & 0xF;
    if ((lowNibble == 0) || (highNibble = param & 0xF0, (highNibble == 0))) {
        result = 0x10;
        if ((param &= 0xF0) == 0xF0) {
            step = 0xF;
        } else if (lowNibble == 0xF) {
            step = -0xF;
        }
    } else if (lowNibble == 0xF) {
        step = param >> 4;
    } else if (highNibble == 0xF0) {
        step = 0 - lowNibble;
    }
    if (step != 0) {
        *value += step;
        if ((u32) *value > maxValue) {
            if (step < 0) {
                *value = 0;
            } else {
                *value = (u8) maxValue;
            }
        }
    }
    return result;
}
