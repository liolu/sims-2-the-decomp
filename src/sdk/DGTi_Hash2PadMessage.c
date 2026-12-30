/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* Sha1_AppendLengthPadding from https://github.com/sturmds/advance-wars-dual-strike-decomp
 * src/sdk/svc/sha1_append_length_padding.c (license: CC0-1.0), reused by tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct SVCSHA1Context {
    u32 state[5];
    u32 bitsLow;
    u32 bitsHigh;
    u32 used;
    u8 block[64];
    u32 finished;
    u32 error;
} SVCSHA1Context;
extern void DGTi_Hash2ProcessMessageBlock(SVCSHA1Context *context);

/* Library function: pads the last block of the SHA-1 message. */
void DGTi_Hash2PadMessage(SVCSHA1Context *context) {
    if ((int) context->used > 55) {
        context->block[context->used++] = 0x80;
        while ((int) context->used < 64) {
            context->block[context->used++] = 0;
        }
        DGTi_Hash2ProcessMessageBlock(context);
        while ((int) context->used < 56) {
            context->block[context->used++] = 0;
        }
    } else {
        context->block[context->used++] = 0x80;
        while ((int) context->used < 56) {
            context->block[context->used++] = 0;
        }
    }
    context->block[56] = context->bitsHigh >> 24;
    context->block[57] = context->bitsHigh >> 16;
    context->block[58] = context->bitsHigh >> 8;
    context->block[59] = context->bitsHigh;
    context->block[60] = context->bitsLow >> 24;
    context->block[61] = context->bitsLow >> 16;
    context->block[62] = context->bitsLow >> 8;
    context->block[63] = context->bitsLow;
    DGTi_Hash2ProcessMessageBlock(context);
}
