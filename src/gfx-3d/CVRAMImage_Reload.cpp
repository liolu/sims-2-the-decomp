/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern "C" s32 NNS_GfdRegisterNewVramTransferTask(s32, s32, s32, s32);

/* Queues again the copy of the source image's (+0x14) palette and pixels to the already reserved video addresses. */
extern "C" s32 CVRAMImage_Reload(CVRAMImage *self) {
    u8 *o;
    s32 plttSize, texSize;
    o = self->source;
    if (o != NULL) {
        plttSize = *(u16 *) (o + 8);
        if (plttSize != 0) {
            NNS_GfdRegisterNewVramTransferTask(1, (self->plttKey & 0xffff) << 3, *(s32 *) (o + 4), plttSize);
        }
        o       = self->source;
        texSize = *(s32 *) (o + 0x10);
        if (texSize != 0) {
            NNS_GfdRegisterNewVramTransferTask(0, (self->texKey & 0xffff) << 3, *(s32 *) (o + 0), texSize);
        }
    }
    return 1;
}
