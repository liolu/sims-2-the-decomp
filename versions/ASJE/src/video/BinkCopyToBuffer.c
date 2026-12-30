#include "m2c.h"

void BinkCopyToBufferRect(s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Copies the whole decoded frame to a buffer: buffer = destination, pitch = pitch in bytes, bufHeight = bufHeight,
 * destX and destY = destY, flags = format (9 = RGB555). */
void BinkCopyToBuffer(s32 *bink, s32 buffer, s32 pitch, s32 bufHeight, s32 destX, s32 destY, s32 flags) {
    BinkCopyToBufferRect(bink, buffer, pitch, bufHeight, destX, destY, 0, 0, bink[0], bink[1], flags);
}
