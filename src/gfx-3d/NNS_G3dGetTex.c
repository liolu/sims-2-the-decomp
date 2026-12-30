#include "m2c.h"

typedef struct Func020f0e9cHeader {
    u32 signature;
    u16 byteOrder;
    u16 version;
    u32 fileSize;
    u16 headerSize;
    u16 dataBlocks;
} Func020f0e9cHeader;

typedef struct Func020f0e9cBlocks {
    s32 offset[2];
} Func020f0e9cBlocks;

/* Returns the texture block of model file file, or NULL if it has none. */
void *NNS_G3dGetTex(void *file) {
    Func020f0e9cHeader *header = file;
    Func020f0e9cBlocks *offsets;

    offsets = (Func020f0e9cBlocks *) ((u8 *) header + header->headerSize);
    if (header->dataBlocks == 1) {
        if (header->signature == 0x30585442) {
            return (u8 *) header + offsets->offset[0];
        }
        return NULL;
    }
    return (u8 *) header + offsets->offset[1];
}
