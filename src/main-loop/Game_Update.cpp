/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

extern "C" {

typedef struct {
    s32 type;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 h;
} Params;

struct Scene {
    virtual void f0();
    virtual void Destroy();
    virtual void Start();
    virtual void Update();
    virtual void Stop();
    Params p;
    u8 pad24[0x70 - 0x24];
    s32 x70;
};

typedef struct {
    u8 pad0[8];
    s32 x8;
    u8 padc[0xda8 - 0xc];
    Scene *obj[2];
    Params saved[2];
    Params pending[2];
    s32 frame;
    s32 pade34;
    s32 e38;
    s32 e3c;
    u8 e40;
    u8 state[2];
} Game;

extern s32 gScreen;
extern u32 data_027e0004;
extern void *gPad;
extern void *gStylus;
extern u8 gCamera[];
extern void *gRenderer;
extern u8 gPaletteAnims[];
extern u8 gVBlankProcesses[];

void Input_UpdateKeys(void *);
void Stylus_Update(void *);
void Camera_Update(void *);
u32 Render3D_BeginFrame(void *);
void Oam_FlushFreedTiles(void);
void Game_ShowPopup(Game *, s32, s32, s32, s32, u8);
s32 Fade_IsActive(void);
s32 Fade_Update(void);
void Fade_StartOut(void);
void RomBin_UpdateCache(s32);
Scene *Game_CreateMenu(Game *, s32, s32, s32, s32);
void Fade_StartIn(void);
void ActorList_UpdateCurrentScreen(void);
void Bg_Update(void);
void Palette_UpdateEffects(void);
void Palette_UpdateAnimations(void *);
void Oam_HideUnusedEntries(void);
void CPopupManager_Update(Game *);
void IVBlankProcess_SetFrameReady(void *);
void Render3D_EndFrame(void *);
void Sound_Update(void);

/* One frame loop: keys, stylus, fades, menus of both screens, camera, backgrounds, palettes and sprites. */
void Game_Update(Game *g) {
    s32 menuClosed;
    u32 i;
    s32 menuType;

    menuClosed = 0;
    Input_UpdateKeys(gPad);
    Stylus_Update(gStylus);
    Camera_Update(gCamera);
    Render3D_BeginFrame(gRenderer);
    for (i = 0; i < 2; i++) {
        gScreen = i;
        Oam_FlushFreedTiles();
    }
    if (g->obj[1] != 0) {
        menuType = g->obj[1]->p.type;
    } else {
        menuType = 0x32;
    }
    if (menuType == 0xc && g->e38 >= 0 && g->pending[1].type == 0x32 && (data_027e0004 & (0x4020 << gScreen)) == 0 &&
        g->x8 == 0) {
        gScreen = 1;
        Game_ShowPopup(g, g->e38, g->e3c, 0, 0, 1);
        g->e3c = -1;
        g->e38 = -1;
        if (g->e40 != 0) {
            g->obj[1]->x70 = 1;
        }
        g->e40 = 0;
    }
    for (i = 0; i < 2; i++) {
        gScreen = i;
        if (Fade_IsActive() != 0) {
            if (Fade_Update() == 0) {
                u32 m         = 0x800020 << gScreen;
                u32 v         = data_027e0004 & ~m;
                data_027e0004 = v;
                if (g->pending[i].type != 0x32 && g->state[i] == 4) {
                    data_027e0004 = v | m;
                    g->state[i]   = 1;
                    if (g->obj[i] != 0) {
                        g->obj[i]->Stop();
                        g->saved[i] = g->obj[i]->p;
                        if (g->obj[i] != 0) {
                            g->obj[i]->Destroy();
                        }
                        g->obj[i] = 0;
                        Oam_FlushFreedTiles();
                        menuClosed = 1;
                    }
                }
            } else {
                if (g->state[i] == 3 && g->pending[i].type == 0x32 && g->obj[i] != 0) {
                    g->obj[i]->Update();
                }
            }
        } else {
            s32 nextMenu = g->pending[i].type;
            if (nextMenu != 0x32) {
                Fade_StartOut();
                data_027e0004 |= 0x20 << gScreen;
                g->state[i] = 4;
                if (i == 1 && g->pending[0].type != 0x32 && g->state[0] != 4) {
                    if (gScreen == 0) {
                        gScreen = 1;
                    } else {
                        gScreen = 0;
                    }
                    Fade_StartOut();
                    data_027e0004 |= 0x20 << gScreen;
                    if (gScreen == 0) {
                        gScreen = 1;
                    } else {
                        gScreen = 0;
                    }
                    g->state[0] = 4;
                }
            } else if ((g->x8 <= 0 || i == 0) && (data_027e0004 & (0x4000 << gScreen)) == 0 && nextMenu == 0x32 &&
                       g->obj[i] != 0) {
                g->obj[i]->Update();
            }
        }
    }
    if ((data_027e0004 & 0x400) != 0x400) {
        RomBin_UpdateCache(menuClosed);
    }
    for (i = 0; i < 2; i++) {
        gScreen = i;
        if (g->state[i] == 1) {
            g->state[i]        = 3;
            g->obj[i]          = Game_CreateMenu(g, g->pending[i].type, g->pending[i].a, g->pending[i].b, g->pending[i].c);
            g->pending[i].type = 0x32;
            data_027e0004 |= 0x20 << gScreen;
            if (g->obj[i] != 0) {
                g->obj[i]->Start();
            }
            Fade_StartIn();
            data_027e0004 &= ~(0x800000 << gScreen);
        }
    }
    for (i = 0; i < 2; i++) {
        gScreen = i;
        ActorList_UpdateCurrentScreen();
        Bg_Update();
        Palette_UpdateEffects();
        Palette_UpdateAnimations(gPaletteAnims + gScreen * 0x34);
        Oam_HideUnusedEntries();
    }
    if (g->x8 >= 1) {
        CPopupManager_Update(g);
    }
    IVBlankProcess_SetFrameReady(gVBlankProcesses);
    Render3D_EndFrame(gRenderer);
    *(volatile u32 *) REG_SWAP_BUFFERS = 3;
    Sound_Update();
    g->frame++;
}
}
