/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void RomBin_Unload(void);
void Mem_Set(void *, s32, s32);
extern u8 data_021397f0[];
extern u8 data_021397f8[];
extern u8 data_02139800[];
extern u8 data_02139830[];
extern u8 data_021399f0[];
extern s32 gScreen;

/* Removes the rotations, fades and pending copies of the current screen and frees their files. */
void Palette_ResetEffects(void) {
    u32 i;
    u32 k;
    u8 *fade;
    s32 screen;
    s32 slotOffset;

    *(s32 *) (data_021397f8 + gScreen * 4) = 0;
    for (i = 0; i < 12; i++) {
        Mem_Set(data_02139830 + gScreen * 0x60 + i * 8, 0, 8);
    }
    k                                     = 0;
    slotOffset                            = 0;
    screen                                = gScreen;
    *(s32 *) (data_021397f0 + screen * 4) = 0;
    do {
        fade = data_021399f0 + screen * 0x120 + slotOffset;
        if (*(u16 *) (fade + 0x14) != 0xFFFF) {
            RomBin_Unload();
            *(u16 *) (fade + 0x14) = 0xFFFF;
        }
        Mem_Set(fade, 0, 0x18);
        *(u16 *) (fade + 0x14) = 0xFFFF;
        screen                 = gScreen;
        k += 1;
        if (*(s32 *) (data_021397f0 + screen * 4) != 0) {
            *(s32 *) (data_021397f0 + screen * 4) -= 1;
        }
        slotOffset += 0x18;
    } while (k < 12);
    *(s32 *) (data_02139800 + screen * 4) = 0;
}
