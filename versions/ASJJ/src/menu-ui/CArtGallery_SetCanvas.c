#include "m2c.h"

extern s32 gArtGallery;

/* Gives the painting screen the canvas to edit (48x32 bytes, then color +0x600, palette +0x605, flag +0x606);
 * stored in gArtGallery. */
void CArtGallery_SetCanvas(s32 canvas) {
    gArtGallery = canvas;
}
