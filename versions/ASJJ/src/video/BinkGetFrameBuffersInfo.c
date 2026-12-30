/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"
typedef struct {
    s32 w[12];
} Blk48;

/* Fills the description of a video's Y, Cr, Cb and alpha planes (sizes rounded up to 8, one or two frame buffers
 * depending on the type) before they are allocated. */
void BinkGetFrameBuffersInfo(void *bink, void *frameBuffers) {
    s32 r3;

    *(s32 *) ((u8 *) frameBuffers + 0x14) = 0;
    r3                                    = 1;
    *(s32 *) ((u8 *) frameBuffers + 4)    = (*(s32 *) ((u8 *) bink + 0x23C) + 7) & ~7;
    *(s32 *) ((u8 *) frameBuffers + 8)    = (*(s32 *) ((u8 *) bink + 0x240) + 7) & ~7;
    *(s32 *) ((u8 *) frameBuffers + 0xC)  = ((((u32) (*(s32 *) ((u8 *) bink + 0x23C) + 1)) >> 1) + 7) & ~7;
    *(s32 *) ((u8 *) frameBuffers + 0x10) = ((((u32) (*(s32 *) ((u8 *) bink + 0x240) + 1)) >> 1) + 7) & ~7;
    *(s32 *) ((u8 *) frameBuffers + 0x18) = 1;
    *(s32 *) ((u8 *) frameBuffers + 0x24) = 1;
    *(s32 *) ((u8 *) frameBuffers + 0x30) = 1;
    if (!(*(s32 *) ((u8 *) bink + 0x20) & 0x100000)) {
        r3 = 0;
    }
    *(s32 *) ((u8 *) frameBuffers + 0x3C) = r3;
    *(s32 *) ((u8 *) frameBuffers + 0x1C) = 0;
    *(s32 *) ((u8 *) frameBuffers + 0x28) = 0;
    *(s32 *) ((u8 *) frameBuffers + 0x34) = 0;
    *(s32 *) ((u8 *) frameBuffers + 0x40) = 0;
    *(s32 *) ((u8 *) frameBuffers + 0x20) = 0;
    *(s32 *) ((u8 *) frameBuffers + 0x2C) = 0;
    *(s32 *) ((u8 *) frameBuffers + 0x38) = 0;
    *(s32 *) ((u8 *) frameBuffers + 0x44) = 0;
    if (*(s32 *) ((u8 *) bink + 0x380) != 0) {
        *(s32 *) frameBuffers = 1;
        return;
    }
    *(s32 *) frameBuffers                   = 2;
    *(Blk48 *) ((u8 *) frameBuffers + 0x48) = *(Blk48 *) ((u8 *) frameBuffers + 0x18);
}
