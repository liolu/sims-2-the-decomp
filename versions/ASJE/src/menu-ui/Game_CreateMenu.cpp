/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef unsigned long size_t;

extern "C" {

typedef struct Obj {
    void *vt;
    s32 id;
    s32 a;
    s32 b;
    s32 c;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
} Obj;

extern const u32 gMenuOverlays[50];
extern u32 data_027e0004;
extern s32 data_021396ac;
extern u8 CMenu_vtable;
extern u8 CInvalidMenu_vtable;
extern u8 CMap_vtable;
extern u8 CLegalMenu_vtable;
extern u8 CArtGallery_vtable;
extern u8 data_02134c50;
extern u8 data_ov005_0214aa78;
extern u8 CUnderConstructionMenu_vtable;
extern u8 GPMenu_CCore_vtable;
extern u8 data_02131f1c;
extern u8 CInteractObjectMenu_vtable;
extern u8 CSocialScreen_vtable;
extern u8 data_ov008_0214ae84;
extern u8 CCreateASim_Main_vtable;
extern u8 CWatergunMGMenu_vtable;
extern u8 CVacuumMGMenu_vtable;
extern u8 data_02131858;
extern u8 data_ov001_0214afe8;
extern u8 data_ov001_0214b010;
extern u8 data_ov001_0214b01c;
extern u8 data_ov001_0214b044;
extern u8 data_ov001_0214b084;
extern u8 data_ov001_0214b0ac;
extern u8 data_ov001_0214b050;
extern u8 data_ov001_0214b078;
extern u8 CPlacementMenu_vtable;
extern u8 CBuyMenu_vtable;
extern u8 CVideoScreenMenu_vtable;
extern u8 CStatPanelMenu_vtable;
extern u8 CCheckInMenu_vtable;
extern u8 CCrimeMGMenu_vtable;
extern u8 CBGDisplayMenu_vtable;
extern u8 CRoomInfoMenu_vtable;
extern u8 COptionsMenu_vtable;
extern u8 CSpamMenu_vtable;
extern u8 CCreditsMenu_vtable;

s32 FS_UnloadOverlay(u32, u32);
s32 FS_LoadOverlay(u32, u32);
void MIi_LockCard(void);
s32 CARDi_ReadRomID(void);
void MIi_UnlockCard(void);
void Card_ShowRemovedScreen(void);
u8 *Mem_New(s32 size, s32 a, s32 b);
u8 *CWirelessLobby_Ctor(u8 *, s32, s32, s32);
void CHudDisplay_Ctor(u8 *);
u8 *MD_Controller_Ctor(u8 *);
u8 *CCellphoneMenu_Ctor(u8 *, s32, s32, s32);
void CMenu_Ctor(u8 *, s32, s32, s32, s32);
void *IVBlankProcess_Ctor(u8 *, s32, s32);
void CArtGallery_CanvasCtor(u8 *, s32);
u8 *CPirateCards_Ctor(u8 *, s32, s32, s32);
u8 *CGiveGiftMenu_Ctor(u8 *, s32);
u8 *CTextConversationMenu_Ctor(u8 *, s32, s32, s32);
void *SpriteGroup_Ctor(u8 *, s32);
u8 *CMusicGame_Ctor(u8 *, s32, s32, s32);
u8 *CMusicSaveMenu_Ctor(u8 *, s32, s32, s32);
u8 *CCreateASim_Ctor(u8 *, s32, s32, s32);
void Vec2_ZeroCtor(u8 *);
void Fx_EmptyCtor(u8 *);
void Vec3_Clear(u8 *);
void Vec3_CtorZero(u8 *);
u8 *CBuildMenu_Ctor(u8 *, s32, s32, s32);
u8 *CNoteMenu_Ctor(u8 *, s32, s32, s32);
u8 *CHotelMusicMenu_Ctor(u8 *, s32, s32, s32);
u8 *CAlienAutopsy_Ctor(u8 *);
u8 *CMooGooMonkey_Ctor(u8 *, s32, s32, s32);
u8 *CMooGooIntro_Ctor(u8 *, s32, s32, s32);
u8 *CCommunicationErrorMenu_Ctor(u8 *, s32, s32, s32);
u8 *CTradingGame_Ctor(u8 *, s32, s32, s32);
}

static inline void Init(u8 *p, s32 id, s32 a, s32 b, s32 c) {
    Obj *o = (Obj *) p;
    o->vt  = &CMenu_vtable;
    o->id  = id;
    o->a   = a;
    o->b   = b;
    o->c   = c;
    o->f14 = 0;
    o->f18 = 0;
    o->f1c = 0;
    o->f20 = 0;
}

inline void *operator new(size_t size, s32 a, s32 b) {
    return Mem_New(size, a, b);
}

struct E36 {
    u8 d[0x1c];
    E36() {}
};

struct M36 {
    Obj base;
    M36() {
        Init((u8 *) this, 36, 0, 0, 0);
        base.vt = &CVacuumMGMenu_vtable;
    }
};

struct S36 : M36 {
    u8 pad[4];
    E36 arr[10];
    u8 rest[0x54];
    S36() {}
};

/* Loads the overlay of menu menuId (1 to 49), then allocates and builds the object of its class. */
extern "C" u8 *Game_CreateMenu(CPopupManager *self, s32 menuId, s32 param1, s32 param2, s32 param3) {
    u32 overlayId;
    s32 cardId;
    u8 *p;

    overlayId = gMenuOverlays[menuId];
    p         = 0;
    if (self->menuOverlay != overlayId && self->menuOverlay != -1) {
        FS_UnloadOverlay(0, self->menuOverlay);
    }
    self->menuOverlay = overlayId;
    if (self->menuOverlay != -1) {
        FS_LoadOverlay(0, self->menuOverlay);
        if (data_027e0004 & 0x40000000) {
            MIi_LockCard();
            cardId = CARDi_ReadRomID();
            MIi_UnlockCard();
            if (cardId != data_021396ac) {
                Card_ShowRemovedScreen();
                for (;;) {
                }
            }
        }
    }
    switch (menuId) {
        case 0:
            p = Mem_New(0x24, 3, 4);
            if (p != 0) {
                Init(p, 0, 0, 0, 0);
                *(void **) p = &CInvalidMenu_vtable;
            }
            break;
        case 30:
            p = Mem_New(0x8c, 3, 4);
            if (p != 0) {
                p = CWirelessLobby_Ctor(p, param1, param2, param3);
            }
            break;
        case 2:
            p = Mem_New(0x54, 3, 4);
            if (p != 0) {
                Init(p, 2, param1, param2, param3);
                *(void **) p = &CMap_vtable;
                CHudDisplay_Ctor(p + 0x24);
            }
            break;
        case 3:
            p = Mem_New(0x24, 3, 4);
            if (p != 0) {
                Init(p, 3, param1, param2, param3);
                *(void **) p = &CLegalMenu_vtable;
            }
            break;
        case 4:
            p = Mem_New(0xe4, 3, 4);
            if (p != 0) {
                p = MD_Controller_Ctor(p);
            }
            break;
        case 8:
            p = Mem_New(0x874, 3, 4);
            if (p != 0) {
                p = CCellphoneMenu_Ctor(p, param1, param2, param3);
            }
            break;
        case 11:
            p = Mem_New(0xce8, 3, 4);
            if (p != 0) {
                CMenu_Ctor(p, 11, param1, param2, param3);
                IVBlankProcess_Ctor(p + 0x24, 1, 0);
                *(void **) p          = &CArtGallery_vtable;
                *(void **) (p + 0x24) = &data_02134c50;
                CArtGallery_CanvasCtor(p + 0x48, 4);
                CArtGallery_CanvasCtor(p + 0x650, 4);
            }
            break;
        case 24:
            p = Mem_New(0x4c, 3, 4);
            if (p != 0) {
                Init(p, 24, param1, param2, param3);
                *(void **) p = &data_ov005_0214aa78;
            }
            break;
        case 46:
            p = Mem_New(0x24, 3, 4);
            if (p != 0) {
                Init(p, 46, param1, param2, param3);
                *(void **) p = &CUnderConstructionMenu_vtable;
            }
            break;
        case 16:
            p = Mem_New(0x3e8, 3, 4);
            if (p != 0) {
                p = CPirateCards_Ctor(p, param1, param2, param3);
            }
            break;
        case 12:
            p = Mem_New(0x114, 3, 4);
            if (p != 0) {
                Init(p, 12, param1, param2, param3);
                IVBlankProcess_Ctor(p + 0x24, 1, 0);
                *(void **) p          = &GPMenu_CCore_vtable;
                *(void **) (p + 0x24) = &data_02131f1c;
            }
            break;
        case 13:
            p = Mem_New(0x54, 3, 4);
            if (p != 0) {
                p = CGiveGiftMenu_Ctor(p, param1);
            }
            break;
        case 14:
            p = Mem_New(0x44, 3, 4);
            if (p != 0) {
                p = CTextConversationMenu_Ctor(p, param1, param2, param3);
            }
            break;
        case 15:
            p = Mem_New(0x30, 3, 4);
            if (p != 0) {
                Init(p, 15, param1, param2, param3);
                *(void **) p = &CInteractObjectMenu_vtable;
                if (param1 != 0) {
                    *(s32 *) (p + 0x28) = param1;
                } else {
                    *(s32 *) (p + 0x28) = 0;
                }
                if (param2 != 0) {
                    *(s32 *) (p + 0x24) = param2;
                } else {
                    *(s32 *) (p + 0x24) = 0;
                }
                p[0x2c] = 0;
            }
            break;
        case 31:
            p = Mem_New(0x3c, 3, 4);
            if (p != 0) {
                Init(p, 31, param1, param2, param3);
                *(void **) p = &CSocialScreen_vtable;
                SpriteGroup_Ctor(p + 0x24, 15);
            }
            break;
        case 18:
            p = Mem_New(0xa70, 3, 4);
            if (p != 0) {
                p = CMusicGame_Ctor(p, param1, param2, param3);
            }
            break;
        case 19:
            p = Mem_New(0x13c, 3, 4);
            if (p != 0) {
                p = CMusicSaveMenu_Ctor(p, param1, param2, param3);
            }
            break;
        case 17:
            p = Mem_New(0xe8, 3, 4);
            if (p != 0) {
                Init(p, 17, param1, param2, param3);
                *(void **) p = &data_ov008_0214ae84;
            }
            break;
        case 9:
            p = Mem_New(0x24, 3, 4);
            if (p != 0) {
                Init(p, 9, 0, 0, 0);
                *(void **) p = &CCreateASim_Main_vtable;
            }
            break;
        case 10:
            p = Mem_New(0x84, 3, 4);
            if (p != 0) {
                p = CCreateASim_Ctor(p, param1, param2, param3);
            }
            break;
        case 35:
            p = Mem_New(0x90, 3, 4);
            if (p != 0) {
                Init(p, 35, 0, 0, 0);
                *(void **) p = &CWatergunMGMenu_vtable;
            }
            break;
        case 36:
            p = (u8 *) new(3, 4) S36;
            break;
        case 25:
            p = Mem_New(0x78, 3, 4);
            if (p != 0) {
                Init(p, 25, 0, 0, 0);
                *(void **) (p + 0x24) = &data_02131858;
                *(void **) p          = &data_ov001_0214afe8;
                *(void **) (p + 0x24) = &data_ov001_0214b010;
                *(s32 *) (p + 0x48)   = 0x80000000;
                *(s32 *) (p + 0x4c)   = 0x80000000;
                *(void **) p          = &data_ov001_0214b01c;
                *(void **) (p + 0x24) = &data_ov001_0214b044;
            }
            break;
        case 26:
            p = Mem_New(0x78, 3, 4);
            if (p != 0) {
                Init(p, 26, 0, 0, 0);
                *(void **) (p + 0x24) = &data_02131858;
                *(void **) p          = &data_ov001_0214afe8;
                *(void **) (p + 0x24) = &data_ov001_0214b010;
                *(s32 *) (p + 0x48)   = 0x80000000;
                *(s32 *) (p + 0x4c)   = 0x80000000;
                *(void **) p          = &data_ov001_0214b084;
                *(void **) (p + 0x24) = &data_ov001_0214b0ac;
            }
            break;
        case 27:
            p = Mem_New(0x78, 3, 4);
            if (p != 0) {
                Init(p, 27, 0, 0, 0);
                *(void **) (p + 0x24) = &data_02131858;
                *(void **) p          = &data_ov001_0214afe8;
                *(void **) (p + 0x24) = &data_ov001_0214b010;
                *(s32 *) (p + 0x48)   = 0x80000000;
                *(s32 *) (p + 0x4c)   = 0x80000000;
                *(void **) p          = &data_ov001_0214b050;
                *(void **) (p + 0x24) = &data_ov001_0214b078;
            }
            break;
        case 20:
            p = Mem_New(0x148, 3, 4);
            if (p != 0) {
                CMenu_Ctor(p, 20, param1, param2, param3);
                *(void **) p = &CPlacementMenu_vtable;
                Vec2_ZeroCtor(p + 0x48);
                Vec2_ZeroCtor(p + 0x50);
                Fx_EmptyCtor(p + 0x68);
                Vec3_Clear(p + 0x70);
                Vec3_Clear(p + 0x7c);
                Vec3_CtorZero(p + 0x88);
                Vec3_CtorZero(p + 0x94);
                Fx_EmptyCtor(p + 0xa0);
            }
            break;
        case 32:
            p = Mem_New(0xd8, 3, 4);
            if (p != 0) {
                p = CBuildMenu_Ctor(p, param1, param2, param3);
            }
            break;
        case 33:
            p = Mem_New(0x30, 3, 4);
            if (p != 0) {
                p = CNoteMenu_Ctor(p, param1, param2, param3);
            }
            break;
        case 34:
            p = Mem_New(0x78, 3, 4);
            if (p != 0) {
                p = CHotelMusicMenu_Ctor(p, param1, param2, param3);
            }
            break;
        case 21:
            p = Mem_New(0xca40, 3, 4);
            if (p != 0) {
                p = CAlienAutopsy_Ctor(p);
            }
            break;
        case 22:
            p = Mem_New(0x214, 3, 4);
            if (p != 0) {
                p = CMooGooMonkey_Ctor(p, param1, param2, param3);
            }
            break;
        case 23:
            p = Mem_New(0x28, 3, 4);
            if (p != 0) {
                p = CMooGooIntro_Ctor(p, param1, param2, param3);
            }
            break;
        case 37:
            p = Mem_New(0x270, 3, 4);
            if (p != 0) {
                Init(p, 35, param1, param2, param3);
                *(void **) p         = &CBuyMenu_vtable;
                *(s32 *) (p + 0x260) = param1;
            }
            break;
        case 38:
            p = Mem_New(0x30, 3, 4);
            if (p != 0) {
                Init(p, 38, param1, param2, param3);
                *(void **) p        = &CVideoScreenMenu_vtable;
                *(s32 *) (p + 0x24) = param1;
                *(s32 *) (p + 0x28) = param2;
                *(s32 *) (p + 0x2c) = param3;
            }
            break;
        case 39:
            p = Mem_New(0x48, 3, 4);
            if (p != 0) {
                Init(p, 39, param1, param2, param3);
                *(void **) p = &CStatPanelMenu_vtable;
            }
            break;
        case 41:
            p = Mem_New(0x48, 3, 4);
            if (p != 0) {
                Init(p, 41, param1, param2, param3);
                *(void **) p = &CCheckInMenu_vtable;
                p[0x26]      = param1;
                p[0x25]      = param2;
            }
            break;
        case 42:
            p = Mem_New(0x64, 3, 4);
            if (p != 0) {
                Init(p, 42, param1, param2, param3);
                *(void **) p = &CCrimeMGMenu_vtable;
            }
            break;
        case 43:
            p = Mem_New(0x30, 3, 4);
            if (p != 0) {
                Init(p, 43, param1, param2, param3);
                *(void **) p        = &CBGDisplayMenu_vtable;
                p[0x28]             = param1;
                *(s16 *) (p + 0x26) = param2;
                *(s16 *) (p + 0x24) = *(s16 *) (p + 0x26);
                p[0x29]             = param3;
            }
            break;
        case 44:
            p = Mem_New(0x38, 3, 4);
            if (p != 0) {
                Init(p, 44, param1, param2, param3);
                *(void **) p        = &CRoomInfoMenu_vtable;
                *(s16 *) (p + 0x30) = param1;
                p[0x25]             = 0;
                *(s32 *) (p + 0x28) = 0;
                *(s32 *) (p + 0x2c) = 0;
            }
            break;
        case 45:
            p = Mem_New(0x28, 3, 4);
            if (p != 0) {
                p = CCommunicationErrorMenu_Ctor(p, param1, param2, param3);
            }
            break;
        case 1:
        case 5:
        case 6:
        case 7:
        case 28:
        case 47:
            p = Mem_New(0x54, 3, 4);
            if (p != 0) {
                Init(p, 28, param1, param2, param3);
                *(void **) p        = &COptionsMenu_vtable;
                p[0x24]             = 1;
                *(s32 *) (p + 0x28) = 0;
            }
            break;
        case 40:
            p = Mem_New(0x74, 3, 4);
            if (p != 0) {
                Init(p, 40, param1, param2, param3);
                *(void **) p = &CSpamMenu_vtable;
            }
            break;
        case 48:
            p = Mem_New(0xd0, 3, 4);
            if (p != 0) {
                p = CTradingGame_Ctor(p, param1, param2, param3);
            }
            break;
        case 49:
            p = Mem_New(0x30, 3, 4);
            if (p != 0) {
                Init(p, 49, param1, param2, param3);
                *(void **) p = &CCreditsMenu_vtable;
            }
            break;
    }
    return p;
}
