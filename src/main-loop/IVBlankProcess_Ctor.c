/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func020533fcObj {
    void *unk_00;
    s8 unk_04;
} Func020533fcObj;

typedef struct Func020533fcVtbl {
    u8 unk_00[8];
    void (*unk_08)(void **, void *);
    u8 unk_0C[8];
    void (*unk_14)(void **, void *);
} Func020533fcVtbl;

/* Registers a process called at each VBlank: waitsForFrame = waits for a ready frame, position = 0 at the end of
 * the list, 1 at the start. */
void *IVBlankProcess_Ctor(void *self, s8 waitsForFrame, s32 position) {
    Func020533fcObj *obj = self;

    obj->unk_00 = &IVBlankProcess_vtable;
    obj->unk_04 = waitsForFrame;
    switch (position) {
        case 0:
            ((Func020533fcVtbl *) gVBlankProcesses)->unk_08(&gVBlankProcesses, self);
            break;
        case 1:
            ((Func020533fcVtbl *) gVBlankProcesses)->unk_14(&gVBlankProcesses, self);
            break;
    }
    return self;
}
