/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0207202cObj {
    u8 unk_00[0x1C];
    u8 unk_1C;
} Func0207202cObj;

M2C_UNK Bg_ClearLayerWithTile(M2C_UNK, M2C_UNK);

/* Immediately clears the message banner of layer 1 if it is visible (+0x1C). */
void CHudDisplay_HideNotification(void *self) {
    Func0207202cObj *obj = self;

    if (obj->unk_1C == 0) {
        return;
    }
    Bg_ClearLayerWithTile(1, 0x30);
    obj->unk_1C = 0;
}
