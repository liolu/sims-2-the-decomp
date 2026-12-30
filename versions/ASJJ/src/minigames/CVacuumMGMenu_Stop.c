/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Bg_ResetAllLayers(void);
void ActorList_DestroyAll(void *p);
void Screen_DisableBlend(void);
s32 MIC_StopAutoSampling(void);
void Mem_DeleteArray(s32 a);
void PM_SetAmp(s32 a);
void Sound_Stop(s32 a);
void Sound_Play(s32 a);
void CControllerManager_SendMessage(void *a, s32 b, void *c, s32 d);

typedef struct {
    u8 b[0x34];
} Ent34;

extern s32 gScreen;
extern Ent34 gActorLists[];
extern GameState *gState;
extern u8 *gWorld;

/* Puts the vacuum away: stops the mic and sounds, adds the earnings at +0x150 to the money and to the State+0x84
 * counter, then notifies the player with message 0x12. */
void CVacuumMGMenu_Stop(CVacuumMGMenu *self) {
    GameState *g;
    u8 *moneyBase;
    u8 *moneyPtr;
    s32 gain;
    s32 amount;
    u8 *player;
    u8 data;

    Bg_ResetAllLayers();
    ActorList_DestroyAll(&gActorLists[gScreen]);
    Screen_DisableBlend();
    MIC_StopAutoSampling();
    Mem_DeleteArray((s32) self->micBuffer);
    PM_SetAmp(0);
    gState->unk_84 += self->earnings;
    g                                    = gState;
    gain                                 = self->earnings;
    amount                               = *(s32 *) ((u8 *) g + 0x2000 + 0xf68);
    amount                               = amount + gain;
    *(s32 *) ((u8 *) g + 0x2000 + 0xf68) = amount;
    moneyBase                            = (u8 *) g + 0x2000;
    amount                               = *(volatile s32 *) (moneyBase + 0xf68);
    moneyPtr                             = (u8 *) &g->money;
    if (amount > 0xf423f) {
        *(s32 *) moneyPtr = 0xf423f;
    } else if (amount < 0) {
        *(s32 *) moneyPtr = 0;
    }
    if (gain > 0) {
        *(u8 *) (moneyPtr + 0xc) = 1;
        *(s32 *) (moneyPtr + 4)  = *(s32 *) (moneyPtr + 4) + gain;
        amount                   = *(volatile s32 *) (moneyPtr + 4);
        if (amount > 0xf423f || amount < 0) {
            *(s32 *) (moneyPtr + 4) = 0xf423f;
        }
    } else {
        *(s32 *) (moneyPtr + 8) = *(s32 *) (moneyPtr + 8) - gain;
        amount                  = *(volatile s32 *) (moneyPtr + 8);
        if (amount > 0xf423f || amount < 0) {
            *(s32 *) (moneyPtr + 8) = 0xf423f;
        }
    }
    if (self->loopSoundId != 0) {
        Sound_Stop(self->loopSoundId);
        self->loopSoundId = 0;
    }
    Sound_Play(0x115);
    player = gWorld;
    data   = 0;
    player = *(u8 **) (player + 0xf8);
    if (player == NULL) {
        return;
    }
    CControllerManager_SendMessage(player + 0x128, 0x12, &data, 2);
}
