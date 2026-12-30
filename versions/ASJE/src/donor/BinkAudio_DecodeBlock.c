/* compiler: 1.2/sp3  */
/* func_020df90c from sims-2-the/src/auto/func_020df90c.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef short s16;
typedef long s32;
typedef unsigned long u32;
extern s32 BinkAudio_DecodeTransform(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void __copy_mem(void *, s32, s32, s32);

/* Decodes a Bink audio block and cross-fades its start with the end of the previous block; returns the address and
 * size of the sound and the address of the next data. */
void BinkAudio_DecodeBlock(u8 *decoder, s32 *outPcm, s32 *outSize, s32 input, s32 *outNext) {
    s32 bytesRead;
    u32 i;
    u32 overlap;
    s16 *prevTail;
    s16 *pcm;

    bytesRead =
        BinkAudio_DecodeTransform(*(s32 *) (decoder + 0x0), *(s32 *) (decoder + 0x4), *(s32 *) (decoder + 0x10),
                                  *(s32 *) (decoder + 0x30), *(s32 *) (decoder + 0x24), *(s32 *) (decoder + 0x28),
                                  *(s32 *) (decoder + 0x14), input, *(s32 *) (decoder + 0x1c), *(s32 *) (decoder + 0x20));
    if (*(s32 *) (decoder + 0x18) != 0) {
        *(s32 *) (decoder + 0x18) = 0;
    } else {
        overlap = *(u32 *) (decoder + 0xc) >> 1;
        for (i = 0; i < overlap; i++) {
            prevTail = *(s16 **) (decoder + 0x2c);
            pcm      = *(s16 **) (decoder + 0x14);
            pcm[i]   = (s16) ((u32) (prevTail[i] * (overlap - i) + pcm[i] * i) / overlap);
        }
    }
    __copy_mem(*(void **) (decoder + 0x2c), *(s32 *) (decoder + 0x14) + (*(s32 *) (decoder + 0x8) - *(s32 *) (decoder + 0xc)),
               *(s32 *) (decoder + 0xc), *(s32 *) (decoder + 0x14));
    if (outSize != 0) {
        *outSize = *(s32 *) (decoder + 0x8) - *(s32 *) (decoder + 0xc);
    }
    if (outPcm != 0) {
        *outPcm = *(s32 *) (decoder + 0x14);
    }
    if (outNext != 0) {
        *outNext = input + bytesRead;
    }
}
