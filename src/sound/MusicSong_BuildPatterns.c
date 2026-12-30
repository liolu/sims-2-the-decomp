/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *pat[4];
    u8 *empty;
} Trk;
typedef struct {
    u8 pad[8];
    u8 *order;
    u8 **tbl;
} G;
extern G *gMusicModule;

void *Mem_NewArray(s32, s32, s32);
void MusicPattern_WriteCell(u8 **, u8, u8, u8, s32, u8, u8);
void MusicPattern_ReadCell(u8 **, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
void Mem_Copy(void *, void *, u32);
void Mem_DeleteArray(void *);

/* Rebuilds four patterns of the module, adding channel marker on every row and removing some effects, plus one
 * empty pattern; nonzero emptyOnly = empty pattern only. */
void MusicSong_BuildPatterns(Trk **outPatterns, s32 emptyOnly) {
    s32 i;
    u8 *workBuffer;
    s32 k;
    u32 rowCount;
    u32 j;
    u32 byteSize;
    s32 skip;
    u8 rowByte;
    u8 channel, note, instr, volume, effect, param;
    u8 *writePtr;
    u8 *src;
    u8 *dst;

    *outPatterns          = Mem_NewArray(0x14, 3, 4);
    (*outPatterns)->empty = Mem_NewArray(0x50, 3, 4);
    writePtr              = (*outPatterns)->empty;
    *writePtr++           = 0xf;
    for (i = 0; i < 0x11; i++) {
        *writePtr++ = 0;
        MusicPattern_WriteCell(&writePtr, 0x2a, 0xff, 0xff, 0xff, 0x1a, 0);
    }
    if (emptyOnly) {
        for (i = 0; i < 4; i++) {
            (*outPatterns)->pat[i] = 0;
        }
        return;
    }
    workBuffer = Mem_NewArray(0x10000, 3, 4);
    for (k = 0; k < 4; k++) {
        src  = gMusicModule->tbl[gMusicModule->order[k]];
        dst  = workBuffer;
        *dst = rowByte = *src;
        rowCount       = rowByte + 1;
        dst++;
        src++;
        for (j = 0; j < rowCount; j++) {
            channel = 0xff;
            note    = 0xff;
            instr   = 0xff;
            volume  = 0xff;
            effect  = 0xff;
            param   = 0xff;
            MusicPattern_ReadCell(&src, &channel, &note, &instr, &volume, &effect, &param);
            while (channel != 0xff) {
                if (channel < 0x20) {
                    skip = 0;
                    if (effect == 2 || effect == 3) {
                        effect = 0xff;
                        param  = 0xff;
                        if (note == 0xff && instr == 0xff && volume == 0xff) {
                            skip = 1;
                        }
                    }
                    if (!skip) {
                        MusicPattern_WriteCell(&dst, channel, note, instr, volume, effect, param);
                    }
                }
                MusicPattern_ReadCell(&src, &channel, &note, &instr, &volume, &effect, &param);
            }
            *dst++ = 0;
            MusicPattern_WriteCell(&dst, 0x2a, 0xff, 0xff, 0xff, 0x1a, 0);
        }
        *dst++ = 0;
        MusicPattern_WriteCell(&dst, 0x2a, 0xff, 0xff, 0xff, 0x1a, 0);
        byteSize               = (dst - workBuffer + 3) & ~3;
        (*outPatterns)->pat[k] = Mem_NewArray(byteSize, 3, 4);
        Mem_Copy((*outPatterns)->pat[k], workBuffer, byteSize);
    }
    Mem_DeleteArray(workBuffer);
}
