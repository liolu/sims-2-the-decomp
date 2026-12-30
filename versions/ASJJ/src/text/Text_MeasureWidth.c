/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad[0xa];
    u16 first;
    u16 last;
    u8 pad2[0x14 - 0xe];
    u8 *widths;
} Font;

typedef struct {
    u8 pad[8];
    Font *small;
    Font *big;
    u8 pad2[0x44 - 0x10];
} Ctx;

extern s32 gScreen;
extern Ctx gTextContexts[];
extern u8 gTextParam1[][0x40];

s32 Text_MeasureWidth(u8 *s);

static inline s32 GetWidth(Font *f, u32 code) {
    s32 w = 0;
    if (code != 0) {
        w = code - f->first;
        if (w >= 0 && w <= f->last - f->first) {
            w = f->widths[w];
        } else {
            w = f->widths[1];
        }
    }
    return w;
}

/* Returns the width in pixels of string str in the current font, parameters @1 to @5 included. */
s32 Text_MeasureWidth(u8 *str) {
    Font *font;
    u32 c;
    s32 width;
    u32 b;
    width = 0;
    c     = *str;
    while (c != 0) {
        if (c == 0x40) {
            c = *++str;
            width += Text_MeasureWidth(gTextParam1[c - 0x31]);
        } else {
            if (c >= 0xf0) {
                b    = *++str;
                font = gTextContexts[gScreen].big;
                c    = (u16) (b + (b << 8));
            } else {
                font = gTextContexts[gScreen].small;
            }
            width += GetWidth(font, c);
        }
        c = *++str;
    }
    return width;
}
