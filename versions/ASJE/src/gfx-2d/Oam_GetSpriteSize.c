#include "globals.h"
#include "m2c.h"

typedef struct Func0203A6D4Out {
    u8 unk_00;
    u8 unk_01;
} Func0203A6D4Out;

/* Gives the pixel size of a hardware sprite: shape = shape, size = size, outSize receives width then height (table
 * gSpriteSizes). */
void Oam_GetSpriteSize(s32 shape, s32 size, Func0203A6D4Out *outSize) {
    outSize->unk_00 = *((u8 *) ((s8 *) &gSpriteSizes + (shape * 0x10)) + (size * 4));
    outSize->unk_01 = *((u8 *) ((s8 *) &data_0211e385 + (shape * 0x10)) + (size * 4));
}
