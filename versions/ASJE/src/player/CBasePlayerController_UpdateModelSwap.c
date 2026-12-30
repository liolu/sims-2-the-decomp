/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s32 CActor_GetBasicAnim(u8 *, s32);
void CActorHero_RefreshLook(u8 *);
void Actor_PlayAnim(u8 *, s32, s32, s32, s32);
void Mem_Delete(s32);
s32 Mem_New(s32, s32, s32);
s32 Random_GetUpTo(s32);
u8 *World_FindActor(s32, s32, s32);
void ModelAnim_LoadVisibility(u8 *);
void ModelAnim_Unload(u8 *);
void ModelAnim_Load(u8 *, u16, s32, u16);
void ModelRes_Load(s32, u16);
void ModelRes_Dtor(s32);
s32 ModelRes_Ctor(void);
extern u8 gCharacterModels[];
extern u8 data_021181d8[];
extern CPopupManager *gGame;
extern u8 *gState;
extern s32 gWorld;

/* Changes the player model to id +0x78 (0x39/0x3A normal, 0x3B/0x3C rat suit): animation 0x8E, model load, 0x8F,
 * then the controls are given back. */
void CBasePlayerController_UpdateModelSwap(CBasePlayerController *self) {
    CActor *hero;
    u16 animId;
    u32 modelIndex;
    s32 oldRes;
    s32 tmp;
    u8 *found;

    hero   = self->actor;
    animId = hero->anim;
    if (animId == 0x8E) {
        if (((u32) (hero->unk_1F8 << 31) >> 31) != 1) {
            return;
        }
        ModelAnim_Unload((u8 *) &hero->model);
        modelIndex = self->pendingModel;
        ModelAnim_Load((u8 *) &self->actor->model, *(u16 *) (data_021181d8 + modelIndex * 8),
                       *(s32 *) (gCharacterModels + modelIndex * 8), *(u16 *) (data_021181d8 + 2 + modelIndex * 8));
        self->actor->id                     = self->pendingModel;
        ((GameState *) gState)->playerModel = self->pendingModel;
        ModelAnim_LoadVisibility((u8 *) &self->actor->model);
        CActorHero_RefreshLook(*(u8 **) (((u8 *) self) + 4));
        Actor_PlayAnim(*(u8 **) (((u8 *) self) + 4), 0x8F, 0, 1, 0);
        oldRes = self->swapModelRes;
        if (oldRes != 0) {
            ModelRes_Dtor(oldRes);
            Mem_Delete(oldRes);
        }
        self->swapModelRes = 0;
        return;
    }
    if (animId == 0x8F) {
        s32 objectId;
        s32 animVariant;
        if (((u32) (hero->unk_1F8 << 31) >> 31) != 1) {
            return;
        }
        animId   = self->pendingModel;
        objectId = 0x14B;
        if (animId == 0x3A) {
            objectId = 5;
        } else if (animId == 0x39) {
            objectId = 0x128;
        }
        if (objectId != 0x14B) {
            found                = World_FindActor(gWorld, 0xB, objectId);
            *(s32 *) (found + 4) = *(s32 *) (found + 4) | 0x10000000;
        }
        hero                = self->actor;
        animVariant         = 1;
        hero->unk_1F8       = hero->unk_1F8 | 0x40;
        self->idleCountdown = self->idleCountdown - 1;
        if (self->idleCountdown == 0) {
            self->idleCountdown = Random_GetUpTo(6) + 6;
            animVariant         = 2;
        }
        Actor_PlayAnim(*(u8 **) (((u8 *) self) + 4), CActor_GetBasicAnim(*(u8 **) (((u8 *) self) + 4), animVariant), 1, 1, 0);
        self->pendingModel = 0;
        *(s32 *) gState    = *(s32 *) gState & ~0x80;
        found              = (u8 *) gGame->menuBottom;
        if (found != NULL) {
            tmp = *(s32 *) (found + 4);
        } else {
            tmp = 0x32;
        }
        if (tmp == 0xC) {
            *(s32 *) (found + 0x6C) = 0;
        }
        return;
    }
    hero->unk_1F8 = hero->unk_1F8 & ~0x40;
    Actor_PlayAnim(*(u8 **) (((u8 *) self) + 4), 0x8E, 0, 1, 0);
    tmp = Mem_New(0x10, 3, 4);
    if (tmp != 0) {
        tmp = ModelRes_Ctor();
    }
    self->swapModelRes = tmp;
    ModelRes_Load(self->swapModelRes, *(u16 *) (data_021181d8 + self->pendingModel * 8));
}
