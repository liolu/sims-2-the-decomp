/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func020940DCState {
    u8 unk_000[0x300];
    u8 unk_300;
} Func020940DCState;

typedef struct Func020940DCObj {
    u8 unk_00[0x24];
    Func020940DCState *unk_24;
} Func020940DCObj;

typedef struct Func020940DCEntry {
    u8 unk_00[0x12];
} Func020940DCEntry;

/* Returns the painting definition in gPaintingDefinitions: blank canvas, or the quality read from bits 3 and up of
 * the painting flag at +0x300. */
M2C_UNK *CInteractablePainting_GetDefinition(void *self) {
    Func020940DCObj *painting = self;
    u8 flags;

    flags = painting->unk_24->unk_300;
    if (!(flags & 1)) {
        return &gPaintingDefinitions;
    }
    return (M2C_UNK *) ((Func020940DCEntry *) &gPaintingDefinitions + ((flags >> 3) + 1));
}
