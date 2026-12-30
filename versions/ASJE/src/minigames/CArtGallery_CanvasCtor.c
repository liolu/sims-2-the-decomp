/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Fills a 32 x 48 byte grid with 1 and stores arg1 at +0x600, probably an art gallery canvas. */
void CArtGallery_CanvasCtor(CArtGallery *self, s32 arg1) {
    u32 i;
    u32 j;
    u8 *row;
    self->paletteIndex = 0;
    row                = (u8 *) self;
    for (i = 0; i < 0x20; i++) {
        for (j = 0; j < 0x30; j++) {
            row[j] = 1;
        }
        row += 0x30;
    }
    self->color = arg1;
}
