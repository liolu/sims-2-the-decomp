/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK TexPalette_SetData(s32 *, s32, M2C_UNK);
M2C_UNK TexImage_LoadRaw(s32 *, M2C_UNK, s32, M2C_UNK, s32, s32);

/* Loads raw file file as an w x arg3 pixel image of format fmt; its first 0x200 bytes are the palette. Used for
 * character skins. */
s32 TexImage_LoadRawWithPalette(s32 *arg0, M2C_UNK file, M2C_UNK w, s32 arg3, s32 fmt) {
    TexImage_LoadRaw(arg0, file, 0xFFFF, w, arg3, fmt);
    TexPalette_SetData((s32 *) ((u8 *) arg0 + 4), *arg0, 0x200);
    *arg0 += 0x200;
    return 1;
}
