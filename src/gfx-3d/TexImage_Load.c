/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

void *RomBin_GetUnpacked(s16);
M2C_UNK TexImage_SetHeightCode(void *, u16);
M2C_UNK TexImage_SetWidthCode(void *, u16);

/* Loads a texture image with a header (width, height, format, then pixels at +0xC), computes its size and returns
 * 1 on success. */
s32 TexImage_Load(TexImage *arg0, s16 fileId) {
    u8 fmt;
    void *fileData;

    fileData = RomBin_GetUnpacked(fileId);
    if (fileData != NULL) {
        arg0->fileId = fileId;
        arg0->width  = (u16) M2C_FIELD(fileData, u16 *, 0);
        TexImage_SetWidthCode(arg0, M2C_FIELD(fileData, u16 *, 0));
        arg0->height = (u16) M2C_FIELD(fileData, u16 *, 2);
        TexImage_SetHeightCode(arg0, M2C_FIELD(fileData, u16 *, 2));
        arg0->format   = (u8) M2C_FIELD(fileData, s32 *, 4);
        arg0->unk_1B   = 1;
        arg0->unk_1E   = 0;
        arg0->unk_1F   = 0;
        arg0->byteSize = (u32) (M2C_FIELD(fileData, u16 *, 0) * M2C_FIELD(fileData, u16 *, 2));
        fmt            = arg0->format;
        if (fmt == 3) {
            arg0->byteSize = (u32) (arg0->byteSize >> 1);
        } else if (fmt == 2) {
            arg0->byteSize = (u32) (arg0->byteSize >> 2);
        }
        arg0->pixels = fileData;
        arg0->pixels = (void *) (arg0->pixels + 0xC);
        arg0->loaded = 1;
        return 1;
    }
    return 0;
}
