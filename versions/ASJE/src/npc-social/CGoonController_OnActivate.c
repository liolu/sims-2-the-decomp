#include "classes.h"
#include "m2c.h"

/* Resets field +0x29 to -1 when the controller takes over; the exact role of this field is unknown. */
void CGoonController_OnActivate(CGoonController *self) {
    self->unk_29 = -1;
}
