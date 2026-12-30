/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);
M2C_UNK CMenu_Ctor(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
extern M2C_UNK CAlienAutopsy_vtable;

/* Constructor of the autopsy minigame (menu 0x15): clears the 3 organs (+0x28), the 8 parasites (+0x58) and the
 * state +0xC9F4. */
void *CAlienAutopsy_Ctor(CAlienAutopsy *self) {
    CMenu_Ctor(self, 0x15, 0, 0, 0);
    self->vtable       = &CAlienAutopsy_vtable;
    self->spriteGroup  = 0;
    self->parasiteFile = 0;
    self->bodySpans    = 0;
    self->tileMemory   = 0;
    self->earningsText = 0;
    self->state        = 0;
    self->mode         = 0;
    self->unk_CA1C     = 0;
    self->unk_CA20     = 0;
    self->unk_CA24     = 0;
    self->unk_CA28     = 0;
    Mem_Set((u8 *) self + 0x28, 0, 0x30);
    Mem_Set((u8 *) self + 0x58, 0, 0xC0);
    self->membraneMask = 0;
    return self;
}
