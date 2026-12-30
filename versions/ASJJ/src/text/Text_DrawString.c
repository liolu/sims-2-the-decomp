/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Font {
    u8 pad0[8];
    u8 height;
    u8 pad9;
    u16 first;
    u16 last;
    u8 padE[2];
    u32 *offsets;
    u8 *widths;
    u32 *breaks;
    u8 *data;
} Font;

typedef struct Ctx {
    u8 pad0[8];
    Font *small;
    Font *big;
    s32 color;
    s32 fill;
    s32 attr;
    u8 pad1c[4];
    u16 *map;
    u8 pad24[4];
    u8 *tiles;
    u32 tileSize;
    s32 mode;
    u8 pad34[8];
    s32 dirty;
    s32 colorMode;
} Ctx;

extern s32 gScreen;
extern Ctx gTextContexts[];
extern u8 gTextParam1[][0x40];

void Text_FlipTile(u8 *);
void Text_CopyTilesToVram(u8 *, s32, u16 *, u8 *, s32);

/* Draws string str at pixel (x, y) using tiles from tile, substituting parameters @1 to @5. Returns the next tile. */
s32 Text_DrawString(s32 tile, s32 x, s32 y, u8 *str) {
    s32 inMacro;
    u32 c;
    u8 *out;
    s32 depth;
    u8 *data;
    u32 pattern;
    s32 columnsLeft;
    s32 rows;
    s32 px;
    u16 *map;
    u8 *tiles;
    Font *font;
    s32 fill;
    s32 row;
    u8 buf[0x100];
    u8 *dst;
    s32 rowsLeft;
    s32 glyph;
    s32 shift;
    s32 last;
    u32 words;
    Font *big;
    s32 color;
    u32 *src;
    Font *small;
    u8 *paramStack[4];
    s32 inkMode;
    u8 *out2;
    u16 *cell;
    s32 row2;
    u16 *cell2;

    big   = gTextContexts[gScreen].big;
    small = gTextContexts[gScreen].small;
    depth = 0;
    last  = 0;
    cell  = gTextContexts[gScreen].map + (x / 8 + (y / 8) * 32);
    map   = cell;
    tiles = gTextContexts[gScreen].tiles;
    color = gTextContexts[gScreen].color;
    x &= 7;
    if (big->height > small->height) {
        rows = ((y & 7) + big->height + 7) >> 3;
    } else {
        rows = ((y & 7) + small->height + 7) >> 3;
    }
    fill = gTextContexts[gScreen].fill;
    if (fill == -1) {
        out = buf;
        row = rows;
        while (row--) {
            src   = (u32 *) (tiles + (*cell & 0x3ff) * gTextContexts[gScreen].tileSize);
            words = gTextContexts[gScreen].tileSize >> 2;
            while (words--) {
                *(u32 *) out = *src++;
                out += 4;
            }
            if (*cell & 0x400) {
                Text_FlipTile(out - gTextContexts[gScreen].tileSize);
            }
            cell += 0x20;
        }
    } else {
        out = buf;
        if (gTextContexts[gScreen].mode == 1) {
            pattern = fill + (fill << 24) + (fill << 16) + (fill << 8);
            words   = rows << 4;
        } else {
            pattern = fill & 0xf;
            pattern += pattern << 4;
            pattern += pattern << 8;
            pattern += pattern << 16;
            words = rows << 3;
        }
        while (words--) {
            *(u32 *) out = pattern;
            out += 4;
        }
    }
    inMacro = 0;
    while ((c = *str) != 0 || inMacro != 0) {
        if (inMacro != 0 && c == 0) {
            str = paramStack[--depth];
            if (depth == 0) {
                inMacro = 0;
            }
            c = *str;
            if (c == 0) {
                break;
            }
        }
        if (depth < 4 && c == 0x40) {
            paramStack[depth] = str + 1;
            if (gTextParam1[str[1] - 0x31][0] != 0) {
                str     = gTextParam1[str[1] - 0x31];
                inMacro = 1;
                paramStack[depth]++;
                depth++;
            } else {
                str += 2;
                continue;
            }
        }
        c = *str;
        if (c < 0xf0) {
            font  = small;
            glyph = c - font->first;
        } else {
            c     = (u16) (c << 8) | *++str;
            font  = big;
            glyph = c - font->first;
        }
        if (glyph < 0 || glyph > font->last - font->first) {
            glyph = 1;
        }
        data        = font->data + font->offsets[glyph];
        shift       = 0;
        columnsLeft = font->widths[glyph];
        while (columnsLeft--) {
            if (gTextContexts[gScreen].mode == 1) {
                dst      = buf + (y & 7) * 8 + x;
                rowsLeft = font->height;
                while (rowsLeft--) {
                    if (shift == 8) {
                        data++;
                        shift = 0;
                    }
                    px = (*data >> shift) & 0xf;
                    if (px != 0) {
                        inkMode = gTextContexts[gScreen].colorMode;
                        if (inkMode == 0) {
                            last = px;
                        } else if (inkMode == 1) {
                            last = 0;
                        }
                        *dst = last + color;
                    }
                    dst += 8;
                    shift += 4;
                }
            } else {
                dst      = &buf[(x + (y & 7) * 8) / 2];
                rowsLeft = font->height;
                while (rowsLeft--) {
                    if (shift == 8) {
                        data++;
                        shift = 0;
                    }
                    px = (*data >> shift) & 0xf;
                    if (px != 0) {
                        inkMode = gTextContexts[gScreen].colorMode;
                        if (inkMode == 0) {
                            last = px;
                        } else if (inkMode == 1) {
                            last = 0;
                        }
                        if ((x & 1) == 0) {
                            *dst = (*dst & 0xf0) | (last + color);
                        } else {
                            *dst = (*dst & 0xf) | ((last + color) << 4);
                        }
                    }
                    dst += 4;
                    shift += 4;
                }
            }
            x++;
            if (x == 8) {
                x = 0;
                Text_CopyTilesToVram(buf, rows, map, tiles, tile);
                tile += rows;
                map++;
                if (gTextContexts[gScreen].fill == -1) {
                    cell2 = map;
                    out2  = buf;
                    row2  = rows;
                    while (row2--) {
                        src   = (u32 *) (tiles + (*cell2 & 0x3ff) * gTextContexts[gScreen].tileSize);
                        words = gTextContexts[gScreen].tileSize >> 2;
                        while (words--) {
                            *(u32 *) out2 = *src++;
                            out2 += 4;
                        }
                        if (*cell2 & 0x400) {
                            Text_FlipTile(out2 - gTextContexts[gScreen].tileSize);
                        }
                        cell2 += 0x20;
                    }
                } else {
                    fill = gTextContexts[gScreen].fill;
                    out  = buf;
                    if (gTextContexts[gScreen].mode == 1) {
                        pattern = fill + (fill << 24) + (fill << 16) + (fill << 8);
                        words   = rows << 4;
                    } else {
                        pattern = fill & 0xf;
                        pattern += pattern << 4;
                        pattern += pattern << 8;
                        pattern += pattern << 16;
                        words = rows << 3;
                    }
                    while (words--) {
                        *(u32 *) out = pattern;
                        out += 4;
                    }
                }
            }
        }
        str++;
    }
    if (x > 0) {
        Text_CopyTilesToVram(buf, rows, map, tiles, tile);
        tile += rows;
    }
    gTextContexts[gScreen].dirty = 1;
    return tile;
}
