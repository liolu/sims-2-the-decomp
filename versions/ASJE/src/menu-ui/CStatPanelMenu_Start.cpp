/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
#include "nds_regs.h"

typedef struct {
    u16 v;
} H;
typedef struct {
    u16 a, b;
} HH;
typedef struct {
    u8 a, b, c, d;
} B4;
typedef struct {
    u16 pri : 2;
    u16 chr : 4;
    u16 mos : 1;
    u16 col : 1;
    u16 scr : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

struct Item {
    virtual s32 f0(s32);
};
struct ItemB : Item {
    s32 id;
    void *owner;
};
typedef void *ItemFn;

typedef struct {
    u8 pad[0x24];
    Item *items[5];
    s32 idx;
    s32 state;
    s32 cur;
    s32 total;
} Obj;

extern "C" {
extern H data_ov014_0214b160;
extern H data_ov014_0214b164;
extern BgCnt data_ov014_0214b168;
extern ItemFn data_ov014_0214b4dc[];
extern ItemFn CScreenMain_vtable[];
extern ItemFn CScreenAspirations_vtable[];
extern ItemFn CScreenHotel_vtable[];
extern ItemFn CScreenSkills_vtable[];
extern ItemFn CScreenStats_vtable[];
extern u8 *gGame;

void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, H);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, HH, B4, s32);
ItemB *Mem_New(s32, s32, s32);
void Text_SetLayer(BgCnt);
void Bg_ClearLayerByControl(BgCnt *);
void Text_SetFont(s32, s32, s32);
u8 *Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
void CPopupManager_LoadGraphics(u8 *);

/* Opens the statistics panel: creates its 5 pages (+0x24: home, aspirations, hotel, skills, statistics) and writes
 * the text of each one in advance. */
void CStatPanelMenu_Start(Obj *self) {
    struct {
        BgCnt bg;
        HH hh1;
        B4 bb1;
        HH hh2;
        B4 bb2;
    } fr;
    u8 *pb;
    u16 *ph;
    ItemB *screen;
    s32 textTile;
    s32 i;
    u8 *popup;

    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(2, data_ov014_0214b160);
    pb    = (u8 *) &fr.bb1;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &fr.hh1;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(2, 0x1808, 0, 0, 0, 0x100, fr.hh1, fr.bb1, 0);
    Bg_SetControl(3, data_ov014_0214b164);
    pb    = (u8 *) &fr.bb2;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &fr.hh2;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(3, 0x1807, 0x2bd, 0, 0, 0x100, fr.hh2, fr.bb2, 0);
    textTile = 1;
    fr.bg    = data_ov014_0214b168;
    screen   = Mem_New(0x20, 0, 4);
    if (screen != NULL) {
        *(ItemFn **) screen = data_ov014_0214b4dc;
        screen->id          = 5;
        screen->owner       = self;
        *(ItemFn **) screen = CScreenMain_vtable;
    }
    self->items[0] = screen;
    screen         = Mem_New(0x1c, 0, 4);
    if (screen != NULL) {
        *(ItemFn **) screen = data_ov014_0214b4dc;
        screen->id          = 0;
        screen->owner       = self;
        *(ItemFn **) screen = CScreenAspirations_vtable;
    }
    self->items[1] = screen;
    screen         = Mem_New(0x24, 0, 4);
    if (screen != NULL) {
        *(ItemFn **) screen = data_ov014_0214b4dc;
        screen->id          = 0;
        screen->owner       = self;
        *(ItemFn **) screen = CScreenHotel_vtable;
    }
    self->items[2] = screen;
    screen         = Mem_New(0x38, 0, 4);
    if (screen != NULL) {
        *(ItemFn **) screen = data_ov014_0214b4dc;
        screen->id          = 0;
        screen->owner       = self;
        *(ItemFn **) screen = CScreenSkills_vtable;
    }
    self->items[3] = screen;
    screen         = Mem_New(0x20, 0, 4);
    if (screen != NULL) {
        *(ItemFn **) screen = data_ov014_0214b4dc;
        screen->id          = 0;
        screen->owner       = self;
        *(ItemFn **) screen = CScreenStats_vtable;
    }
    self->items[4] = screen;
    for (i = 0; i < 5; i++) {
        Text_SetLayer(fr.bg);
        Bg_ClearLayerByControl(&fr.bg);
        Text_SetFont(3, 0, 0);
        if (i != 0) {
            textTile = Text_DrawLine(textTile, 0x80, 10, Text_GetString(i + 0x7c5), 1);
        }
        textTile = self->items[i]->f0(textTile);
        fr.bg.scr++;
    }
    popup                                 = gGame;
    ((CPopupManager *) popup)->unk_D90    = 0;
    ((CPopupManager *) popup)->unk_D94    = 5;
    ((CPopupManager *) popup)->unk_D98    = fr.bg.scr;
    ((CPopupManager *) popup)->unk_DA0    = 0xf;
    ((CPopupManager *) popup)->unk_D9C    = 0;
    ((CPopupManager *) popup)->unk_DA4    = 1;
    ((CPopupManager *) popup)->unk_DA5    = 0;
    ((CPopupManager *) popup)->popupState = 0;
    CPopupManager_LoadGraphics(popup);
    *(u16 *) REG_BLDCNT_SUB   = 0xc52;
    *(u16 *) REG_BLDALPHA_SUB = 0x10;
    self->idx                 = 0;
    self->state               = 2;
    self->cur                 = 0;
    self->total               = 0x10;
}
}
