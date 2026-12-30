/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void Card_Read(u8 *, s32, u8 *);

/* Computes the 16-bit checksum of size bytes of the save at address address. */
u16 Card_ComputeChecksum(u8 *address, s32 size) {
    u8 buf[0x400];
    s32 wordsLeft;
    u16 sum;
    s32 blocks;
    s32 blocksLeft;
    u8 *readAddr;
    s32 blockWords;
    u16 *word;

    wordsLeft  = size;
    blocks     = (wordsLeft - 1) / 1024 + 1;
    readAddr   = address;
    wordsLeft  = wordsLeft >> 1;
    blocksLeft = blocks - 1;
    sum        = 0;
    if (blocks != 0) {
        do {
            Card_Read(readAddr, 0x400, buf);
            blockWords = 0x200;
            word       = (u16 *) buf;
            while (blockWords-- != 0 && wordsLeft-- != 0) {
                sum = (u16) (sum + *word++);
            }
            readAddr += 0x400;
        } while (blocksLeft-- != 0);
    }
    return (u16) (0 - sum);
}
