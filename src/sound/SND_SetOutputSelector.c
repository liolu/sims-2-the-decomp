/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK PushCommand_impl(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);

/* Sound library: queues command 0x19 to select the sound output routing. */
void SND_SetOutputSelector(M2C_UNK leftOutput, M2C_UNK rightOutput, M2C_UNK channel1Out, s32 channel3Out) {
    PushCommand_impl(0x19, leftOutput, rightOutput, channel1Out, channel3Out);
}
