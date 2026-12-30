/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} V3w;

M2C_UNK Mem_Delete();
M2C_UNK Mem_DeleteArray(void *);
M2C_UNK Music_StopAll();

/* Gives the module back its original instrument and sample, frees the five rebuilt patterns and stops the music. */
void CMusicGame_UnloadSong(void *self) {
    u8 *game;
    u8 *obj1;
    u8 *instrumentData;
    u8 *sampleTable;
    u8 *sampleEntry;
    void **patterns;
    s32 i;

    game                             = (u8 *) self;
    obj1                             = *(u8 **) (*(u8 **) (game + 0x99C));
    instrumentData                   = obj1 + 0x24;
    *(s32 *) (obj1 + 0x24)           = *(s32 *) (game + 0x9F0);
    instrumentData[4]                = game[0x9F4];
    instrumentData[5]                = game[0x9F5];
    instrumentData[6]                = game[0x9F6];
    instrumentData[7]                = game[0x9F7];
    *(s32 *) (instrumentData + 8)    = *(s32 *) (game + 0x9F8);
    *(s32 *) (instrumentData + 0xC)  = *(s32 *) (game + 0x9FC);
    *(s32 *) (instrumentData + 0x10) = *(s32 *) (game + 0xA00);
    *(s32 *) (instrumentData + 0x14) = *(s32 *) (game + 0xA04);
    *(s32 *) (instrumentData + 0x18) = *(s32 *) (game + 0xA08);
    *(s32 *) (instrumentData + 0x1C) = *(s32 *) (game + 0xA0C);
    instrumentData[0x20]             = game[0xA10];
    instrumentData[0x21]             = game[0xA11];
    instrumentData[0x22]             = game[0xA12];
    instrumentData[0x23]             = game[0xA13];
    sampleTable                      = *(u8 **) (*(u8 **) (game + 0x99C) + 4);
    sampleTable[0xA0]                = game[0xA14];
    sampleEntry                      = sampleTable + 0xA0;
    sampleEntry[1]                   = game[0xA15];
    sampleEntry[2]                   = game[0xA16];
    sampleEntry[3]                   = game[0xA17];
    *(u16 *) (sampleEntry + 4)       = *(u16 *) (game + 0xA18);
    *(s8 *) (sampleEntry + 6)        = *(s8 *) (game + 0xA1A);
    sampleEntry[7]                   = game[0xA1B];
    sampleEntry[8]                   = game[0xA1C];
    sampleEntry[9]                   = game[0xA1D];
    sampleEntry[0xA]                 = game[0xA1E];
    sampleEntry[0xB]                 = game[0xA1F];
    *(s32 *) (sampleEntry + 0xC)     = *(s32 *) (game + 0xA20);
    *(s32 *) (sampleEntry + 0x10)    = *(s32 *) (game + 0xA24);
    *(V3w *) (sampleEntry + 0x14)    = *(V3w *) (game + 0xA28);
    patterns                         = *(void ***) (game + 0x9A8);
    for (i = 0; i < 5; i++) {
        if (patterns[i] != NULL) {
            Mem_Delete();
        }
    }
    Mem_DeleteArray(patterns);
    *(s32 *) (game + 0x9A8) = 0;
    Music_StopAll();
}
