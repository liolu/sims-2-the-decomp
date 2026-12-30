/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 a;
} U16One;

typedef struct {
    u16 a;
    u16 b;
} U16Pair;

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} U8Four;

extern u16 data_ov003_021507ec;
extern u16 data_ov003_021507e4;
extern u16 data_ov003_021507e8;
extern u16 data_ov003_021507e0;
void Bg_SetControl(s32, U16One);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Four, s32);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void Bg_HideLayer(s32);
void Text_SetLayer(U16One);
void Bg_ClearLayerWithTile(s32, s32);

/* Loads the backgrounds of the current page +0x74 (for example 0x428 and 0x427 for the name), the common
 * background 0x41A the first time, and prepares the text layer. */
void CCreateASim_LoadPageBackgrounds(CCreateASim *self) {
    u16 control3;
    u16 control2;
    u16 control1;
    u16 control0;
    U16Pair p1c;
    U8Four f20;
    U16Pair p24;
    U8Four f28;
    U16Pair p2c;
    U8Four f30;
    u8 *pb;
    u16 *ph;
    s32 pageFile;
    s32 frameFile;
    s32 st;
    s32 loadMode;

    control3  = data_ov003_021507ec;
    control2  = data_ov003_021507e4;
    control1  = data_ov003_021507e8;
    control0  = data_ov003_021507e0;
    pageFile  = 0x428;
    frameFile = 0x427;
    st        = self->page;
    switch (st) {
        case 1:
            pageFile  = 0x439;
            frameFile = 0x438;
            break;
        case 2:
            pageFile  = 0x444;
            frameFile = 0x443;
            break;
        case 3:
            pageFile  = 0x446;
            frameFile = 0x445;
            break;
        case 4:
            pageFile  = 0x46F;
            frameFile = 0x46E;
            break;
        case 5:
            pageFile  = 0x791;
            frameFile = 0x790;
            break;
        case 6:
            pageFile  = 0x79A;
            frameFile = 0x799;
            break;
        case 7:
            pageFile  = 0xFFFF;
            frameFile = 0x486;
            break;
        default:
            break;
    }
    if (self->commonBgLoaded == 0) {
        Bg_SetControl(3, *(U16One *) &control3);
        pb    = (u8 *) &f20;
        pb[0] = 0;
        pb[1] = 0;
        pb[2] = 0;
        pb[3] = 0;
        ph    = (u16 *) &p1c;
        ph[0] = 0;
        ph[1] = 0;
        Bg_LoadFile(3, 0x41A, 1, 0, 0, 0x100, p1c, f20, 0);
        self->commonBgLoaded = 1;
        Text_LoadInkPalettes(0x20, 0x2E, 0x2E, 0x2E, 0);
    }
    if (pageFile != 0xFFFF) {
        Bg_SetControl(2, *(U16One *) &control2);
        pb    = (u8 *) &f28;
        pb[0] = 0;
        pb[1] = 0;
        pb[2] = 0;
        pb[3] = 0;
        ph    = (u16 *) &p24;
        ph[0] = 0;
        ph[1] = 0;
        Bg_LoadFile(2, pageFile, 1, 0, 0, 0x100, p24, f28, 1);
    }
    loadMode = 1;
    if (self->page == 5) {
        loadMode = 0;
    } else if (self->page == 6) {
        Bg_HideLayer(3);
    }
    Bg_SetControl(1, *(U16One *) &control1);
    pb    = (u8 *) &f30;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &p2c;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(1, frameFile, 1, 0, 0, 0x100, p2c, f30, loadMode);
    Text_SetLayer(*(U16One *) &control0);
    Bg_SetControl(0, *(U16One *) &control0);
    Bg_ClearLayerWithTile(0, 0);
}
