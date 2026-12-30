/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" {
s32 Actor_PushController(...);
void CCoreStateControllerParams_Ctor(...);
void CAnimationControllerParams_Ctor(...);
void CWaitForControllerParams_Ctor(...);
void ControllerParams_Dtor(...);
s32 Game_ShowPopup(...);
s32 Player_GetRoomPlateIndex(...);
void Player_StartPlateCooldown(...);
void State_SetFlag(...);
s32 Text_GetString(...);
void Text_SetSecondString(...);
void World_MarkMissionRodTaken(...);
extern u8 *gState;
extern u8 *gWorld;
extern u8 *gGame;

/* Picks up a counted object: raises counter State+0x24+type (0 bar, 1 plate, 2 gourd, 3 ship part, maximum 250). A
 * new plate sets a bit at State+0x20; 12 and 24 plates unlock a song. */
s32 CInteractableCountable_DoAction(u8 *self) {
    s32 wordIndex;
    s32 plateCount;
    s32 total;
    s32 k;
    u8 coreParams[0x1c];
    u8 animParams[0x3c];
    u8 waitParams[0x4c];
    s32 hero;
    s32 plate;
    s32 i;
    s32 j;
    u8 *state;
    u8 *popup;

    if ((gState + 0x24)[*(s32 *) (self + 0x20)] >= 0xfa) {
        Game_ShowPopup(gGame, 0x98b, -1, 0, 0, 1);
        return 0;
    }
    hero = *(s32 *) (gWorld + 0xf8);
    CCoreStateControllerParams_Ctor(coreParams);
    Actor_PushController(hero, 0x26, coreParams, 0);
    CAnimationControllerParams_Ctor(animParams);
    *(s16 *) (animParams + 0x30) = 0x51;
    *(s32 *) (animParams + 0x10) = 0x16d;
    Actor_PushController(hero, 3, animParams, 0);
    CWaitForControllerParams_Ctor(waitParams);
    *(s16 *) (waitParams + 0x30) = 0x50;
    *(u8 **) (waitParams + 0x10) = *(u8 **) (self + 4);
    *(s16 *) (waitParams + 0x1c) = 0x13;
    *(u8 **) (waitParams + 0x18) = *(u8 **) (self + 4);
    *(s32 *) (waitParams + 0x2c) = 0;
    Actor_PushController(hero, 8, waitParams, 0);
    (gState + 0x24)[*(s32 *) (self + 0x20)]++;
    if (*(s32 *) (self + 0x20) == 1) {
        plate     = Player_GetRoomPlateIndex(gState + 0x18);
        wordIndex = plate >> 5;
        if (((1 << (plate & 0x1f)) & ((u32 *) (gState + 0x20))[wordIndex]) == 0) {
            ((u32 *) (gState + 0x20))[wordIndex] |= 1 << (plate & 0x1f);
            plateCount = 0;
            for (i = 0; i < 32; i++) {
                plateCount += (*(u32 *) (gState + 0x20) >> i) & 1;
            }
            if (plateCount == 24) {
                Game_ShowPopup(gGame, 0x487, -1, 0, 0, 1);
                *(u32 *) gState |= 0x10000;
                State_SetFlag(gState, 0x49, 1);
                Text_SetSecondString(Text_GetString(0x6f1));
                popup                    = gGame;
                *(s32 *) (popup + 0xe38) = 0x994;
                *(s32 *) (popup + 0xe3c) = -1;
                *(u8 *) (popup + 0xe40)  = 0;
            } else {
                Game_ShowPopup(gGame, 0x486, -1, 0, 0, 1);
                state = gState;
                total = 0;
                for (j = 0; j < 32; j++) {
                    total += (*(u32 *) (state + 0x20) >> j) & 1;
                }
                if (total == 12) {
                    *(u32 *) state |= 0x8000;
                    State_SetFlag(gState, 0x48, 1);
                    Text_SetSecondString(Text_GetString(0x6f0));
                    popup                    = gGame;
                    *(s32 *) (popup + 0xe38) = 0x994;
                    *(s32 *) (popup + 0xe3c) = -1;
                    *(u8 *) (popup + 0xe40)  = 0;
                }
            }
        }
        Player_StartPlateCooldown(gState + 0x18);
    } else if (*(s32 *) (self + 0x20) == 0 && *(u8 *) (gState + 0x2f80) == 0) {
        World_MarkMissionRodTaken(gWorld, *(u8 **) (self + 4));
    }
    if (*(s32 *) (self + 0x20) == 0 || *(s32 *) (self + 0x20) == 2) {
        state = gState;
        for (k = 0; k < 15; k++) {
            if (((u8 **) (state + 0x210c))[k] == *(u8 **) (self + 4)) {
                *(state + *(s32 *) (gWorld + 0xf4) * 0xfc + k * 16 + 0x9d) = 1;
                break;
            }
        }
    }
    *(s32 *) (*(u8 **) (self + 4) + 0x130) = 0;
    if (self != 0) {
        ((VA *) self)->f1();
    }
    ControllerParams_Dtor(waitParams);
    ControllerParams_Dtor(animParams);
    ControllerParams_Dtor(coreParams);
    return 6;
}
}
