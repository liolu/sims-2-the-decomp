/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

M2C_UNK OS_DisableInterrupts(void);
void OS_RestoreInterrupts(M2C_UNK);

extern s32 data_02145eac;
extern s32 data_02145eb0;
extern s32 data_02145ec8;

/* Sound library: returns the tag that the current command list will get. */
s32 SND_GetCurrentCommandTag(void) {
    s32 irqState;
    s32 tag;

    irqState = OS_DisableInterrupts();
    if (data_02145eb0 == 0) {
        tag = data_02145eac;
    } else {
        tag = data_02145ec8;
    }
    OS_RestoreInterrupts(irqState);
    return tag;
}
