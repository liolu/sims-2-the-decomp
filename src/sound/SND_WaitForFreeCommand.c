/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK RequestCommandProc();
s32 SND_CountWaitingCommand();
s32 SND_CountFreeCommand();
M2C_UNK SND_FlushCommand(M2C_UNK);
s32 SND_RecvCommandReply(M2C_UNK);

/* Sound library: waits until at least needed commands are free. */
void SND_WaitForFreeCommand(s32 needed) {
    s32 freeCount;

    freeCount = SND_CountFreeCommand();
    if (freeCount >= needed) {
        return;
    }
    if ((s32) (freeCount + SND_CountWaitingCommand()) >= needed) {
        do {

        } while (SND_RecvCommandReply(0) != 0);
        if (SND_CountFreeCommand() >= needed) {
            return;
        }
        goto block_8;
    }
    SND_FlushCommand(1);
block_8:
    RequestCommandProc();
    do {
        SND_RecvCommandReply(1);
    } while (SND_CountFreeCommand() < needed);
}
