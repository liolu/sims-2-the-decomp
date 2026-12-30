#include "classes.h"
#include "m2c.h"

extern M2C_UNK CMoodMeter_vtable;
extern M2C_UNK CNPCMoodMeter_vtable;

/* Builds the mood gauge of a character: image 0x1694, tile position 0x98, row 0, length 6. */
void CNPCMoodMeter_Ctor(CNPCMoodMeter *self) {
    self->vtable       = &CMoodMeter_vtable;
    self->imageId      = 0x101E;
    self->tilePos      = 0;
    self->dirtyFlags   = 0;
    self->tileRow      = 0;
    self->paletteSlot  = 0;
    self->targetValue  = 0;
    self->shownValue   = 0;
    self->maxValue     = 0;
    self->segmentCount = 6;
    self->vtable       = &CNPCMoodMeter_vtable;
    self->imageId      = 0x1694;
    self->tileRow      = 0;
    self->tilePos      = 0x98;
}
