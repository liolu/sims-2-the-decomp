/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gWardrobe;
extern u8 data_ov003_0214fca4;
extern u8 data_ov003_0214fcac;
extern u8 data_ov003_0214fcb4;
extern u8 data_ov003_0214fcbc;
extern u8 data_ov003_0214fcc4;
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
            pieceTable = *(u8 **) ((u8 *) &data_ov003_0214fca4 + sex * 0x30);
            piece      = pieceTable + outfitIndex * 6;
            CCreateASim_Threads_DecodePiece(sex, piece, look);
            return;
        case 2:
            pieceTable = *(u8 **) ((u8 *) &data_ov003_0214fcac + sex * 0x30);
            piece      = pieceTable + outfitIndex * 12;
            CCreateASim_Threads_DecodePiece(sex, piece, look);
            CCreateASim_Threads_DecodePiece(sex, piece + 6, look);
            return;
        case 3:
            pieceTable = *(u8 **) ((u8 *) &data_ov003_0214fcb4 + sex * 0x30);
            piece      = pieceTable + outfitIndex * 12;
            CCreateASim_Threads_DecodePiece(sex, piece, look);
            CCreateASim_Threads_DecodePiece(sex, piece + 6, look);
            return;
        case 4:
            pieceTable = *(u8 **) ((u8 *) &data_ov003_0214fcbc + sex * 0x30);
            piece      = pieceTable + outfitIndex * 12;
            CCreateASim_Threads_DecodePiece(sex, piece, look);
            CCreateASim_Threads_DecodePiece(sex, piece + 6, look);
            return;
        case 5:
            pieceTable = *(u8 **) ((u8 *) &data_ov003_0214fcc4 + sex * 0x30);
            piece      = pieceTable + outfitIndex * 12;
            CCreateASim_Threads_DecodePiece(sex, piece, look);
            CCreateASim_Threads_DecodePiece(sex, piece + 6, look);
            return;
        default:
            return;
    }
}
