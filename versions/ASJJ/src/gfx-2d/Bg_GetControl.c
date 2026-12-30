#include "m2c.h"
extern M2C_UNK data_02138f20;
extern s32 gScreen;

/* Returns the copy of the BGxCNT control register of layer layer. */
s16 Bg_GetControl(s32 layer) {
    u8 *screenLayers;
    screenLayers = (u8 *) &data_02138f20 + (gScreen * 0x1D8);
    return *(s16 *) (screenLayers + (layer * 0x74));
}
