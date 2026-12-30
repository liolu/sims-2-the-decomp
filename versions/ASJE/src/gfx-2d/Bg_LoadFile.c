/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

extern s32 Bg_IsAffineLayer(s32, void *);
extern s32 Bg_IsExtendedLayer(s32, void *);
extern s32 Bg_IsExtPaletteEnabled(s32);
extern s32 Screen_GetVideoMode();
extern u16 Bg_GetControl(void *);
extern s32 Bg_Is256Colors(void *);
extern U16Pair Bg_LoadFileWithControl(U16One, void *, void *, void *, s32, s32, s32, U16Pair, U8Quad, s32);

/* Loads background file fileId of rom.bin into layer layer starting at tile tile and palette palette; returns
 * width and height. */
U16Pair Bg_LoadFile(void *layer, void *fileId, void *tile, s32 palette, s32 firstColor, s32 colorCount, U16Pair destPos,
                    U8Quad rect, s32 loadFlags) {
    s32 flags;
    s32 t;
    U16One one;
    U16Pair p;
    U16Pair q;
    volatile U16Pair r;

    flags = loadFlags;
    if (Bg_IsExtendedLayer(Screen_GetVideoMode(), layer) != 0) {
        flags |= 0x80;
    } else if (Bg_IsAffineLayer(Screen_GetVideoMode(), layer) != 0) {
        flags |= 0x10;
    }
    if (Bg_Is256Colors(layer) != 0) {
        flags |= 0x20;
        t = flags & 0x10;
        if (t == 0 && Bg_IsExtPaletteEnabled(t) != 0) {
            flags |= 0x40;
        }
    }
    one.v = Bg_GetControl(layer);
    r     = Bg_LoadFileWithControl(one, fileId, tile, layer, palette, firstColor, colorCount, destPos, rect, flags);
    p     = r;
    q     = p;
    return q;
}
