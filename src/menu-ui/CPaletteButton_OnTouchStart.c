/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Sound_Play(M2C_UNK);
extern void *gArtGallery;

/* Selects the touched color: moves the selection frame, plays sound 0xBD and writes the button number + 1 into the
 * canvas (+0x600). */
void CPaletteButton_OnTouchStart(CPaletteButton *self) {
    u16 colorIndex;
    void *newFrame;
    void *oldFrame;
    void *screen;

    screen                        = (void *) self->scale.x;
    colorIndex                    = self->id;
    oldFrame                      = M2C_FIELD((screen + (M2C_FIELD(screen, s32 *, 0x38) * 4)), void **, 0xCA8);
    M2C_FIELD(oldFrame, s32 *, 4) = (s32) (M2C_FIELD(oldFrame, s32 *, 4) & ~1);
    newFrame                      = M2C_FIELD((screen + (colorIndex * 4)), void **, 0xCA8);
    M2C_FIELD(newFrame, s32 *, 4) = (s32) (M2C_FIELD(newFrame, s32 *, 4) | 1);
    if (M2C_FIELD(screen, s32 *, 0x38) != colorIndex) {
        Sound_Play(0xBD);
    }
    M2C_FIELD(screen, s32 *, 0x38)       = (s32) colorIndex;
    M2C_FIELD(gArtGallery, s32 *, 0x600) = (s32) (M2C_FIELD(screen, s32 *, 0x38) + 1);
}
