/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad[8];
    s16 f8;
} S14;

typedef struct {
    u8 pad[0x44c0];
    s32 v;
} Big;

extern S14 gFurnaceDefinition;
extern Big *gState;

/* Returns gFurnaceDefinition after setting its name from the rods present: text 0x7A8 + State+0x44C0 (0 to 6). */
S14 *CInteractableFurnace_GetDefinition(void) {
    gFurnaceDefinition.f8 = gState->v + 0x7A8;
    return &gFurnaceDefinition;
}
