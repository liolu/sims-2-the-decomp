/* compiler: 1.2/sp2p3  */
#include "m2c.h"

void *RomBin_Load(u16);
extern M2C_UNK data_0211e27c;
extern M2C_UNK data_0213d8a8;

/* Loads font font (variant variant) from rom.bin: first and last character, height, offset, width and image
 * tables; then counts one more user. */
void Font_Load(s32 font, s32 variant) {
    s32 entry;
    void *fileData;

    entry = (variant * 0x20) + ((font * 0x40) + (s32) &data_0213d8a8);
    if ((u32) M2C_FIELD(entry, u16 *, 2) >= 2U) {
        return;
    }
    fileData = RomBin_Load(M2C_FIELD(entry, u16 *, 0));
    if (M2C_FIELD(entry, u16 *, 2) == 0) {
        M2C_FIELD(entry, void **, 4) = fileData;
        M2C_FIELD(entry, u16 *, 0xA) = (u16) M2C_FIELD(fileData, u16 *, 0);
        M2C_FIELD(entry, u16 *, 0xC) = (u16) M2C_FIELD(fileData, u16 *, 2);
        M2C_FIELD(entry, u8 *, 8)    = (u8) M2C_FIELD(fileData, u8 *, 4);
        M2C_FIELD(entry, s8 *, 0xE)  = (s8) * ((M2C_UNK *) ((s8 *) &data_0211e27c + (font * 8)));
        M2C_FIELD(entry, void **, 0x10) =
            (void *) (fileData + (M2C_FIELD(fileData, u8 *, 7) + (M2C_FIELD(fileData, u8 *, 6) << 8)));
        M2C_FIELD(entry, void **, 0x14) =
            (void *) (fileData + (M2C_FIELD(fileData, u8 *, 0xB) + (M2C_FIELD(fileData, u8 *, 0xA) << 8)));
        M2C_FIELD(entry, void **, 0x1C) =
            (void *) (fileData + (M2C_FIELD(fileData, u8 *, 0xF) + (M2C_FIELD(fileData, u8 *, 0xE) << 8)));
        M2C_FIELD(entry, void **, 0x18) =
            (void *) (fileData + (M2C_FIELD(fileData, u8 *, 9) + (M2C_FIELD(fileData, u8 *, 8) << 8)));
    }
    M2C_FIELD(entry, u16 *, 2) = (u16) (M2C_FIELD(entry, u16 *, 2) + 1);
}
