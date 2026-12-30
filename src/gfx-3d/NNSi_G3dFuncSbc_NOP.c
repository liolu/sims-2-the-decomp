/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Empty render command: calls the user callback if any and advances by one byte. */
void NNSi_G3dFuncSbc_NOP(u8 *renderState) {
    void (*fn)(u8 *) = *(void (**)(u8 *))(renderState + 0xc);
    if (fn != 0) {
        fn(renderState);
    }
    *(s32 *) renderState = *(s32 *) renderState + 1;
}
