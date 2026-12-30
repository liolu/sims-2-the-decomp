/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Sets up a paintable picture controller (type 0xF): copies the picture number (+0x10), an index into gPaintings
 * (0x302 bytes per picture). */
void CArtGalleryPaintingController_SetParams(s32 controller, s32 params) {
    ControllerParams_Copy(controller + 0x18, params);
    M2C_FIELD(controller, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
}
