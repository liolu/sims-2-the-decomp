/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_SendMessage(s32, u16, s32, M2C_UNK);

/* Sends message +0x2C with argument +0x30 to actor +0x28, then ends immediately. */
void CMessageController_Update(CMessageController *self) {
    CControllerManager_SendMessage(self->unk_28 + 0x128, self->unk_2C, self->unk_30, 2);
    self->finished = 1;
}
