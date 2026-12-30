/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 data_ov010_02152ab4;
extern u8 data_ov010_02152abc;
extern u8 data_ov010_02152ac4;
extern u8 gMooGooRainbowImage;
extern u8 data_ov010_02152b38;

void CActorSprite_ReleasePalette(void *);
void CActorSprite_SetPaletteSlot(void *, s32);
void CActorSprite_SetResource(void *, void *);
void CActorSprite_SetFrame(void *, u8);

/* Gives card icon icon the image and palette of card code cardCode (color = code / 8, value = remainder); 0xFF
 * hides the card. */
void CMooGooMonkey_SetCardSprite(void *unused, CMooGooActor *icon, s32 cardCode) {
    CActorSprite_ReleasePalette(icon);
    CActorSprite_ReleasePalette(icon->unk_74);
    if (cardCode == 0xFF) {
        icon->flags &= ~1;
        *(s32 *) (icon->unk_74 + 4) &= ~1;
        return;
    }
    if (cardCode < 0x30) {
        s32 monkeyIndex = cardCode / 8;
        s32 paletteSlot = monkeyIndex + 1;
        CActorSprite_SetPaletteSlot(icon, paletteSlot);
        CActorSprite_SetResource(icon, &data_ov010_02152ab4);
        CActorSprite_SetFrame(icon, (u8) (cardCode % 8));
        CActorSprite_SetPaletteSlot(icon->unk_74, paletteSlot);
        CActorSprite_SetResource(icon->unk_74, *(void **) (&data_ov010_02152b38 + monkeyIndex * 8));
        *(s32 *) (icon->unk_74 + 4) |= 1;
    } else {
        if (cardCode < 0x32) {
            CActorSprite_SetResource(icon, &data_ov010_02152abc);
        } else if (cardCode < 0x34) {
            CActorSprite_SetResource(icon, &data_ov010_02152ac4);
        } else {
            CActorSprite_SetResource(icon, &gMooGooRainbowImage);
        }
        CActorSprite_SetPaletteSlot(icon, ((cardCode - 0x30) / 2) + 9);
        *(s32 *) (icon->unk_74 + 4) &= ~1;
    }
    icon->flags |= 1;
    icon->flags &= ~0x10;
}
