/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef volatile u16 vu16;
typedef volatile u32 vu32;

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
};

struct Cfg {
    s32 unk0;
    Fx32 a;
    Fx32 b;
};

struct Opts {
    Cfg *cfg;
    u8 pad[0x98];
    s32 x9c;
};

struct Timer {
    u8 pad[0x1c];
    u32 now;
    u32 last;
    u8 pad24[0xc];
    u8 frame;
};

extern "C" {
void Vram_ClearAll(void);
void OS_InitAlarm(void);
void TP_Init(void);
void MIC_Init(void);
void PM_Init(void);
void GX_Init(void);
void GX_SetDefaultDMA(s32);
void GX_DispOff(void);
void RTC_Init(void);
void SND_Init(void);
void OS_SetIrqFunction(s32, void (*)(void));
void VBlankIntr(void);
u32 OS_EnableIrqMask(u32);
void MIi_CpuClear32(s32, void *, s32);
void RomBin_Open(void);
void Screen_InitVBlankState(void);
void Mem_InitHeaps(void);
void *Mem_New(s32, s32, s32);
void RomBin_CacheCtor(void *);
void Random_Init(void);
void State_Ctor(void *);
void State_StartUp(void *);
void Font_Init(void);
void Text_LoadLanguage(void);
void Card_InitRemovalCheck(void);
s32 Card_InitBackup(void);
void Card_InitPages(void *);
void Save_Init(void);
void State_SetMusicVolume(void *, Fx32);
void State_SetSfxVolume(void *, Fx32, s32);
void Render3D_Init(void *);
void Fade_Init(void);
void Fade_SetBrightness(s32, s32);
void GXx_SetMasterBrightness_(void *, s32);
void Fade_SetMode(s32, s32);
void CPopupManager_Ctor(void *);
void Oam_InitTiles(void);
void Bg_Init(void);
void ActorList_InitAll(void);
void Palette_Init(void);
void Oam_Init(void);
void Stylus_Init(void *);
void World_Ctor(void *);
void GX_VBlankIntr(s32);
void Sound_Init(void);
void Screen_EnableVBlankIrq(void);
void Game_OpenMenu(void *, s32, s32, s32, s32, s32);
void Card_CleanCorruptPages(u8 *);
void Game_Update(void *);
u32 Game_GetFrameCount(void *);
void State_RequestClock(void *);
void VBlankIntrWait(void);
s32 WirelessSession_Update(void);
s32 Wireless_GetLobbyStatus(void);
void State_MarkPauseTime(void *);
void Sound_StopOutput(void);
void PM_GoSleepMode(s32, s32, s32);
void Sound_StartOutput(void);
void State_CatchUpClock(void *);

extern s32 gScreen;
extern u32 data_027e0004;
extern Timer *gPendingDisplay;
extern s32 gScreenStackDepth;
extern u8 gScreenStack[];
extern u32 data_021390e0;
extern u8 *gState;
extern Opts gLoadSave;
extern void *gRenderer;
extern void *gStylus;
extern void *gGame;
extern u8 *gCardPages;

static inline void Fill(void *d, s32 n) {
    volatile s32 v;
    v = 2;
    MIi_CpuClear32(v, d, n);
}

/* Main function of the program. */
void main(void) {
    s32 r;
    s32 saved;
    void *p;

    Vram_ClearAll();
    OS_InitAlarm();
    TP_Init();
    MIC_Init();
    PM_Init();
    GX_Init();
    GX_SetDefaultDMA(2);
    *(vu16 *) 0x4000304 = (*(vu16 *) 0x4000304 & ~0x20e) | 0x20e;
    GX_DispOff();
    *(vu32 *) 0x4001000 &= ~0x10000;
    RTC_Init();
    SND_Init();
    OS_SetIrqFunction(1, VBlankIntr);
    OS_EnableIrqMask(0x40001);
    *(vu16 *) 0x4000208;
    *(vu16 *) 0x4000208 = 1;
    data_027e0004       = 0;
    gScreen             = 0;
    gScreenStackDepth   = 0;
    Fill(gScreenStack, 0x10);
    data_021390e0 = 2;
    RomBin_Open();
    Screen_InitVBlankState();
    Mem_InitHeaps();
    p = Mem_New(0x40, 3, 4);
    if (p != 0) {
        RomBin_CacheCtor(p);
    }
    Random_Init();
    p = Mem_New(0x4824, 3, 4);
    if (p != 0) {
        State_Ctor(p);
    }
    State_StartUp(gState);
    Font_Init();
    Text_LoadLanguage();
    Card_InitRemovalCheck();
    r = Card_InitBackup();
    if (r != 0) {
        p = Mem_New(8, 3, 4);
        if (p != 0) {
            Card_InitPages(p);
        }
        Save_Init();
        if (gLoadSave.x9c != -1) {
            State_SetMusicVolume((u8 *) &((GameState *) gState)->musicVolume, gLoadSave.cfg->a);
            State_SetSfxVolume((u8 *) &((GameState *) gState)->musicVolume, gLoadSave.cfg->b, 0);
        } else {
            State_SetMusicVolume((u8 *) &((GameState *) gState)->musicVolume, Fx32(0x1000));
            State_SetSfxVolume((u8 *) &((GameState *) gState)->musicVolume, Fx32(0x1000), 0);
        }
    }
    Render3D_Init(gRenderer);
    Fade_Init();
    gScreen = 1;
    Fade_SetBrightness(0x3f, -16);
    GXx_SetMasterBrightness_((void *) 0x400006c, -16);
    Fade_SetMode(0x3f, 0);
    gScreen = 0;
    Fade_SetBrightness(0x3f, -16);
    GXx_SetMasterBrightness_((void *) 0x400106c, -16);
    Fade_SetMode(0x3f, 0);
    p = Mem_New(0xe44, 3, 4);
    if (p != 0) {
        CPopupManager_Ctor(p);
    }
    Oam_InitTiles();
    Bg_Init();
    ActorList_InitAll();
    Palette_Init();
    Oam_Init();
    Stylus_Init(gStylus);
    p = Mem_New(0x17c, 3, 4);
    if (p != 0) {
        World_Ctor(p);
    }
    GX_VBlankIntr(1);
    Sound_Init();
    Screen_EnableVBlankIrq();
    if (r == 0) {
        Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
        Game_OpenMenu(gGame, 0x2b, 1, 4, 0x97d, 0);
    } else if (gCardPages[5] != 0) {
        Card_CleanCorruptPages(gCardPages);
        Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
        Game_OpenMenu(gGame, 0x2b, 1, 4, 0x97f, 1);
    } else {
        Game_OpenMenu(gGame, 0x26, 0, 0x18, 0, 3);
        Game_OpenMenu(gGame, 0x2b, 1, 3, 0x32, 0);
    }
    for (;;) {
        saved = gScreen;
        Game_Update(gGame);
        if (Game_GetFrameCount(gGame) % 30 == 0) {
            State_RequestClock(gState);
        }
        do {
            VBlankIntrWait();
        } while (gPendingDisplay->now - gPendingDisplay->last < data_021390e0);
        if (WirelessSession_Update() != 0) {
            Game_OpenMenu(gGame, 0, 0, 0, 0, 0);
            Game_OpenMenu(gGame, 0x2d, 1, 0xa20, 0, 0);
        }
        gPendingDisplay->last = gPendingDisplay->now;
        gScreen               = saved;
        if ((u8) ((*(vu16 *) 0x27fffa8 & 0x8000) >> 15) == 1) {
            if (Wireless_GetLobbyStatus() != 0) {
                Game_OpenMenu(gGame, 0, 0, 0, 0, 0);
                Game_OpenMenu(gGame, 0x2d, 1, 0xa20, 0, 0);
            }
            if ((data_027e0004 & 0x200000) == 0) {
                State_MarkPauseTime(gState);
                Sound_StopOutput();
                PM_GoSleepMode(0xc, 0, 0);
                Sound_StartOutput();
                State_CatchUpClock(gState);
            }
        }
        gPendingDisplay->frame++;
    }
}
}
