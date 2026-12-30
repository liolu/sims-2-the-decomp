/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

/* At menu creation, prepares the background setting +0xD0 of the Pockets tab from the video blocks reserved by the
 * menu (+0xC0). */
void GPMenu_CTabPockets_OnShow(GPMenu_CTabPockets *self) {
    self->bgControl =
        (u16) ((self->bgControl & ~0x1C) | (((u16) ((u32) (M2C_FIELD(self->core, u16 *, 0xC0) << 0x1B) >> 0x1D) & 7) * 4));
    self->bgControl = (u16) ((self->bgControl & ~0x1F00) |
                             (((u16) ((u32) (M2C_FIELD(self->core, u16 *, 0xC0) << 0x13) >> 0x1B) & 0x1F) << 8));
    self->bgControl = (u16) ((self->bgControl & ~3) | 2);
    self->bgControl = (u16) (self->bgControl & ~0x40);
    self->bgControl = (u16) (self->bgControl & ~0x80);
    self->bgControl = (u16) (self->bgControl & ~0x2000);
    self->bgControl = (u16) (self->bgControl & ~0x20);
    self->bgControl = (u16) (self->bgControl & ~0xC000);
}
