/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "globals.h"
#include "m2c.h"
s32 Random_GetUpTo(M2C_UNK);
M2C_UNK ModelRes_SetImage(s32, M2C_UNK *);
M2C_UNK TexImage_LoadPalette(M2C_UNK *, u16);
M2C_UNK TexImage_Dtor(M2C_UNK *);
M2C_UNK TexImage_Ctor(M2C_UNK *, u16);

/* Loads the bubble's image and palette from its type (+4) and number (+6); type 1 alternates two images, 0x44 in
 * type 2 = random. */
void Bubble_LoadImage(Bubble *bubble) {
    M2C_UNK texImage[8];
    u16 imageId;
    u32 bubbleType;
    void *imageEntry;
    imageEntry = NULL;
    bubbleType = (u32) (bubble->flags << 0x1B) >> 0x1C;
    switch (bubbleType) {
        default:
            break;
        case 0:
            imageEntry = (M2C_UNK *) ((s8 *) &data_02122800 + (bubble->imageNum * 4));
            break;
        case 1:
            if ((u32) bubble->blinkTimer <= 8U) {
                imageEntry = (M2C_UNK *) ((s8 *) &data_021227ec + (bubble->imageNum * 4));
            } else {
                imageEntry = (M2C_UNK *) ((s8 *) &data_021227d8 + (bubble->imageNum * 4));
            }
            break;
        case 2:
            imageId = bubble->imageNum;
            if (imageId != 0x44) {
                imageEntry = (M2C_UNK *) ((s8 *) &data_0212281c + (imageId * 4));
            } else {
                imageEntry = (M2C_UNK *) ((s8 *) &data_0212281c + (Random_GetUpTo(0x43) * 4));
            }
            break;
        case 4:
            imageEntry = (M2C_UNK *) ((s8 *) &data_021227c4 + (bubble->imageNum * 4));
            break;
    }
    if (imageEntry == NULL) {
        return;
    }
    TexImage_Ctor(texImage, M2C_FIELD(imageEntry, u16 *, 0));
    TexImage_LoadPalette(texImage, M2C_FIELD(imageEntry, u16 *, 2));
    ModelRes_SetImage((s32) bubble->model + 0x1A4, texImage);
    TexImage_Dtor(texImage);
}
