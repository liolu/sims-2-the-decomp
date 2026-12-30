/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    s32 w0, w1, w2, w3;
} Quad;
typedef struct {
    u8 a, b;
} P2;

/* Copies a 0x24-byte phone message from source to dest: date, 4 parameters, kinds, text +0x18, NPC +0x1C, flags,
 * voice +0x20. */
void *PhoneMessage_Assign(u8 *dest, u8 *source) {
    u8 *dstArgs;
    u8 *srcArgs;
    *(s32 *) dest          = *(s32 *) source;
    srcArgs                = source + 4;
    dstArgs                = dest + 4;
    *(Quad *) (dstArgs)    = *(Quad *) (srcArgs);
    *(P2 *) (dest + 0x14)  = *(P2 *) (source + 0x14);
    *(P2 *) (dest + 0x16)  = *(P2 *) (source + 0x16);
    *(s32 *) (dest + 0x18) = *(s32 *) (source + 0x18);
    *(u16 *) (dest + 0x1C) = *(u16 *) (source + 0x1C);
    *(u8 *) (dest + 0x1E)  = *(u8 *) (source + 0x1E);
    *(u8 *) (dest + 0x1F)  = *(u8 *) (source + 0x1F);
    *(s32 *) (dest + 0x20) = *(s32 *) (source + 0x20);
    return dest;
}
