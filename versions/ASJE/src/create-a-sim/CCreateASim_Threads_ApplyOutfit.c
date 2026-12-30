/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CCreateASim_SetSpecialOutfit(void *, M2C_UNK);
M2C_UNK CCreateASim_Threads_ApplyPiece(void *, s32);
extern u8 data_ov003_021500fc;
extern u8 data_ov003_02150108;
extern u8 data_ov003_02150174;
extern u8 data_ov003_02150180;

/* Applies complete outfit outfit (two 6-byte pieces); two reserved entries per gender trigger special outfit 1 or
 * 2. */
void CCreateASim_Threads_ApplyOutfit(CCreateASim_Threads *self, s32 outfit) {
    s32 piece;
    u32 i;
    CCreateASim *menu;

    ((void *) menu) = M2C_FIELD(((void *) self), void **, 4);
    piece           = outfit;
    if (menu->gender == 0) {
        if ((u8 *) piece == &data_ov003_02150174) {
            CCreateASim_SetSpecialOutfit(menu, 1);
            return;
        }
        if ((u8 *) piece == &data_ov003_02150180) {
            CCreateASim_SetSpecialOutfit(menu, 2);
            return;
        }
        goto block_9;
    }
    if ((u8 *) piece == &data_ov003_021500fc) {
        CCreateASim_SetSpecialOutfit(menu, 1);
        return;
    }
    if ((u8 *) piece == &data_ov003_02150108) {
        CCreateASim_SetSpecialOutfit(menu, 2);
        return;
    }
block_9:
    i = 0;
    do {
        CCreateASim_Threads_ApplyPiece(self, piece);
        i += 1;
        piece += 6;
    } while (i < 2U);
}
