/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Palette_LoadBgData(s32, M2C_UNK, M2C_UNK);
M2C_UNK Sound_Play(s32);
extern void *gArtGallery;

/* Goes to the previous (button 0xC) or next palette among 16, loads it on screen and remembers it in the canvas
 * (+0x605); sound 0x169. */
void CArrowButton_OnClick(CArrowButton *self) {
    CArtGallery *gallery;

    gallery = (void *) self->scale.x;
    if (self->id == 0xC) {
        gallery->unk_3C = (s32) (gallery->unk_3C - 1);
    } else {
        gallery->unk_3C = (s32) (gallery->unk_3C + 1);
    }
    gallery->unk_3C                     = (s32) (gallery->unk_3C & 0xF);
    M2C_FIELD(gArtGallery, s8 *, 0x605) = (s8) gallery->unk_3C;
    gallery->unk_64D                    = (s8) gallery->unk_3C;
    Palette_LoadBgData(gallery->unk_CE4 + (gallery->unk_3C << 5), 0x10, 0x10);
    Sound_Play(0x169);
}
