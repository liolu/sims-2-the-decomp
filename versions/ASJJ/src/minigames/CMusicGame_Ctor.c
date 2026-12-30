/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);
M2C_UNK CMenu_Ctor(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
extern M2C_UNK CMusicGame_vtable;

/* Constructor of the music mixer (menu 18): mode, arg2 and arg3 are the menu parameters; clears states, buffers
 * and settings. */
void *CMusicGame_Ctor(CMusicGame *self, M2C_UNK mode, M2C_UNK arg2, s32 arg3) {
    CMenu_Ctor(self, 0x12, mode, arg2, arg3);
    self->vtable              = &CMusicGame_vtable;
    self->sprites             = 0;
    self->sessionBackup       = 0;
    self->mixerRecordStart    = 0;
    self->mixerRecordPos      = 0;
    self->keyboardRecordStart = 0;
    self->keyboardRecordPos   = 0;
    self->unk_9A0             = 0;
    self->unk_9A4             = 0;
    self->patterns            = 0;
    self->touchedRegionBits   = 0;
    self->usedButtons         = 0;
    self->buttonsToClear      = 0;
    self->mixerRecordLength   = 0;
    self->mixerFlags          = 0;
    self->commandCount        = 0;
    self->recordState         = 0;
    self->lastRegion          = 0x27;
    self->songCount           = 0;
    self->requestFlags        = 0;
    self->stopRequest         = 0;
    Mem_Set((u8 *) &self->heldKeys, 0, 0xE);
    Mem_Set((u8 *) self + 0x8D2, 0, 0xE);
    Mem_Set((u8 *) &self->mixerRecordStart, 0, 4);
    Mem_Set((u8 *) &self->keyboardRecordStart, 0, 4);
    Mem_Set((u8 *) self + 0xA63, 0, 8);
    Mem_Set((u8 *) self + 0x95C, 0, 0x40);
    Mem_Set((u8 *) &self->songDataId, 0, 4);
    Mem_Set((u8 *) self + 0x940, 0, 5);
    Mem_Set((u8 *) &self->keyboardState, 0, 0x2E);
    Mem_Set((u8 *) &self->unk_90E, 0, 0x2E);
    Mem_Set((u8 *) &self->unk_9AC, 0, 0x90);
    return self;
}
