/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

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
    s32 v;
} W;
typedef struct {
    s32 a, b;
} V;

extern u16 data_ov002_0214bc48;
extern u16 data_ov002_0214bc40;
extern u16 data_ov002_0214bc44;
extern u16 data_ov002_0214bbf4[];
extern u16 data_ov002_0214bbf0;
extern u8 data_ov002_0214bc08[];
extern u8 data_ov002_0214bc0a[];
extern u8 data_ov002_0214bbf8[];
extern u8 data_ov002_0214bc4c[];
extern u8 data_ov002_0214bc54[];
extern u8 data_ov002_0214bc5c[];
extern u8 data_ov002_0214bc64[];
extern u8 data_ov002_0214bc6c[];
extern u8 data_ov002_0214bc74[];
extern u8 data_ov002_0214bc7c[];
extern u8 data_ov002_0214bc84[];
extern u8 data_ov002_0214bc8c[];
extern GameWorld *gWorld;
extern GameState *gState;

void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void CBuyMenu_FillGeneralStore(u8 *);
void CBuyMenu_FillFoodShop(u8 *);
void Bg_SetControl(s32, H);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void Bg_LoadFileWithControl(H, s32, s32, s32, s32, s32, s32, HH, B4, s32);
void Bg_ClearLayerWithTile(s32, s32);
void Bg_HideLayer(s32);
void Bg_ShowLayer(s32);
void Bg_ClearLayer(s32);
void Text_SetLayer(H);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void Oam_ResetPaletteSlots(void);
void CActorSprite_Create(u8 *, s32, void *, W, s32, s32);
void State_SetInputLock(u8 *, s32, s32);
void *ObjectDef_GetEntry(s32);

typedef struct {
    W a;
    volatile s32 b;
} VW;

static inline void Mk(u8 *o, s32 id, void *res, s32 x, s32 y) {
    VW v;
    v.b   = y;
    v.a.v = x;
    CActorSprite_Create(o, id, res, v.a, y, 0);
}

static inline void Mk1(u8 *o, s32 id, void *res, s32 x, s32 y) {
    VW v;
    v.b   = y;
    v.a.v = x;
    CActorSprite_Create(o, id, res, v.a, y, 1);
}

/* Opens the shop: vendor 0x33 (Johnny Smith) gives the general store, others a food stand; loads backgrounds,
 * buttons and pocket items. */
void CBuyMenu_Start(CBuyMenu *self) {
    u16 a20;
    u16 a22;
    u16 a24;
    u16 a26;
    u16 a28;
    V bagPos;
    struct {
        HH h7c;
        B4 b80;
        HH h84;
        B4 b88;
        HH h8c;
        B4 b90;
        HH h94;
        B4 b98;
        HH h9c;
        B4 ba0;
        HH ha4;
        B4 ba8;
        HH hac;
        B4 bb0;
    } fr;
    u8 *zeroPtr;
    s32 bgFile;
    s32 tableOffset;
    s32 bagX;
    s32 bagY;
    u8 i;

    a20 = data_ov002_0214bc48;
    a22 = data_ov002_0214bc40;
    a24 = data_ov002_0214bc44;
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    if (self->vendorId == 0x33) {
        CBuyMenu_FillGeneralStore(((u8 *) self));
    } else {
        CBuyMenu_FillFoodShop(((u8 *) self));
    }
    Bg_SetControl(3, *(H *) &a22);
    if (self->shopKind == 0) {
        zeroPtr                = (u8 *) &fr.b80;
        zeroPtr[0]             = 0;
        zeroPtr[1]             = 0;
        zeroPtr[2]             = 0;
        zeroPtr[3]             = 0;
        zeroPtr                = (u8 *) &fr.h7c;
        *(u16 *) zeroPtr       = 0;
        *(u16 *) (zeroPtr + 2) = 0;
        Bg_LoadFile(3, 0x1dec, 1, 0, 0, 0x100, fr.h7c, fr.b80, 0);
    } else {
        zeroPtr                = (u8 *) &fr.b88;
        zeroPtr[0]             = 0;
        zeroPtr[1]             = 0;
        zeroPtr[2]             = 0;
        zeroPtr[3]             = 0;
        zeroPtr                = (u8 *) &fr.h84;
        *(u16 *) zeroPtr       = 0;
        *(u16 *) (zeroPtr + 2) = 0;
        Bg_LoadFile(3, 0xd52, 1, 0, 0, 0x100, fr.h84, fr.b88, 1);
    }
    Bg_SetControl(2, *(H *) &a20);
    if (self->shopKind == 0) {
        zeroPtr                = (u8 *) &fr.b90;
        zeroPtr[0]             = 0;
        zeroPtr[1]             = 0;
        zeroPtr[2]             = 0;
        zeroPtr[3]             = 0;
        zeroPtr                = (u8 *) &fr.h8c;
        *(u16 *) zeroPtr       = 0;
        *(u16 *) (zeroPtr + 2) = 0;
        Bg_LoadFile(2, 0x1deb, 1, 0, 0, 0x100, fr.h8c, fr.b90, 0);
    } else {
        zeroPtr                = (u8 *) &fr.b98;
        zeroPtr[0]             = 0;
        zeroPtr[1]             = 0;
        zeroPtr[2]             = 0;
        zeroPtr[3]             = 0;
        zeroPtr                = (u8 *) &fr.h94;
        *(u16 *) zeroPtr       = 0;
        *(u16 *) (zeroPtr + 2) = 0;
        Bg_LoadFile(2, 0xd51, 1, 0, 0, 0x100, fr.h94, fr.b98, 1);
    }
    if (self->shopKind == 0) {
        a26 = data_ov002_0214bbf4[1];
        Bg_SetControl(1, *(H *) &a26);
        Bg_ClearLayerWithTile(1, 0);
        zeroPtr                = (u8 *) &fr.ba0;
        zeroPtr[0]             = 0;
        zeroPtr[1]             = 0;
        zeroPtr[2]             = 0;
        zeroPtr[3]             = 0;
        zeroPtr                = (u8 *) &fr.h9c;
        *(u16 *) zeroPtr       = 0;
        *(u16 *) (zeroPtr + 2) = 0;
        Bg_LoadFileWithControl(*(H *) &a26, 0x1dea, 1, 0, 0, 0, 0x100, fr.h9c, fr.ba0, 0);
        a28 = data_ov002_0214bbf4[0];
        Bg_SetControl(1, *(H *) &a28);
        Bg_ClearLayerWithTile(1, 0);
        zeroPtr                = (u8 *) &fr.ba8;
        zeroPtr[0]             = 0;
        zeroPtr[1]             = 0;
        zeroPtr[2]             = 0;
        zeroPtr[3]             = 0;
        zeroPtr                = (u8 *) &fr.ha4;
        *(u16 *) zeroPtr       = 0;
        *(u16 *) (zeroPtr + 2) = 0;
        Bg_LoadFileWithControl(*(H *) &a28, 0x1de9, 1, 0, 0, 0, 0x100, fr.ha4, fr.ba8, 0);
        Bg_HideLayer(1);
        Bg_ShowLayer(1);
    } else {
        bgFile = 0xd59;
        switch (self->vendorId) {
            case 0x30:
                bgFile = 0xd5b;
                break;
            case 0x29:
                bgFile = 0xd5a;
                break;
            case 0x2f:
                break;
            case 0x2e:
                bgFile = 0xd5c;
                break;
        }
        Bg_SetControl(1, *(H *) &data_ov002_0214bbf0);
        zeroPtr                = (u8 *) &fr.bb0;
        zeroPtr[0]             = 0;
        zeroPtr[1]             = 0;
        zeroPtr[2]             = 0;
        zeroPtr[3]             = 0;
        zeroPtr                = (u8 *) &fr.hac;
        *(u16 *) zeroPtr       = 0;
        *(u16 *) (zeroPtr + 2) = 0;
        Bg_LoadFile(1, bgFile, 1, 0, 0, 0x100, fr.hac, fr.bb0, 6);
        Bg_ClearLayer(1);
    }
    Text_SetLayer(*(H *) &a24);
    Bg_SetControl(0, *(H *) &a24);
    Bg_ClearLayerWithTile(0, 0);
    Text_LoadInkPalettes(0x20, 0x21, 0x2e, 0x2e, 0);
    Oam_ResetPaletteSlots();
    self->firstVisible = 0;
    tableOffset        = self->shopKind * 0x18;
    Mk1((u8 *) &self->cursorSprite, 7, data_ov002_0214bc5c, *(s16 *) (data_ov002_0214bc08 + tableOffset) << 12,
        *(s16 *) (data_ov002_0214bc0a + tableOffset) << 12);
    *(u32 *) (self->cursorSprite + 4) &= ~1;
    if (self->shopKind == 0) {
        Mk((u8 *) &self->prevPressedSprite, 7, data_ov002_0214bc64, 0x2d000, 0xa8000);
        Mk((u8 *) self + 0x21c, 8, data_ov002_0214bc54, 0x2d000, 0xa8000);
        Mk((u8 *) &self->nextPressedSprite, 7, data_ov002_0214bc7c, 0x4d000, 0xa8000);
        Mk((u8 *) self + 0x224, 8, data_ov002_0214bc84, 0x4d000, 0xa8000);
    }
    tableOffset = self->shopKind * 4;
    Mk((u8 *) &self->buyPressedSprite, 7, data_ov002_0214bc8c, (*(s16 *) (data_ov002_0214bbf8 + tableOffset) + 0x10) << 12,
       (*(s16 *) (data_ov002_0214bbf8 + 2 + tableOffset) + 0x10) << 12);
    tableOffset = self->shopKind * 4;
    Mk((u8 *) self + 0x22c, 8, data_ov002_0214bc74, (*(s16 *) (data_ov002_0214bbf8 + tableOffset) + 0x10) << 12,
       (*(s16 *) (data_ov002_0214bbf8 + 2 + tableOffset) + 0x10) << 12);
    Mk((u8 *) &self->exitPressedSprite, 7, data_ov002_0214bc6c, 0xeb000, 0x13000);
    Mk((u8 *) self + 0x234, 8, data_ov002_0214bc4c, 0xeb000, 0x13000);
    if (self->shopKind == 0) {
        *(u32 *) (self->prevPressedSprite + 4) &= ~1;
        *(u32 *) (self->nextPressedSprite + 4) &= ~1;
    }
    *(u32 *) (self->buyPressedSprite + 4) &= ~1;
    *(u32 *) (self->exitPressedSprite + 4) &= ~1;
    self->prevTimer     = 0;
    self->nextTimer     = 0;
    self->buyTimer      = 0;
    self->selectedSlot  = 0;
    self->selectionMode = 1;
    self->needsRedraw   = 1;
    self->canTrade      = 0;
    State_SetInputLock(*(u8 **) (((u8 *) gWorld) + 0xf8), 1, 0);
    bagX = 0xc1;
    bagY = 0x58;
    for (i = 0; i < 6; i++) {
        bagPos.b = bagY << 12;
        bagPos.a = bagX << 12;
        if (i < gState->pocketCount) {
            CActorSprite_Create((u8 *) self + 0x23c + i * 4, i + 9,
                                ObjectDef_GetEntry(*(u16 *) ((u8 *) gState + i * 2 + 0x28) + 0x3b), *(W *) &bagPos, bagPos.b,
                                0);
        } else {
            CActorSprite_Create((u8 *) self + 0x23c + i * 4, i + 9, ObjectDef_GetEntry(0x3b), *(W *) &bagPos, bagPos.b, 0);
            *(u32 *) (((u8 **) ((u8 *) self + 0x23c))[i] + 4) &= ~1;
        }
        bagX += 0x27;
        if (bagX >= 0x100) {
            bagX = 0xc1;
            bagY += 0x28;
        }
    }
}
