/* compiler: 1.2/sp2p3 -O4,s */
#include "classes.h"
#include "m2c.h"

M2C_UNK Bg_ResetAllLayers();
M2C_UNK Palette_StopAnimation(s32);
M2C_UNK RomBin_Unload(M2C_UNK);
M2C_UNK Mem_Delete(s32);
M2C_UNK Screen_DisableBlend();
extern s32 data_0213e5cc;

/* Closes the social game screen: destroys the three texts, stops the palette animation, frees file 0x3F8 and
 * empties the layers. */
void CSocialScreen_Stop(CSocialScreen *self) {
    s32 anim;
    s32 index;
    void **textSprite;

    index = 0;
    do {
        textSprite = M2C_FIELD(((u8 *) self + (index * 4)), void ***, 0x2C);
        if (textSprite != NULL) {
            M2C_FIELD(*textSprite, M2C_UNK(**)(), 4)(textSprite);
        }
        index += 1;
    } while (index < 3);
    anim = self->paletteAnim;
    if (anim != 0) {
        Palette_StopAnimation(anim);
        Mem_Delete(anim);
    }
    RomBin_Unload(0x3F8);
    Bg_ResetAllLayers();
    Screen_DisableBlend();
    Mem_Delete(data_0213e5cc);
}
