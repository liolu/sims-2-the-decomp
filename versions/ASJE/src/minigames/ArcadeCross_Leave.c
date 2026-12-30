/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_DeleteArray(s32);
M2C_UNK Mem_Delete(s32);
extern s32 data_0213e588;
extern s32 data_0213e584;

/* Quits arcade mode 9, which only shows two crosses: frees its state and image. */
void ArcadeCross_Leave(void) {
    Mem_Delete(data_0213e588);
    data_0213e588 = 0;
    Mem_DeleteArray(data_0213e584);
    data_0213e584 = 0;
}
