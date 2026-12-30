/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* End of the render command stream: calls the user callback and sets the finished flag. */
void NNSi_G3dFuncSbc_RET(u8 *renderState) {
    void (*fn)(u8 *) = *(void (**)(u8 *))(renderState + 0x10);
    if (fn != 0) {
        fn(renderState);
    }
    *(u32 *) (renderState + 0x8) = *(u32 *) (renderState + 0x8) | 0x20;
}
