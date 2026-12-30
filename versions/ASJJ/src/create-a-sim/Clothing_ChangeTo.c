/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 gGame;
extern GameWorld *gWorld;
extern u8 gState;

void Game_LoadMenuOverlay(u8 *p, s32 v);
void CCreateASim_Threads_GetOutfitLook(s32 a, s32 b, s32 c, u8 *d);
void CActorHero_ApplyLook(u8 *a, u8 *b);

/* Changes the player outfit to type type (0 to 5): applies the saved choice, keeps or restores the special outfit
 * (type 2 only) and copies the look to the game state at +0x47AC. */
void Clothing_ChangeTo(u8 *wardrobe, s32 type) {
    u8 fr[0x24];
    s32 sex;
    CActor *hero;
    u8 *heroLook;
    u8 *savedLook;
    s32 outfitType;
    u8 b0;
    u8 b1;

    outfitType = type;
    if (wardrobe[6] == outfitType) {
        return;
    }
    Game_LoadMenuOverlay(*(u8 **) &gGame, 9);
    sex                  = 0;
    hero                 = gWorld->player;
    heroLook             = (u8 *) hero + 0x220;
    *(u16 *) (fr + 0x00) = *(u16 *) (heroLook + 0x00);
    *(u16 *) (fr + 0x02) = *(u16 *) (heroLook + 0x02);
    *(u16 *) (fr + 0x04) = *(u16 *) (heroLook + 0x04);
    *(u16 *) (fr + 0x06) = *(u16 *) (heroLook + 0x06);
    *(u16 *) (fr + 0x08) = *(u16 *) (heroLook + 0x08);
    *(u16 *) (fr + 0x0A) = *(u16 *) (heroLook + 0x0A);
    *(u16 *) (fr + 0x0C) = *(u16 *) (heroLook + 0x0C);
    *(u16 *) (fr + 0x0E) = *(u16 *) (heroLook + 0x0E);
    *(u16 *) (fr + 0x10) = *(u16 *) (heroLook + 0x10);
    *(u16 *) (fr + 0x12) = *(u16 *) (heroLook + 0x12);
    *(u16 *) (fr + 0x14) = *(u16 *) (heroLook + 0x14);
    *(u16 *) (fr + 0x16) = *(u16 *) (heroLook + 0x16);
    *(u32 *) (fr + 0x18) = *(u32 *) (heroLook + 0x18);
    b0                   = heroLook[0x1C];
    b1                   = heroLook[0x1D];
    fr[0x1C]             = b0;
    fr[0x1D]             = b1;
    b0                   = heroLook[0x1E];
    b1                   = heroLook[0x1F];
    fr[0x1E]             = b0;
    fr[0x1F]             = b1;
    b0                   = heroLook[0x20];
    fr[0x20]             = b0;
    if (hero->id == 0x3A || hero->id == 0x3C) {
        sex = 1;
    }
    if (outfitType != 2) {
        if (fr[0x20] != 0) {
            wardrobe[8] = fr[0x20];
            fr[0x20]    = 0;
        }
    }
    if (outfitType == 0) {
        CCreateASim_Threads_GetOutfitLook(sex, 1, wardrobe[1], fr);
    } else if (outfitType == 2) {
        if (wardrobe[8] != 0) {
            fr[0x20] = wardrobe[8];
        }
    }
    CCreateASim_Threads_GetOutfitLook(sex, outfitType, wardrobe[outfitType], fr);
    CActorHero_ApplyLook(((u8 *) hero), fr);
    savedLook                   = *(u8 **) &gState + 0x47b4;
    *(u32 *) (fr + 0x18)        = *(u32 *) (savedLook + 0x18);
    *(u16 *) (savedLook + 0x00) = *(u16 *) (fr + 0x00);
    *(u16 *) (savedLook + 0x02) = *(u16 *) (fr + 0x02);
    *(u16 *) (savedLook + 0x04) = *(u16 *) (fr + 0x04);
    *(u16 *) (savedLook + 0x06) = *(u16 *) (fr + 0x06);
    *(u16 *) (savedLook + 0x08) = *(u16 *) (fr + 0x08);
    *(u16 *) (savedLook + 0x0A) = *(u16 *) (fr + 0x0A);
    *(u16 *) (savedLook + 0x0C) = *(u16 *) (fr + 0x0C);
    *(u16 *) (savedLook + 0x0E) = *(u16 *) (fr + 0x0E);
    *(u16 *) (savedLook + 0x10) = *(u16 *) (fr + 0x10);
    *(u16 *) (savedLook + 0x12) = *(u16 *) (fr + 0x12);
    *(u16 *) (savedLook + 0x14) = *(u16 *) (fr + 0x14);
    *(u16 *) (savedLook + 0x16) = *(u16 *) (fr + 0x16);
    *(u32 *) (savedLook + 0x18) = *(u32 *) (fr + 0x18);
    b0                          = fr[0x1C];
    b1                          = fr[0x1D];
    savedLook[0x1C]             = b0;
    savedLook[0x1D]             = b1;
    b0                          = fr[0x1E];
    b1                          = fr[0x1F];
    savedLook[0x1E]             = b0;
    savedLook[0x1F]             = b1;
    b0                          = fr[0x20];
    savedLook[0x20]             = b0;
    wardrobe[7]                 = wardrobe[6];
    wardrobe[6]                 = outfitType;
}
