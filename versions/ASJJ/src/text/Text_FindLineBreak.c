/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 id;
    u16 cnt;
    void *p4;
    u8 b8;
    u8 pad9;
    u16 first;
    u16 last;
    u8 e;
    u8 padf;
    void *p10;
    u8 *widths;
    u32 *breaks; /* 2 bits per character: 2 = no line break before it, 1 = no break after the previous one either */
} Font;

typedef struct {
    u8 pad0[8];
    Font *latin;
    Font *kanji;
    u8 pad10[0x34];
} FontSet;

s32 Text_MeasureWidth(void *);
extern s32 gScreen;
extern FontSet gTextContexts[];
extern u8 gTextParam1[][0x40];

static inline s32 CharWidth(Font *f, u16 c) {
    s32 w = 0;
    if (c != 0) {
        s32 i = c - f->first;
        if (i >= 0 && i <= f->last - f->first) {
            w = f->widths[i];
        } else {
            w = f->widths[1];
        }
    }
    return w;
}

static inline s32 BreakFlag(Font *f, u16 c, s32 mask) {
    c -= f->first;
    return (f->breaks[c / 16] >> (c % 16 * 2)) & mask ? 1 : 0;
}

/* End of the first line of a text for a width of arg1: at a line feed, a space, a dash, or between two-byte characters
   that may be split. */

/* Returns where to cut string string so it fits in maxWidth pixels: space, hyphen, newline or end. */
u8 *Text_FindLineBreak(u8 *string, s32 maxWidth) {
    u8 *p;
    u8 *breakAt;
    u8 *hold;
    s32 total;
    u8 ch;
    u16 k;
    Font *f;

    breakAt = 0;
    p       = string;
    hold    = 0;
    total   = 0;
    for (; (ch = *p) != 0 && total <= maxWidth; p++) {
        if (ch == 0xA) {
            breakAt = p;
            break;
        }
        if (ch == 0x40) {
            p++;
            total += Text_MeasureWidth(gTextParam1[*p - 0x31]);
            if (total > maxWidth) {
                p--;
                breakAt = p;
                break;
            }
            continue;
        }
        if (ch >= 0xF0) {
            k = p[1] | ch << 8;
            f = gTextContexts[gScreen].kanji;
            total += CharWidth(f, k);
            if (BreakFlag(f, k, 2)) {
                hold = 0;
            } else if (BreakFlag(f, k, 1)) {
                if (hold == 0) {
                    breakAt = p;
                    hold    = p;
                }
            } else if (hold == 0) {
                breakAt = p;
            } else {
                hold = 0;
            }
            p++;
            continue;
        }
        if (ch == 0x20 || ch == 0x2D) {
            breakAt = p;
        }
        total += CharWidth(gTextContexts[gScreen].latin, ch);
    }
    if (*p == 0 && total <= maxWidth) {
        breakAt = p;
    }
    return breakAt;
}
