/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gWardrobe;
extern u8 data_ov003_02150184;
extern u8 data_ov003_0215018c;
extern u8 data_ov003_02150194;
extern u8 data_ov003_0215019c;
extern u8 data_ov003_021501a4;
void CCreateASim_Threads_DecodePiece(s32 a, u8 *b, s32 c);

/* Writes into the look look the outfit number outfitIndex of category category (0 top, 1 bottom, 2 to 5 full
 * outfits) for sex sex, taken from gWardrobe. */
void CCreateASim_Threads_GetOutfitLook(s32 sex, s32 category, s32 outfitIndex, s32 look) {
    u8 *piece;
    u8 *pieceTable;

    switch (category) {
        case 0:
            pieceTable = *(u8 **) ((u8 *) &gWardrobe + sex * 0x30);
            piece      = pieceTable + outfitIndex * 6;
            CCreateASim_Threads_DecodePiece(sex, piece, look);
            return;
        case 1:
            pieceTable = *(u8 **) ((u8 *) &data_ov003_02150184 + sex * 0x30);
            piece      = pieceTable + outfitIndex * 6;
            CCreateASim_Threads_DecodePiece(sex, piece, look);
            return;
        case 2:
            pieceTable = *(u8 **) ((u8 *) &data_ov003_0215018c + sex * 0x30);
            piece      = pieceTable + outfitIndex * 12;
            CCreateASim_Threads_DecodePiece(sex, piece, look);
            CCreateASim_Threads_DecodePiece(sex, piece + 6, look);
            return;
        case 3:
            pieceTable = *(u8 **) ((u8 *) &data_ov003_02150194 + sex * 0x30);
            piece      = pieceTable + outfitIndex * 12;
            CCreateASim_Threads_DecodePiece(sex, piece, look);
            CCreateASim_Threads_DecodePiece(sex, piece + 6, look);
            return;
        case 4:
            pieceTable = *(u8 **) ((u8 *) &data_ov003_0215019c + sex * 0x30);
            piece      = pieceTable + outfitIndex * 12;
            CCreateASim_Threads_DecodePiece(sex, piece, look);
            CCreateASim_Threads_DecodePiece(sex, piece + 6, look);
            return;
        case 5:
            pieceTable = *(u8 **) ((u8 *) &data_ov003_021501a4 + sex * 0x30);
            piece      = pieceTable + outfitIndex * 12;
            CCreateASim_Threads_DecodePiece(sex, piece, look);
            CCreateASim_Threads_DecodePiece(sex, piece + 6, look);
            return;
        default:
            return;
    }
}
