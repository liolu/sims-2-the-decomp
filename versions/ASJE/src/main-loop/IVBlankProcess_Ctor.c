/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern M2C_UNK IVBlankProcess_vtable;
extern void *gVBlankProcesses;

/* Registers a process called at each VBlank: waitsForFrame = waits for a ready frame, position = 0 at the end of
 * the list, 1 at the start. */
void *IVBlankProcess_Ctor(IVBlankProcess *self, s8 waitsForFrame, s32 position) {
    self->vtable = &IVBlankProcess_vtable;
    self->unk_4  = waitsForFrame;
    switch (position) {                                 /* irregular */
        case 0:
            M2C_FIELD(gVBlankProcesses, M2C_UNK(**)(void **, void *), 8)(&gVBlankProcesses, self);
            break;
        case 1:
            M2C_FIELD(gVBlankProcesses, M2C_UNK(**)(void **, void *), 0x14)(&gVBlankProcesses, self);
            break;
    }
    return self;
}
