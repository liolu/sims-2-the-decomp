/* compiler: 1.2/sp2p3  */
#include "m2c.h"

/* Records the worn outfit type outfitType at +6 (the old one goes to +7) and, for type 2, the special outfit
 * specialOutfit at +8; does not change the appearance. */
void Clothing_SetCurrentType(void *wardrobe, u8 outfitType, u8 specialOutfit) {
    M2C_FIELD(wardrobe, u8 *, 7) = (u8) M2C_FIELD(wardrobe, u8 *, 6);
    M2C_FIELD(wardrobe, u8 *, 9) = (u8) M2C_FIELD(wardrobe, u8 *, 8);
    M2C_FIELD(wardrobe, u8 *, 6) = outfitType;
    if ((M2C_FIELD(wardrobe, u8 *, 8) != 0) && (M2C_FIELD(wardrobe, u8 *, 6) != 2)) {
        M2C_FIELD(wardrobe, u8 *, 8) = 0U;
    }
    if (M2C_FIELD(wardrobe, u8 *, 6) == 2) {
        M2C_FIELD(wardrobe, u8 *, 8) = specialOutfit;
    }
}
