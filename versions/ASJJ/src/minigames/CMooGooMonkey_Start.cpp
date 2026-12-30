/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    s32 v;
} W;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(s32 a);
};

extern "C" {

void Music_Play(s32 a);
void Mem_Set(u8 *a, s32 b, s32 c);
void Screen_SetDisplayBits(s32 a);
void Bg_SetControl(s32 a, U16One b);
void Bg_ClearLayerWithTile(s32 a, s32 b);
void Bg_LoadFile(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, U16Pair g, U8Quad h, s32 i);
void Menu_SetWindowTiles(s32 a, s32 b, s32 c, s32 d);
void Oam_ResetPaletteSlots(void);
void Oam_LoadPaletteSlot(s32 a, s32 b);
u8 *Mem_New(s32 a, s32 b, s32 c);
void IActorStylus_Ctor(u8 *a, s32 b);
void IActorStylus_SetRegionCircle(u8 *a, W b);
u8 *CMooGooMonkey_CreateDeck(u8 *a);
u8 *CMooGooMonkey_CreateCardMover(u8 *a);
u8 *CMooGooMonkey_CreateMonkey(u8 *a, s32 b);
u8 *CMooGooMonkey_CreateMonkeyCard(u8 *a, s32 b);
u8 *CMooGooMonkey_CreateBetFruit(u8 *a, s32 b, s32 c);
void Palette_AddCycles(void *a);
void CMooGooMonkey_DrawPlayerCountMenu(u8 *a);
s32 Random_GetRange(s32 a, s32 b);
void CMooGooMonkey_SetupBoard(u8 *a);
u8 *CActorSprite_CtorAlloc(u8 *a, s32 b);
void CActorSprite_SetPaletteSlot(u8 *a, s32 b);
void CActorSprite_SetResource(u8 *a, void *b);
void CActorSprite_SetPriority(u8 *a, s32 b);
void CMooGooMonkey_UpdateLinkIcon(u8 *a, s32 b);
void State_SetInputLock(u8 *a, s32 b, s32 c);
void Actor_PlayAnim(u8 *a, s32 b, s32 c, s32 d, s32 e);

extern u8 data_ov010_02152a04;
extern u16 data_ov010_02152674;
extern u16 data_ov010_02152684;
extern u16 data_ov010_0215266c;
extern u16 data_ov010_02152634;
extern s32 data_ov010_0215286c[];
extern u32 gScreen;
extern u8 CActorStylusPushbutton_vtable;
extern u8 data_ov010_02152788;
extern u8 CExitButton_vtable;
extern u8 data_ov010_02152778;
extern CPopupManager *gGame;
extern u8 data_ov010_02152a00;
extern u8 data_ov010_021526dc;
extern GameWorld *gWorld;

/* Opens Moogoo Monkey: music 0x29, level forced to 4 (6 special cards), backgrounds 0x305 and 0x306, board, exit
 * button and computer opponents with random names. */
void CMooGooMonkey_Start(u8 *self) {
    volatile s32 w14;
    volatile s32 v18[2];
    volatile s32 v20[2];
    volatile s32 v28[2];
    volatile s32 v30[2];
    U16Pair p1;
    U8Quad q1;
    U16Pair p2;
    U8Quad q2;
    u32 k;
    u8 *c;
    s32 v;
    u32 k2;
    u8 *c2;
    s32 v2;
    u8 *pb;
    u16 *ph;
    u8 *obj;
    s32 z;
    s32 j;
    s32 i;
    u8 *monkeyRec;
    s32 ok;
    s32 x;
    s32 playerCount;
    s32 *q;
    u32 bb;
    u8 *gb0;
    u8 *gb1;
    u8 *gb2;

    Music_Play(0x29);
    data_ov010_02152a04 = 4;
    Mem_Set(self + 0x30, 0, 0x1bc);
    ((CMooGooMonkey *) self)->unk_1F0 = 0;
    ((CMooGooMonkey *) self)->unk_1F1 = 0;
    *(u16 *) (self + 0x100 + 0xf2)    = 0;
    ((CMooGooMonkey *) self)->unk_1F7 = 0;
    ((CMooGooMonkey *) self)->unk_207 = 0;
    ((CMooGooMonkey *) self)->unk_217 = 0;
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(3, *(U16One *) &data_ov010_02152674);
    Bg_SetControl(2, *(U16One *) &data_ov010_02152684);
    Bg_SetControl(1, *(U16One *) &data_ov010_0215266c);
    Bg_SetControl(0, *(U16One *) &data_ov010_02152634);
    Bg_ClearLayerWithTile(2, 0);
    Bg_ClearLayerWithTile(1, 0);
    Bg_ClearLayerWithTile(0, 0);
    pb    = (u8 *) &q1;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &p1;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(3, 0x305, 1, 0, 0, 0, p1, q1, 0);
    pb    = (u8 *) &q2;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &p2;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(2, 0x306, 0x191, 0, 0, 0, p2, q2, 0);
    Menu_SetWindowTiles(1, 0x15d6, 1, 4);
    Oam_ResetPaletteSlots();
    i = 0;
    do {
        Oam_LoadPaletteSlot(i, data_ov010_0215286c[i]);
        i += 1;
    } while (i < 0x10);
    gb0                                             = (u8 *) 0x5000200;
    *(u16 *) (gb0 + 0x100 + 0xfa + (gScreen << 10)) = *(u16 *) ((gScreen << 10) + 0x5000000 + 2);
    *(u16 *) (gb0 + 0x100 + 0xfc + (gScreen << 10)) = *(u16 *) ((gScreen << 10) + 0x5000000 + 4);
    *(u16 *) (gb0 + 0x100 + 0xfe + (gScreen << 10)) = *(u16 *) ((gScreen << 10) + 0x5000000 + 6);
    obj                                             = Mem_New(0xa0, 3, 4);
    if (obj != 0) {
        IActorStylus_Ctor(obj, 0);
        *(u8 **) obj          = &CActorStylusPushbutton_vtable;
        *(u8 **) (obj + 0x90) = &data_ov010_02152788;
        *(s32 *) (obj + 0x94) = 0xe;
        *(s32 *) (obj + 0x98) = 0;
        obj[0x9c]             = 1;
        obj[0x9d]             = 0;
        ((VA *) obj)->f9(obj[0x9d]);
        *(u8 **) obj = &CExitButton_vtable;
    }
    ((CMooGooMonkey *) self)->exitButton = obj;
    w14                                  = 0xa000;
    IActorStylus_SetRegionCircle(((CMooGooMonkey *) self)->exitButton, *(W *) &w14);
    v18[0]                                                 = 0xf1000;
    v28[0]                                                 = 0xf1000;
    *(s32 *) (((CMooGooMonkey *) self)->exitButton + 0x50) = 0xf1000;
    v18[1]                                                 = 0xb1000;
    v28[1]                                                 = 0xb1000;
    *(s32 *) (((CMooGooMonkey *) self)->exitButton + 0x54) = 0xb1000;
    *(u8 **) (self + 0x1b0)                                = CMooGooMonkey_CreateDeck(self);
    *(u8 **) (self + 0x1b4)                                = CMooGooMonkey_CreateCardMover(self);
    i                                                      = 0;
    monkeyRec                                              = self;
    z                                                      = i;
    do {
        *(u8 **) (monkeyRec + 0x30) = CMooGooMonkey_CreateMonkey(self, i);
        *(u8 **) (monkeyRec + 0x34) = CMooGooMonkey_CreateMonkeyCard(self, i);
        j                           = z;
        do {
            ((u8 **) (monkeyRec + 0x38))[j] = CMooGooMonkey_CreateBetFruit(self, i, j);
            j += 1;
        } while (j < 4);
        i += 1;
        monkeyRec += 0x2c;
    } while (i < 6);
    Palette_AddCycles(&data_ov010_02152778);
    q = (s32 *) gGame->menuTop;
    if (q != 0) {
        x = q[1];
    } else {
        x = 0x32;
    }
    if (x == 2) {
        ((CMooGooMonkey *) self)->gameFlags |= 1;
        ((CMooGooMonkey *) self)->state = 0;
        CMooGooMonkey_DrawPlayerCountMenu(self);
    } else {
        ((CMooGooMonkey *) self)->state = 1;
        playerCount                     = *(s8 *) (self + 0x200 + 0x27);
        if (playerCount == 1) {
            ((CMooGooMonkey *) self)->player1Flags = 1;
            ok                                     = 0;
            ((CMooGooMonkey *) self)->player1Name  = ok;
            do {
                ((CMooGooMonkey *) self)->player1Name = 0;
                ((CMooGooMonkey *) self)->player1Name = Random_GetRange(0, 0x38) + 0x143;
                if (((CMooGooMonkey *) self)->player1Name != 0x17b) {
                    if ((((CMooGooMonkey *) self)->player0Flags & 1) == 0 ||
                        ((CMooGooMonkey *) self)->player0Name != ((CMooGooMonkey *) self)->player1Name) {
                        ok = 1;
                    }
                }
            } while (ok == 0);
            ((CMooGooMonkey *) self)->player2Flags = 1;
            z = ok                                = 0;
            ((CMooGooMonkey *) self)->player2Name = ok;
            do {
                ((CMooGooMonkey *) self)->player2Name = 0;
                ((CMooGooMonkey *) self)->player2Name = Random_GetRange(0, 0x38) + 0x143;
                v                                     = ((CMooGooMonkey *) self)->player2Name;
                if (v != 0x17b) {
                    for (k = z, c = self; k < 2; k++) {
                        if ((c[0x15b] & 1) == 0 || *(s32 *) (c + 0x150) != v) {
                            ok = 1;
                        }
                        c += 0x28;
                    }
                }
            } while (ok == 0);
        } else if (playerCount == 2) {
            ((CMooGooMonkey *) self)->player2Flags = 1;
            z = ok                                = 0;
            ((CMooGooMonkey *) self)->player2Name = ok;
            do {
                ((CMooGooMonkey *) self)->player2Name = 0;
                ((CMooGooMonkey *) self)->player2Name = Random_GetRange(0, 0x38) + 0x143;
                v2                                    = ((CMooGooMonkey *) self)->player2Name;
                if (v2 != 0x17b) {
                    for (k2 = z, c2 = self; k2 < 2; k2++) {
                        if ((c2[0x15b] & 1) == 0 || *(s32 *) (c2 + 0x150) != v2) {
                            ok = 1;
                        }
                        c2 += 0x28;
                    }
                }
            } while (ok == 0);
            ((CMooGooMonkey *) self)->player1Name = 0x6df;
        } else {
            ((CMooGooMonkey *) self)->player1Name = 0x6df;
            ((CMooGooMonkey *) self)->player2Name = 0x6e0;
        }
        ((CMooGooMonkey *) self)->player0Name = 0x6de;
        CMooGooMonkey_SetupBoard(self);
        ((CMooGooMonkey *) self)->state = 4;
    }
    if (data_ov010_02152a00 != 0) {
        ((CMooGooMonkey *) self)->playerChoice = *(s8 *) (self + 0x200 + 0x27);
        if (((CMooGooMonkey *) self)->playerChoice != 0) {
            ((CMooGooMonkey *) self)->playerChoice = ((CMooGooMonkey *) self)->playerChoice - 1;
        }
    } else {
        ((CMooGooMonkey *) self)->playerChoice = 0;
    }
    if (data_ov010_02152a00 != 0) {
        ((CMooGooMonkey *) self)->linkLevel = 0;
        obj                                 = Mem_New(0x74, 0, 4);
        if (obj != 0) {
            obj = CActorSprite_CtorAlloc(obj, 0);
        }
        ((CMooGooMonkey *) self)->linkIcon = obj;
        CActorSprite_SetPaletteSlot(((CMooGooMonkey *) self)->linkIcon, 0xf);
        CActorSprite_SetResource(((CMooGooMonkey *) self)->linkIcon, &data_ov010_021526dc);
        obj = ((CMooGooMonkey *) self)->linkIcon;
        *(u32 *) (obj + 4) |= 0x10;
        CActorSprite_SetPriority(((CMooGooMonkey *) self)->linkIcon, 0);
        v20[0]                                               = 0;
        v30[0]                                               = 0;
        *(s32 *) (((CMooGooMonkey *) self)->linkIcon + 0x50) = 0;
        v20[1]                                               = 0xb1000;
        v30[1]                                               = 0xb1000;
        *(s32 *) (((CMooGooMonkey *) self)->linkIcon + 0x54) = 0xb1000;
        CMooGooMonkey_UpdateLinkIcon(self, 1);
    } else {
        State_SetInputLock((u8 *) gWorld->player, 1, 0);
        Actor_PlayAnim((u8 *) gWorld->player, 0, 1, 1, 0);
        ((CMooGooMonkey *) self)->linkIcon = 0;
    }
}
}
