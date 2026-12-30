/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gState[];
extern u16 CActorHero_GetFaceTexture(void *);
extern u16 CActorHero_GetSkinTone(void *);
extern u16 CActorHero_GetTemporaryTan(void *);
extern u16 CActorHero_GetHairColor(void *);
extern u16 CActorHero_GetTopTexture(void *);
extern u16 CActorHero_GetBottomTexture(void *);
extern u16 CActorHero_GetTopColorA(void *);
extern u16 CActorHero_GetBottomColorA(void *);
extern u16 CActorHero_GetBottomColorB(void *);
extern u16 CActorHero_GetTopColorB(void *);
extern u16 CActorHero_GetBottomColorC(void *);
extern u16 CActorHero_GetHairAccessoryColor(void *);
extern u8 CActorHero_GetSpecialOutfit(void *);
extern s32 CActorHero_GetPartVariant(void *, s32);
extern s32 CActorHero_GetPartBaseNode(s32);
extern void CCreateASim_Threads_GetOutfitLook(u16, s32, u8, void *);
extern void Clothing_SetCurrentType(void *, s32, u8);
extern void State_SetPlayerLook(u8 *, u8 *);

/* Builds the 0x24-byte appearance structure of the displayed Sim, chosen outfit included, then stores it in the
 * save (State+0x47AC). */
void CCreateASim_SaveLook(u8 *self) {
    u8 look[0x28];
    s32 clothingType;
    s32 slot;
    u8 *state;

    *(s32 *) (look + 0x18) = (s32) 0x80000000;
    if (((CCreateASim *) self)->gender == 1) {
        *(u16 *) (look + 0x24) = 0x3A;
    } else {
        *(u16 *) (look + 0x24) = 0x39;
    }
    *(u16 *) (look + 0x0)  = CActorHero_GetFaceTexture(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48));
    *(u16 *) (look + 0x12) = CActorHero_GetSkinTone(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48));
    *(u16 *) (look + 0x14) = CActorHero_GetTemporaryTan(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48));
    *(u16 *) (look + 0x16) = CActorHero_GetHairColor(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48));
    *(u16 *) (look + 0x2)  = CActorHero_GetTopTexture(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48));
    *(u16 *) (look + 0x4)  = CActorHero_GetBottomTexture(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48));
    *(u16 *) (look + 0x6)  = CActorHero_GetTopColorA(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48));
    *(u16 *) (look + 0x8)  = CActorHero_GetBottomColorA(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48));
    *(u16 *) (look + 0xA)  = CActorHero_GetBottomColorB(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48));
    *(u16 *) (look + 0xC)  = CActorHero_GetTopColorB(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48));
    *(u16 *) (look + 0xE)  = CActorHero_GetBottomColorC(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48));
    *(u16 *) (look + 0x10) = CActorHero_GetHairAccessoryColor(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48));
    *(u8 *) (look + 0x20)  = CActorHero_GetSpecialOutfit(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48));
    *(s32 *) (look + 0x18) = *(s32 *) (*(u8 **) gState + 0x4000 + 0x7C4);
    clothingType           = CActorHero_GetPartVariant(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48), 0);
    look[0x1C]             = (u8) (clothingType + CActorHero_GetPartBaseNode(0));
    clothingType           = 0;
    if (((CCreateASim *) self)->clothingType != 0xFE) {
        for (slot = 0; slot < 6; slot++) {
            state             = *(u8 **) gState;
            state[slot + 0xC] = self[((CCreateASim *) self)->gender * 12 + slot * 2 + 0x29];
        }
        if (((CCreateASim *) self)->clothingType < 4) {
            clothingType = ((CCreateASim *) self)->clothingType;
        }
    }
    if (((CCreateASim *) self)->page == 5) {
        clothingType = 5;
    } else if (((CCreateASim *) self)->page == 7) {
        if (((CCreateASim *) self)->clothingType != 0xFE) {
            clothingType = ((CCreateASim *) self)->clothingType;
        } else {
            clothingType = (*(u8 **) gState)[0x12];
        }
    } else if (((CCreateASim *) self)->page == 6) {
        clothingType = (*(u8 **) gState)[0x12];
    }
    if (clothingType == 1) {
        clothingType = 0;
    }
    CCreateASim_Threads_GetOutfitLook(((CCreateASim *) self)->gender, clothingType, (*(u8 **) gState + clothingType)[0xC],
                                      look);
    if (clothingType == 0) {
        CCreateASim_Threads_GetOutfitLook(((CCreateASim *) self)->gender, 1, (*(u8 **) gState)[0xD], look);
    }
    if (((CCreateASim *) self)->page != 5) {
        Clothing_SetCurrentType(*(u8 **) gState + 0xC, clothingType,
                                CActorHero_GetSpecialOutfit(*(void **) (self + ((CCreateASim *) self)->gender * 4 + 0x48)));
    }
    State_SetPlayerLook(*(u8 **) gState, look);
}
