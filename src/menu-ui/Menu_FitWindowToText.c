/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 Text_MeasureWidth(s32);
extern volatile s32 data_02132d7c;

/* Grows a window size (*width x *height cells) to hold the textId textId, wrapped at 226 pixels, with margin
 * margin and minimum height minHeight; *lineCount = number of lines. */
void Menu_FitWindowToText(s32 *width, s32 *height, s32 *lineCount, s32 textId, s32 margin, s32 minHeight) {
    s32 t;
    s32 a;
    s32 v;
    s32 b;
    s32 w;

    *lineCount += 1;
    v = Text_MeasureWidth(textId);
    t = v + margin;
    v = t / 8;
    if (t & 7) {
        v += 1;
    }
    a = *width;
    if (a <= v) {
        a = v;
    }
    *width = a;
    a      = *width;
    v      = data_02132d7c;
    w      = data_02132d7c;
    if (a >= v) {
        a = w;
    }
    *width = a;
    t      = t - margin;
    while (t > 0xE2) {
        t -= 0xE2;
        *lineCount += 1;
    }
    *width += 2;
    v       = *lineCount * 12;
    *height = v / 8 + 2;
    if ((*lineCount * 12) & 7) {
        *height += 1;
    }
    b = minHeight / 8;
    if (minHeight & 7) {
        b += 1;
    }
    a = *height;
    if (a <= b + 2) {
        a = b + 2;
    }
    *height = a;
}
