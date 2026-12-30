/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 a, b;
} P2;
typedef struct {
    P2 p[4];
} T8;
typedef struct {
    u8 a, b, c, d;
} B4;

extern s32 RomBin_GetUnpacked(s32);
extern M2C_UNK ModelRes_LoadTextureData(void *, M2C_UNK, s32, M2C_UNK, s32);
extern u8 gHeroPartBaseNodes[];
extern u8 data_0212faa8[];
extern u8 data_0212fac8[];

/* Loads the texture matching the hairstyle chosen for the player Sim and applies it to the model. */
void CActorHero_LoadHairTexture(CActorHero *self) {
    B4 baseNodes;
    T8 maleFiles;
    T8 femaleFiles;
    u32 hairStyle;
    s32 r;

    maleFiles   = *(T8 *) data_0212fac8;
    femaleFiles = *(T8 *) data_0212faa8;
    baseNodes   = *(B4 *) gHeroPartBaseNodes;
    hairStyle   = (u8) (self->unk_23C - baseNodes.a);
    r           = ((u16 *) &femaleFiles)[hairStyle];
    if (self->id == 0x3a) {
        r = ((u16 *) &maleFiles)[hairStyle];
    }
    r = RomBin_GetUnpacked(r);
    ModelRes_LoadTextureData((u8 *) self + 0x1a4, 0, r, 0x1000, 0);
}
