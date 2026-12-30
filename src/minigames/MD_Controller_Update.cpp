/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
};

extern "C" {

typedef struct {
    s32 v;
} W32;

extern StylusState *gStylus;
extern s32 gGame;
extern s32 gScreen;
extern GameWorld *gWorld;
extern u8 *gState;

s32 Treasure_GetTypeAt(s32, W32, W32);
s32 Treasure_DigUp(s32, W32, W32);
u8 *Treasure_FindNear(s32, W32, W32);
void MetalDetector_SetDisplayState(u8 *, s32);
void MetalDetector_ShowFindResult(u8 *, s32, s32);
s32 Sound_Play(s32);
void MD_Controller_UpdatePosition(u8 *);
void MetalDetector_SyncSliderShadow(u8 *);
void MetalDetector_HideTarget(u8 *);
void MetalDetector_SetDepthGap(u8 *, s32);
void MetalDetector_ShowTarget(u8 *, u8 *);
void MetalDetector_SetNeedleTarget(u8 *, W32, s32);
s32 MetalDetector_UpdateDisplayState(u8 *, s32);
void Sound_Stop(s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
void CControllerManager_KillByType(s32, s32, s32);
void MetalDetector_UpdateDistortion(u8 *);
void MetalDetector_UpdateGround(u8 *);
void MetalDetector_UpdateNeedle(u8 *);

/* Metal detector loop: buttons, nearby target, depth, energy (+0xD0, saved in State+0x41DC) and states +0x9C (0
 * closing, 1 opening, 2 powering on, 3 running, 4 powering off, 5 find). */
void MD_Controller_Update(u8 *self) {
    u8 frame[0x30];
    u8 *button;
    u8 *nearItem;
    s32 t;
    s32 itemType;
    s32 dugUp;
    s32 v;
    s32 d;
    s32 z;

    button       = *(u8 **) (self + 0xDC);
    t            = button[0x8C];
    button[0x8C] = 0;
    if (t != 0 && self[0xD4] != 0) {
        z                       = 0;
        *(s32 *) (frame + 0)    = z;
        *(s32 *) (frame + 0x14) = z;
        if (*(s32 *) (self + 0xD0) > *(s32 *) (frame + 0) && *(s32 *) (self + 0x9C) != 5) {
            itemType = Treasure_GetTypeAt(*(s32 *) (self + 0x38), *(W32 *) (self + 0xAC), *(W32 *) (self + 0xB0));
            dugUp    = Treasure_DigUp(*(s32 *) (self + 0x38), *(W32 *) (self + 0xAC), *(W32 *) (self + 0xB0));
            if (dugUp != 0) {
                t                       = *(s32 *) (self + 0x34);
                *(s32 *) (frame + 0x18) = t;
                *(s32 *) (self + 0xD0)  = *(s32 *) (self + 0xD0) - t;
            }
            *(s32 *) (self + 0x9C) = 5;
            MetalDetector_SetDisplayState(self + 0x3C, *(s32 *) (self + 0x9C));
            MetalDetector_ShowFindResult(self + 0x3C, itemType, dugUp);
            Sound_Play(0x26F);
        }
    }
    MD_Controller_UpdatePosition(self);
    if (((u32) (gStylus->touching << 29)) >> 31) {
        *(u16 *) (self + 0xC0) = gStylus->x;
        *(u16 *) (self + 0xC2) = gStylus->y;
    }
    ((VA *) *(u8 **) (self + 0xD8))->f2();
    MetalDetector_SyncSliderShadow(self + 0x3C);
    nearItem = Treasure_FindNear(*(s32 *) (self + 0x38), *(W32 *) (self + 0xAC), *(W32 *) (self + 0xB0));
    if (nearItem == 0 || *(s32 *) (self + 0x9C) == 0) {
        self[0xD4] = 0;
        MetalDetector_HideTarget(self + 0x3C);
        MetalDetector_SetDepthGap(self + 0x3C, 0);
    } else {
        self[0xD4]              = 1;
        v                       = *(s32 *) (*(u8 **) (self + 0xD8) + 0x90);
        *(s32 *) (frame + 4)    = v;
        *(s32 *) (frame + 0x1C) = v;
        d                       = ((s32) ((((long long) v << 20) + 0x800) >> 12) >> 12) - nearItem[9];
        if (d < 0) {
            d = -d;
        }
        if (d > 0x80) {
            d = 0x80;
        }
        MetalDetector_SetDepthGap(self + 0x3C, d);
        MetalDetector_ShowTarget(self + 0x3C, nearItem);
    }
    if (*(s32 *) (self + 0x9C) == 3) {
        t                       = *(s32 *) (self + 0x30);
        *(s32 *) (frame + 0x20) = t;
        *(s32 *) (self + 0xD0)  = *(s32 *) (self + 0xD0) - t;
    }
    z                       = 0;
    *(s32 *) (frame + 8)    = z;
    *(s32 *) (frame + 0x24) = z;
    if (*(s32 *) (self + 0xD0) <= *(s32 *) (frame + 8)) {
        *(s32 *) (frame + 0xC)  = z;
        *(s32 *) (frame + 0x28) = z;
        *(s32 *) (self + 0xD0)  = z;
        if (*(s32 *) (self + 0x9C) == 3) {
            *(s32 *) (self + 0x9C) = 4;
            MetalDetector_SetDisplayState(self + 0x3C, *(s32 *) (self + 0x9C));
        }
    }
    MetalDetector_SetNeedleTarget(self + 0x3C, *(W32 *) (self + 0xD0), 1);
    if (MetalDetector_UpdateDisplayState(self + 0x3C, *(s32 *) (self + 0x9C)) != 0) {
        switch (*(s32 *) (self + 0x9C)) {
            case 1:
                *(s32 *) (self + 0x9C) = 2;
                MetalDetector_SetDisplayState(self + 0x3C, *(s32 *) (self + 0x9C));
                *(s32 *) (self + 0xE0) = Sound_Play(0x155);
                break;
            case 2:
                *(s32 *) (self + 0x9C) = 3;
                MetalDetector_SetDisplayState(self + 0x3C, *(s32 *) (self + 0x9C));
                break;
            case 4:
                *(s32 *) (self + 0x9C) = 0;
                MetalDetector_SetDisplayState(self + 0x3C, *(s32 *) (self + 0x9C));
                break;
            case 0:
                if (*(s32 *) (self + 0xE0) != -1) {
                    Sound_Stop(*(s32 *) (self + 0xE0));
                    *(s32 *) (self + 0xE0) = -1;
                }
                Game_OpenMenu(gGame, 0xC, 1, 0, 0, 0);
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                CControllerManager_KillByType((s32) gWorld->player + 0xE0, 0x12, 0);
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
            case 5:
                *(s32 *) (self + 0x9C) = 3;
                MetalDetector_SetDisplayState(self + 0x3C, *(s32 *) (self + 0x9C));
                break;
        }
    }
    MetalDetector_UpdateDistortion(self + 0x3C);
    MetalDetector_UpdateGround(self + 0x3C);
    MetalDetector_UpdateNeedle(self + 0x3C);
    t                                  = *(s32 *) (self + 0xD0);
    *(s32 *) (frame + 0x10)            = t;
    *(s32 *) (gState + 0x4000 + 0x1DC) = t;
}
}
