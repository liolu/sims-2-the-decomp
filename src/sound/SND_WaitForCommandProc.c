/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void RequestCommandProc(void);
M2C_UNK SND_IsFinishedCommandTag(M2C_UNK);
M2C_UNK SND_RecvCommandReply(M2C_UNK);

/* Sound library: waits until the command list with tag tag has been processed. */
void SND_WaitForCommandProc(s32 tag) {
    if (SND_IsFinishedCommandTag(tag) != 0) {
        return;
    }
    do {

    } while (SND_RecvCommandReply(0) != 0);
    if (SND_IsFinishedCommandTag(tag) != 0) {
        return;
    }
    RequestCommandProc();
    if (SND_IsFinishedCommandTag(tag) != 0) {
        return;
    }
    do {
        SND_RecvCommandReply(1);
    } while (SND_IsFinishedCommandTag(tag) == 0);
}
