/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 RomBin_GetUnpacked(void *);
void TexImage_SetWidthCode(void *, s32);
void TexImage_SetHeightCode(void *, s32);
s32 TexPalette_Load(void *, s32);

/* Loads raw pixels from pixelFile pixelFile and a separate palette paletteFile (0xFFFF = none); w and arg4 are the
 * dimensions, fmt the DS texture format. */
u8 TexImage_LoadRaw(void *image, void *pixelFile, s32 paletteFile, s32 w, s32 arg4, s32 fmt) {
    s32 fileData;
    u16 dim;
    s32 area;

    fileData = RomBin_GetUnpacked(pixelFile);
    if (fileData != 0) {
        dim                          = (u16) w;
        ((TexImage *) image)->loaded = 1;
        ((TexImage *) image)->width  = dim;
        TexImage_SetWidthCode(image, dim);
        dim                          = (u16) arg4;
        ((TexImage *) image)->height = dim;
        TexImage_SetHeightCode(image, dim);
        area                           = w * arg4;
        ((TexImage *) image)->format   = (u8) fmt;
        ((TexImage *) image)->unk_1B   = 1;
        ((TexImage *) image)->unk_1E   = 0;
        ((TexImage *) image)->unk_1F   = 0;
        ((TexImage *) image)->byteSize = area;
        if (((TexImage *) image)->format == 3) {
            ((TexImage *) image)->byteSize >>= 1;
        } else if (((TexImage *) image)->format == 2) {
            ((TexImage *) image)->byteSize >>= 2;
        }
        *(s32 *) image = fileData;
        if (paletteFile != 0xFFFF) {
            ((TexImage *) image)->loaded = (u8) TexPalette_Load((u8 *) image + 4, paletteFile);
        }
        return ((TexImage *) image)->loaded;
    }
    return 0;
}
