/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void *Sound_Play(s32);

/* Start of a depth slider drag: plays sound 0x154 and keeps its id at +0xAC. */
void CSliderDepth_OnTouchStart(CSliderDepth *self) {
    *(void **) (((u8 *) self) + 0xac) = Sound_Play(0x154);
}
