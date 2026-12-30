/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */

typedef unsigned int u32;
typedef unsigned char u8;
typedef int s32;
extern u32 FSi_GetPackedName(const char *name, s32 nameLen);

/* Library function (cartridge files): packs an archive name of up to 3 characters into a 32-bit value. */
u32 FSi_GetPackedName(const char *name, s32 nameLen) {
    u32 packed = 0;
    if (nameLen <= 3) {
        int i = 0;
        for (; i < nameLen; ++i) {
            u32 letter = (u32) (*(u8 *) (name + i));
            if (letter == 0) {
                break;
            }
            letter = (u32) (letter - 'A');
            if (letter <= (u32) ('Z' - 'A')) {
                letter = (u32) (letter + 'a');
            } else {
                letter = (u32) (letter + 'A');
            }
            packed |= (u32) (letter << (i * 8));
        }
    }
    return packed;
}
