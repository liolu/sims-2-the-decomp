/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct Clr {
    u16 v;
} Clr;

typedef struct Pt {
    u16 x, y;
} Pt;

typedef struct C4 {
    u8 r, g, b, a;
} C4;

typedef struct Tbl {
    u16 c[12];
} Tbl;

extern CPopupManager *gGame;
extern Tbl gConceptArt;
extern Clr data_02131b14;
extern s32 gScreen;

void VBlankIntrWait(void);
void Bg_HideLayer(s32 a);
void Bg_SetControl(s32 a, Clr c);
void Bg_LoadFile(s32 a, u16 b, s32 c, s32 d, s32 e, s32 f, Pt g, C4 h, s32 i);
void Sound_Play(s32 a);

static inline void Toggle(void) {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

static inline void SetClr(Clr c) {
    Bg_HideLayer(1);
    Bg_SetControl(0, c);
}

/* Touch on a concept art thumbnail: if unlocked (+0x8D), loads on the other screen image +0xA of table gConceptArt
 * (sound 0x166); else refusal sound 0xCC. */
void CArtButton_OnTouchStart(u8 *self) {
    Tbl images;
    Pt origin;
    C4 color;

    if (*(s32 *) gGame->requestTop != 0x32) {
        return;
    }
    if (self[0x8d] == 0) {
        Sound_Play(0xcc);
        return;
    }
    images = gConceptArt;
    Toggle();
    VBlankIntrWait();
    if (((u8 *) gGame->menuBottom)[0x24] != 0) {
        SetClr(data_02131b14);
        ((u8 *) gGame->menuBottom)[0x24] = 0;
    }
    {
        u8 *pc  = (u8 *) &color;
        u16 *pp = (u16 *) &origin;
        pc[0]   = 0;
        pc[1]   = 0;
        pc[2]   = 0;
        pc[3]   = 0;
        pp[0]   = 0;
        pp[1]   = 0;
    }
    Bg_LoadFile(0, images.c[((CArtButton *) self)->id], 1, 0, 0, 0x100, origin, color, 0);
    Toggle();
    Sound_Play(0x166);
}
