#include "m2c.h"

M2C_UNK CControllerManager_SendMessage(s32, M2C_UNK, M2C_UNK, s32);

/* Sends a message and its argument to all the actor's controllers through the link at +0x128 (flags OR-ed with 3). */
void Actor_SendMessage(s32 actorAddr, M2C_UNK arg1, M2C_UNK messageArg, s32 sendFlags) {
    CControllerManager_SendMessage(actorAddr + 0x128, arg1, messageArg, sendFlags | 3);
}
