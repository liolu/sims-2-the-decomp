/* compiler: 1.2/sp2p3  */
#include "m2c.h"

u8 Card_IsLastAccessOk();
M2C_UNK Card_WriteAsync(s32, s32, s32, M2C_UNK (*)(M2C_UNK), s32);
M2C_UNK Mem_DeleteArray(s32);
extern void *gCardPages;
extern M2C_UNK gCardWriteTail;

/* Callback after the start of a page is written: writes the rest (gCardWriteTail) if any, else calls the final
 * callback. */
void Card_OnFirstBlockWritten(s32 userArg) {
    M2C_FIELD(gCardPages, u8 *, 4) = Card_IsLastAccessOk();
    Mem_DeleteArray(M2C_FIELD(&gCardWriteTail, s32 *, 0));
    if ((M2C_FIELD(gCardPages, u8 *, 4) != 0) && ((s32) M2C_FIELD(&gCardWriteTail, s32 *, 8) > 0)) {
        Card_WriteAsync(M2C_FIELD(&gCardWriteTail, s32 *, 4), M2C_FIELD(&gCardWriteTail, s32 *, 8),
                        M2C_FIELD(&gCardWriteTail, s32 *, 0xC), M2C_FIELD(&gCardWriteTail, M2C_UNK(**)(M2C_UNK), 0x10),
                        userArg);
        return;
    }
    M2C_FIELD(&gCardWriteTail, M2C_UNK(**)(M2C_UNK), 0x10)(0);
}
