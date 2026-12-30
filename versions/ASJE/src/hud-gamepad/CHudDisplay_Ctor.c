#include "classes.h"
#include "m2c.h"

extern M2C_UNK CHudDisplay_vtable;
extern M2C_UNK CMoodMeter_vtable;

/* Builds the game HUD: image 0x101E, tile position 0x57, row 0x16, meter of length 6. */
void CHudDisplay_Ctor(CHudDisplay *self) {
    self->vtable       = &CMoodMeter_vtable;
    self->imageId      = 0x101E;
    self->tileIndex    = 0;
    self->flags        = 0;
    self->row          = 0;
    self->palette      = 0;
    self->targetPixels = 0;
    self->shownPixels  = 0;
    self->maxPixels    = 0;
    self->length       = 6;
    self->vtable       = &CHudDisplay_vtable;
    self->imageId      = 0x101E;
    self->row          = 0x16;
    self->tileIndex    = 0x57;
}
