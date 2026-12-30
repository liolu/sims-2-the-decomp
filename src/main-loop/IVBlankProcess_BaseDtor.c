/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func0205334cVtbl {
    u8 unk_00[0xC];
    void (*unk_0C)(void **, M2C_UNK **);
} Func0205334cVtbl;

/* Base destructor of VBlank processes: removes the object from the gVBlankProcesses list. */
M2C_UNK **IVBlankProcess_BaseDtor(M2C_UNK **self) {
    *self = &IVBlankProcess_vtable;
    ((Func0205334cVtbl *) gVBlankProcesses)->unk_0C(&gVBlankProcesses, self);
    return self;
}
