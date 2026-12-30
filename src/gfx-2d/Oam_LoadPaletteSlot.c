/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Palette_LoadObjFile(s32, s32, s32);

extern u8 gOamPaletteSlots;
extern u8 data_0213d56c;
extern u8 data_0213d574;
extern s32 gScreen;

/* Loads into slot slot the matching sprite palette of ID table paletteIds. */
void Oam_LoadPaletteSlot(s32 slot, u16 *paletteIds) {
    s32 a;
    s32 b;
    b                                          = slot * 0xC;
    a                                          = gScreen * 0xC4;
    *(u16 *) (b + ((s32) &data_0213d56c + a))  = slot;
    *(u16 **) (b + ((s32) &data_0213d574 + a)) = paletteIds;
    Palette_LoadObjFile(paletteIds[*(s32 *) ((s32) &gOamPaletteSlots + a)], slot * 0x10, 0x10);
}
