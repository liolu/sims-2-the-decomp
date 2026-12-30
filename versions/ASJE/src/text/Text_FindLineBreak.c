/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 Text_MeasureWidth(void *);
extern u8 gScreen;
extern u8 gTextContexts;
extern u8 gTextParam1;

/* Returns where to cut string string so it fits in maxWidth pixels: space, hyphen, newline or end. */
u8 *Text_FindLineBreak(u8 *string, s32 maxWidth) {
    u8 *p;
    u8 *breakAt;
    s32 width;
    s32 advance;
    u8 *font;
    s32 glyph;
    s32 ch;

    breakAt = 0;
    p       = string;
    width   = 0;
    advance = 0;
    for (; (ch = *p) != 0 && width <= maxWidth; p++) {
        if (ch == 0xA) {
            breakAt = p;
            break;
        }
        if (ch == 0x40) {
            p++;
            width += Text_MeasureWidth(&gTextParam1 + ((*p - 0x31) << 6));
            continue;
        }
        if (ch == 0x20 || ch == 0x2D) {
            breakAt = p;
        }
        font    = *(u8 **) (&gTextContexts + *(s32 *) &gScreen * 0x44 + 8);
        advance = 0;
        if (ch != 0) {
            glyph = ch - *(u16 *) (font + 0xA);
            if (glyph >= 0 && glyph <= *(u16 *) (font + 0xC) - *(u16 *) (font + 0xA)) {
                advance = (*(u8 **) (font + 0x14))[glyph];
            } else {
                advance = (*(u8 **) (font + 0x14))[1];
            }
        }
        width += advance;
    }
    if (ch == 0) {
        if (width <= maxWidth) {
            breakAt = p;
        }
    }
    return breakAt;
}
