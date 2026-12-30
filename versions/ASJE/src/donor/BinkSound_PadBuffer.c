/* compiler: 1.2/sp2p3 -nointerworking */
/* func_020de6a4 from sims-2-the/src/auto/func_020de6a4.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;
typedef unsigned long u32;
typedef s32 M2C_UNK;
extern M2C_UNK memset(u32, M2C_UNK, s32);

/* Adds silence to wantedBytes track buffer to reach the wanted lead (+0x4C) when sound restarts. Returns the added
 * duration in milliseconds. */
u32 BinkSound_PadBuffer(void *track) {
    u8 *bytes       = (u8 *) track;
    u32 wantedBytes = *(u32 *) (bytes + 0x4c);
    u32 buffered    = *(u32 *) (bytes + 0x40);
    u32 padBytes;
    u32 padMs;
    u32 bufferStart;
    u32 readPos;
    if (buffered < wantedBytes) {
        padBytes = wantedBytes - buffered;
        padMs    = (padBytes * 1000) / ((*(u32 *) (bytes + 0x78) * (*(u32 *) (bytes + 0x70) * *(u32 *) (bytes + 0x74))) >> 3);
        *(u32 *) (bytes + 0x38) = *(u32 *) (bytes + 0x38) - padBytes;
        bufferStart             = *(u32 *) (bytes + 0x2c);
        readPos                 = *(u32 *) (bytes + 0x38);
        if (readPos < bufferStart) {
            u32 underflow = bufferStart - readPos;
            *(u32 *) (bytes + 0x38) += *(u32 *) (bytes + 0x28);
            memset(*(u32 *) (bytes + 0x2c), 0, padBytes - underflow);
            memset(*(u32 *) (bytes + 0x38), 0, underflow);
        } else {
            memset(readPos, 0, padBytes);
        }
        *(u32 *) (bytes + 0x40) = *(u32 *) (bytes + 0x40) + padBytes;
        return padMs;
    }
    return 0;
}
