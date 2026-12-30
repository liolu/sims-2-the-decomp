/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CBasePlayerControllerParams_Ctor(void *);
void Actor_AddController(void *, s32, void *, s32);
void ControllerParams_Dtor(void *);
void CNPCControllerParams_Ctor(void *);
void TexImage_Ctor(void *, s32);
void TexImage_LoadRawWithPalette(void *, u16, s32, s32, s32);
void ModelRes_SetImage(void *, void *);
void TexImage_Dtor(void *);
void *Mem_New(s32, s32, s32);
void *CInteractableConcierge_Ctor(void *, void *);
void *CInteractableSheriff_Ctor(void *, void *);
void *CInteractableShopkeeper_Ctor(void *, void *);
void Music_Play(s32);
void *CInteractableGoon_Ctor(void *, void *);
void *CInteractableCow_Ctor(void *, void *);
void *CInteractableGhost_Ctor(void *, void *);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void *CInteractableCommanderNotGoon_Ctor(void *, void *);
s32 State_GetFlag(void *, s32);
void NNSi_G3dModifyPolygonAttrMask(void *, s32, s32);
void *CInteractableNPC_Ctor(void *, void *);
extern u16 data_02117720[];
extern u16 data_02117738[];
extern u16 data_02117730[];
extern u16 data_02117728[];
extern GameState *gState;

/* Gives the character its behaviour from its id: controller 7 for the player, or controller 5 plus an interaction
 * (+0x130) for NPCs, goons, shopkeepers, sheriff, cow or ghost. */
void CActorCharacter_InitBehaviour(CActorCharacter *self) {
    void *p;
    u8 *modelData;
    s32 bossCount;

    if (self->type == 1) {
        u32 playerParams[4];
        CBasePlayerControllerParams_Ctor(playerParams);
        Actor_AddController(self, 7, playerParams, 0);
        ControllerParams_Dtor(playerParams);
        return;
    }
    {
        u32 npcParams[7];
        CNPCControllerParams_Ctor(npcParams);
        Actor_AddController(self, 5, npcParams, 0);
        switch (self->id) {
            case 43: {
                u32 b[9];
                self->interactable = 0;
                self->flags |= 0x20000;
                TexImage_Ctor(b, 0xffff);
                TexImage_LoadRawWithPalette(b, 0x19f2, 0x40, 0x40, 4);
                ModelRes_SetImage((u8 *) self + 0x1a4, b);
                TexImage_Dtor(b);
                break;
            }
            case 42: {
                u32 b[9];
                self->interactable = 0;
                self->flags |= 0x20000;
                TexImage_Ctor(b, 0xffff);
                TexImage_LoadRawWithPalette(b, 0x15c3, 0x40, 0x40, 4);
                ModelRes_SetImage((u8 *) self + 0x1a4, b);
                TexImage_Dtor(b);
                break;
            }
            case 45:
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableConcierge_Ctor(p, self);
                }
                self->interactable = p;
                self->flags |= 0x20000;
                break;
            case 52:
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableSheriff_Ctor(p, self);
                }
                self->interactable = p;
                break;
            case 41:
            case 44:
            case 46:
            case 47:
            case 48:
            case 51:
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableShopkeeper_Ctor(p, self);
                }
                self->interactable = p;
                self->flags |= 0x20000;
                break;
            case 28:
            case 29:
            case 30:
            case 31: {
                u32 b[9];
                Music_Play(9);
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableGoon_Ctor(p, self);
                }
                self->interactable = p;
                TexImage_Ctor(b, 0xffff);
                TexImage_LoadRawWithPalette(b, data_02117720[self->id - 0x1c], 0x40, 0x40, 4);
                ModelRes_SetImage((u8 *) self + 0x1a4, b);
                TexImage_Dtor(b);
                break;
            }
            case 24:
            case 25:
            case 26:
            case 27: {
                u32 b[9];
                Music_Play(9);
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableGoon_Ctor(p, self);
                }
                self->interactable = p;
                TexImage_Ctor(b, 0xffff);
                TexImage_LoadRawWithPalette(b, data_02117738[self->id - 0x18], 0x40, 0x40, 4);
                ModelRes_SetImage((u8 *) self + 0x1a4, b);
                TexImage_Dtor(b);
                break;
            }
            case 36:
            case 37:
            case 38:
            case 39: {
                u32 b[9];
                bossCount = gState->robotBossCount;
                if (bossCount == 0 || bossCount >= 3) {
                    Music_Play(0xd);
                }
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableGoon_Ctor(p, self);
                }
                self->interactable = p;
                TexImage_Ctor(b, 0xffff);
                TexImage_LoadRawWithPalette(b, data_02117730[self->id - 0x24], 0x40, 0x40, 4);
                ModelRes_SetImage((u8 *) self + 0x1a4, b);
                TexImage_Dtor(b);
                break;
            }
            case 32:
            case 33:
            case 34:
            case 35: {
                u32 b[9];
                Music_Play(8);
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableGoon_Ctor(p, self);
                }
                self->interactable = p;
                TexImage_Ctor(b, 0xffff);
                TexImage_LoadRawWithPalette(b, data_02117728[self->id - 0x20], 0x40, 0x40, 4);
                ModelRes_SetImage((u8 *) self + 0x1a4, b);
                TexImage_Dtor(b);
                break;
            }
            case 1:
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableGoon_Ctor(p, self);
                }
                self->interactable = p;
                break;
            case 40: {
                u32 b[9];
                Music_Play(0xe);
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableGoon_Ctor(p, self);
                }
                self->interactable = p;
                TexImage_Ctor(b, 0xffff);
                TexImage_LoadRawWithPalette(b, 0x1704, 0x40, 0x40, 4);
                ModelRes_SetImage((u8 *) self + 0x1a4, b);
                TexImage_Dtor(b);
                break;
            }
            case 53: {
                u32 b[9];
                TexImage_Ctor(b, 0xffff);
                TexImage_LoadRawWithPalette(b, 0x938, 0x40, 0x40, 4);
                ModelRes_SetImage((u8 *) self + 0x1a4, b);
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableCow_Ctor(p, self);
                }
                self->interactable = p;
                TexImage_Dtor(b);
                self->flags &= ~0x800000;
                break;
            }
            case 54:
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableCow_Ctor(p, self);
                }
                self->interactable = p;
                self->flags &= ~0x800000;
                break;
            case 55:
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableGhost_Ctor(p, self);
                }
                self->interactable = p;
                Actor_PlayAnim(self, 0xc8, 1, 1, 0);
                break;
            case 56:
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableCommanderNotGoon_Ctor(p, self);
                }
                self->interactable = p;
                break;
            case 13:
                if (State_GetFlag(gState, 0x23) == 0) {
                    modelData = self->unk_1A8;
                    NNSi_G3dModifyPolygonAttrMask(modelData + *(s32 *) (modelData + *(u16 *) (modelData + 0xe) + 0xc), 0,
                                                  0x1f0000);
                    self->alpha = 0x14;
                }
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableNPC_Ctor(p, self);
                }
                self->interactable = p;
                break;
            default:
                p = Mem_New(0x20, 0, 4);
                if (p != 0) {
                    p = CInteractableNPC_Ctor(p, self);
                }
                self->interactable = p;
                break;
        }
        ControllerParams_Dtor(npcParams);
    }
}
