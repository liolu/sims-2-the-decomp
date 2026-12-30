/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "globals.h"
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;

void Bg_SetControl(s32, U16One);

/* On each VBlank, swaps the two buffers of layer 1 (flag +0xC69) to show the canvas without flicker. */
void CArtGallery_OnVBlank(CArtGallery *self) {
    if (self->bufferFlag != 0) {
        Bg_SetControl(1, *(U16One *) &data_021249f0);
    } else {
        Bg_SetControl(1, *(U16One *) &data_021249ec);
    }
    self->bufferFlag = (self->bufferFlag == 0) ? 1 : 0;
}
