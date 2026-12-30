/* compiler: 1.2/sp2p3  */
/* func_020d81c4 from sims-2-the/src/auto/func_020d81c4.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef long s32;
typedef unsigned long u32;
extern u8 gSinTable;

/* Computes the five coefficients of filter filter from its type (3 low-pass, 4 high-pass, 5 band-pass, 6
 * band-stop), frequency and quality. */
void SoundFilter_ComputeCoefs(u8 *filter) {
    u32 dd;
    s32 alpha, sine, idx;
    s32 cosine, a0, a2, a1, b2, b0, quality, b1;
    u16 *coefs;

    coefs   = (u16 *) (filter + 0xC);
    dd      = ((u32) (*(u16 *) (filter + 6) << 0xF)) / *(u32 *) (filter + 8);
    idx     = (((s32) ((dd * 2) & 0xFFFF)) >> 4) * 2;
    cosine  = *(s16 *) ((u8 *) &gSinTable + ((idx + 1) << 1)) * 4;
    sine    = *(s16 *) ((u8 *) &gSinTable + (idx << 1)) * 4;
    quality = filter[4];
    alpha   = sine / quality;

    switch (filter[0]) {
        case 3:
            b1 = 0x4000 - cosine;
            b0 = b1 >> 1;
            b2 = b0;
            a0 = alpha + 0x4000;
            a1 = 0 - (cosine * 2);
            a2 = 0x4000 - alpha;
            break;
        case 4:
            b0 = (cosine + 0x4000) >> 1;
            b2 = b0;
            b1 = 0 - (cosine + 0x4000);
            a0 = alpha + 0x4000;
            a1 = 0 - (cosine * 2);
            a2 = 0x4000 - alpha;
            break;
        case 5:
            b0 = quality * alpha;
            b2 = (0 - quality) * alpha;
            a0 = alpha + 0x4000;
            a1 = 0 - (cosine * 2);
            a2 = 0x4000 - alpha;
            b1 = 0;
            break;
        case 6:
            b1 = 0 - (cosine * 2);
            b0 = 0x4000;
            b2 = 0x4000;
            a1 = b1;
            a0 = alpha + 0x4000;
            a2 = 0x4000 - alpha;
            break;
        default:
            break;
    }

    coefs[0] = (s16) ((b0 << 0xE) / a0);
    coefs[1] = (s16) ((b1 << 0xE) / a0);
    coefs[2] = (s16) ((b2 << 0xE) / a0);
    coefs[3] = (s16) (((0 - a1) << 0xE) / a0);
    coefs[4] = (s16) (((0 - a2) << 0xE) / a0);
}
