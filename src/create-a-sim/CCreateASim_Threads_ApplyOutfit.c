/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "globals.h"
#include "m2c.h"

M2C_UNK CCreateASim_SetSpecialOutfit(void *, M2C_UNK);
M2C_UNK CCreateASim_Threads_ApplyPiece(void *, s32);

/* Applies complete outfit outfit (two 6-byte pieces); two reserved entries per gender trigger special outfit 1 or
 * 2. */
void CCreateASim_Threads_ApplyOutfit(CCreateASim_Threads *self, s32 outfit) {
    s32 piece;
    u32 i;
    CCreateASim *menu;

    ((void *) menu) = M2C_FIELD(((void *) self), void **, 4);
    piece           = outfit;
    if (menu->gender == 0) {
        if ((u8 *) piece == &data_ov003_021502b4) {
            CCreateASim_SetSpecialOutfit(menu, 1);
            return;
        }
        if ((u8 *) piece == &data_ov003_021502c0) {
            CCreateASim_SetSpecialOutfit(menu, 2);
            return;
        }
        goto block_9;
    }
    if ((u8 *) piece == &data_ov003_0215023c) {
        CCreateASim_SetSpecialOutfit(menu, 1);
        return;
    }
    if ((u8 *) piece == &data_ov003_02150248) {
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
