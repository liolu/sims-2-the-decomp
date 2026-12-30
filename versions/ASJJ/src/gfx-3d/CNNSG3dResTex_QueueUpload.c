/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void NNS_GfdRegisterNewVramTransferTask(s32, u32, u8 *, u32);

/* Queues the VRAM copies of the resource's textures, 4x4 compressed textures and palettes, then marks them as
 * loaded. */
void CNNSG3dResTex_QueueUpload(CNNSG3dResTex *self) {
    u8 *resTex;
    u32 byteSize;
    u32 texKey4x4;
    u32 dstAddr;
    u8 *indexData;

    resTex   = (u8 *) self->resTex;
    byteSize = *(u16 *) (resTex + 0xC) << 3;
    if (byteSize != 0) {
        NNS_GfdRegisterNewVramTransferTask(0, (*(s32 *) (resTex + 0x8) & 0xFFFF) * 8, resTex + *(s32 *) (resTex + 0x14),
                                           byteSize);
        resTex                   = (u8 *) self->resTex;
        *(u16 *) (resTex + 0x10) = *(u16 *) (resTex + 0x10) | 1;
    }
    resTex   = (u8 *) self->resTex;
    byteSize = *(u16 *) (resTex + 0x1C) << 3;
    if (byteSize != 0) {
        texKey4x4 = *(s32 *) (resTex + 0x18) & 0xFFFF;
        dstAddr   = texKey4x4 * 8;
        indexData = resTex + *(s32 *) (resTex + 0x28);
        NNS_GfdRegisterNewVramTransferTask(0, dstAddr, resTex + *(s32 *) (resTex + 0x24), byteSize);
        NNS_GfdRegisterNewVramTransferTask(0, ((0x1FFFF & dstAddr) >> 1) + 0x20000 + ((dstAddr & 0x40000) >> 2), indexData,
                                           byteSize >> 1);
        resTex                   = (u8 *) self->resTex;
        *(u16 *) (resTex + 0x20) = *(u16 *) (resTex + 0x20) | 1;
    }
    resTex   = (u8 *) self->resTex;
    byteSize = *(u16 *) (resTex + 0x30) << 3;
    if (byteSize == 0) {
        return;
    }
    NNS_GfdRegisterNewVramTransferTask(1, (*(s32 *) (resTex + 0x2C) & 0xFFFF) * 8, resTex + *(s32 *) (resTex + 0x38),
                                       byteSize);
    resTex                   = (u8 *) self->resTex;
    *(u16 *) (resTex + 0x32) = *(u16 *) (resTex + 0x32) | 1;
}
